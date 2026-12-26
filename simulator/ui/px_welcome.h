/* First-run scenes share the regular type, keyboard and art. Included by px_app.c. */
static struct {
    bool (*finish)(const char *, bool);
    bool failed;
    unsigned step;
    lv_obj_t *egg;
    lv_timer_t *timer;
} welcome;

bool px_ui_welcoming(void) { return welcome.finish != NULL; }

static lv_obj_t *welcome_text(lv_obj_t *o, const char *text, int y)
{
    lv_obj_t *t = label(o, text);
    lv_obj_set_width(t, ui.W - U(28));
    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, U(y));
    return t;
}

static void welcome_render(void *arg);
static void welcome_go(lv_event_t *e)
{
    lv_async_call(welcome_render, lv_event_get_user_data(e));
}

static void welcome_back(lv_event_t *e)
{
    (void)e;
    lv_async_call(welcome_render, (void *)1);
}

static void welcome_language(lv_event_t *e)
{
    int lang = (int)(intptr_t)lv_event_get_user_data(e);
    px_model()->lang = lang;
    px_lang_set(lang);
    ui.latin = false;
    lv_async_call(welcome_render, (void *)2);
}

static void welcome_name(lv_event_t *e)
{
    (void)e;
    size_t n = strlen(ui.entry);
    while (n && ui.entry[n - 1] == ' ') ui.entry[--n] = 0;
    size_t space = strspn(ui.entry, " ");
    if (space) memmove(ui.entry, ui.entry + space, n + 1 - space);
    invalid_name = !ui.entry[0] || strlen(ui.entry) > PX_NAME_MAX || strchr(ui.entry, '"');
    for (const unsigned char *p = (const unsigned char *)ui.entry; *p; p++)
        if (*p < 32 || *p == 127) invalid_name = true;
    if (invalid_name) { go_join(); return; }
    if (!px_ui_welcoming()) {
        strcpy(fitting.name,ui.entry);
        profile_return(NULL);
        return;
    }
    lv_async_call(welcome_render, (void *)3);
}

static void welcome_toggle(lv_event_t *e)
{
    bool *choice = lv_event_get_user_data(e);
    *choice = !*choice;
    lv_async_call(welcome_render, (void *)3);
}

static void welcome_done(lv_event_t *e)
{
    (void)e;
    if (!welcome.finish) return;
    if (!welcome.finish(ui.entry, px_model()->stats)) {
        welcome.failed = true;
        lv_async_call(welcome_render, (void *)3);
        return;
    }
    memcpy(px_model()->name, ui.entry, strlen(ui.entry) + 1);
    ui.entry[0] = 0;
    ui.form = FORM_ROOM;
    welcome.finish = NULL;
    ui.entered = false;
    go_home(PX_TAB_CHATS);
}

static void welcome_render(void *arg)
{
    if (!welcome.finish) return;
    unsigned page = (unsigned)(uintptr_t)arg;
    if (page == 2) {
        ui.form = FORM_BIRB;
        invalid_name = false;
        px_ui_show_join();
        return;
    }
    ui.join = false;
    lv_obj_t *o = overlay();
    if (page == 1) {
        lv_obj_align(art(o, PIXEON_POTATO_HATCH, 7, U(3)), LV_ALIGN_TOP_MID, 0, U(19));
        welcome_text(o, px_tr(S_HELLO_BIRB), 128);
        for (int i = 0; i < PX_LANGS; i++) {
            lv_obj_t *b = button(o, -1, px_lang_name(i), (ui.W - U(38))/2, U(41),
                                 i == px_lang() ? BTN_MAIN : BTN_OUTLINE, welcome_language, (void *)(intptr_t)i);
            lv_obj_set_pos(b, U(15) + (i % 2) * ((ui.W - U(38))/2 + U(8)), U(174 + (i/2) * 50));
        }
    } else {
        px_model_t *m = px_model();
        lv_obj_align(art(o, PIXEON_WAVE_HELLO, 0, U(2)), LV_ALIGN_TOP_MID, 0, U(5));
        welcome_text(o, ui.entry, 72);
        lv_obj_t *g = card(o);
        lv_obj_set_pos(g, U(1), U(100));
        lv_obj_set_width(g, ui.W - U(12));
        cell(g, px_tr(S_SHOW_ME), px_tr(m->visible ? S_ON : S_OFF), welcome_toggle, &m->visible);
        cell(g, px_tr(S_STATS), px_tr(m->stats ? S_ON : S_OFF), welcome_toggle, &m->stats);
        welcome_text(o, px_tr(S_HATCH_INFO), 180);
        welcome_text(o, px_tr(welcome.failed ? S_RULE_FAIL : S_LATER_WIFI), 262);
        lv_obj_align(button(o, PIXEON_ICON_PREVIOUS_ROOM, px_tr(S_NAME), U(76), U(35), BTN_OUTLINE,
                            welcome_go, (void *)2), LV_ALIGN_BOTTOM_LEFT, U(9), -U(19));
        lv_obj_align(button(o, -1, px_tr(S_START_BIRB), ui.W - U(102), U(35), BTN_MAIN,
                            welcome_done, NULL), LV_ALIGN_BOTTOM_RIGHT, -U(9), -U(19));
        return;
    }
    lv_obj_t *town = box(o, K_ROOFS, NULL);
    lv_obj_set_size(town, ui.W, U(40));
    lv_obj_align(town, LV_ALIGN_BOTTOM_MID, 0, 0);
}

static void hatch_tick(lv_timer_t *timer)
{
    static const uint8_t cuts[] = {2, 3, 4, 5, 6, 7};
    if (welcome.step == sizeof cuts) {
        lv_timer_delete(timer);
        welcome.timer = NULL;
        welcome_render((void *)1);
        return;
    }
    box_t *b = lv_obj_get_user_data(welcome.egg);
    b->frame = cuts[welcome.step++];
    lv_obj_invalidate(welcome.egg);
    if (b->frame == 6) cue(PX_SND_COO);
}

static void hatch(lv_event_t *e)
{
    (void)e;
    if (welcome.timer) return;
    welcome.timer = lv_timer_create(hatch_tick, ui.prof->fast_partial ? 380 : 850, NULL);
    if (welcome.timer) lv_timer_ready(welcome.timer);
    else lv_async_call(welcome_render, (void *)1);
}

void px_ui_welcome(bool (*finish)(const char *, bool))
{
    if (!finish || ui.prof->role != PX_ROLE_HANDHELD || welcome.finish) return;
    welcome.finish = finish;
    welcome.failed = false;
    welcome.step = 0;
    ui.entry[0] = 0;
    lv_obj_t *o = overlay();
    lv_obj_t *logo = box(o, K_LOGO, NULL);
    lv_obj_set_size(logo, U(220), U(44));
    lv_obj_align(logo, LV_ALIGN_TOP_MID, 0, U(36));
    welcome.egg = art(o, PIXEON_POTATO_HATCH, 0, U(4));
    lv_obj_align(welcome.egg, LV_ALIGN_TOP_MID, 0, U(101));
    lv_obj_set_clickable(welcome.egg, true);
    lv_obj_add_event_cb(welcome.egg, hatch, LV_EVENT_CLICKED, NULL);
    lv_obj_align(button(o, -1, px_tr(S_HATCH), ui.W - U(72), U(37), BTN_MAIN, hatch, NULL),
                 LV_ALIGN_TOP_MID, 0, U(267));
    lv_obj_t *town = box(o, K_ROOFS, NULL);
    lv_obj_set_size(town, ui.W, U(40));
    lv_obj_align(town, LV_ALIGN_BOTTOM_MID, 0, 0);
}
