/* One isolated Sticky. The studio links two processes by forwarding encoded
 * cards and game moves. One tick advances 40ms of simulated time. */
#include "pack_file.h"
#include "panel.h"
#include "pixeon/link.h"
#include "px_ui.h"
#include <assert.h>
static px_mix_t reel_mix;
static px_voice_t reel_voice;
static bool reel_song;
static int ptr_x, ptr_y, ptr_down;
static void read_cb(lv_indev_t *input, lv_indev_data_t *data) {
    data->point.x = ptr_x;
    data->point.y = ptr_y;
    data->state = ptr_down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}
static void step(int n) {
    while (n--) {
        lv_tick_inc(40);
        lv_timer_handler();
    }
}
static void reel_sound(int id) {
    id &= ~PX_SND_NOW;
    if (!reel_song)
        px_voice_start(&reel_voice, id, PX_MEDIUM);
}
static void reel_studio(const px_song_t *song, bool loop) {
    if (song)
        reel_voice.active = false;
    if (!(song && loop && reel_song && px_mix_live(&reel_mix, song)))
        reel_song = song && px_mix_start(&reel_mix, song, PX_MEDIUM, loop);
}
static void reel_tune(const uint8_t *notes, int n, int tempo) {
    printf("heard %d\n", n);
    reel_song = false;
    px_voice_start_tune(&reel_voice, notes, n, tempo, PX_MEDIUM);
}
static const char *peer;
static int roomidx;
static FILE *film, *pcm, *index_file;
static int picture = -1;
static int frames;
static void sendpacket(char type, uint8_t *bytes, size_t n) {
    assert(n);
    printf("@%c", type);
    for (size_t j = 0; j < n; j++)
        printf("%02x", bytes[j]);
    puts("");
}
static void outbox(int dest, px_msg_t *msg) {
    uint8_t buf[PX_BODY_MAX];
    size_t n = 0;
    assert(dest == roomidx);
    assert(px_card_encode(msg->card, buf, sizeof buf, &n) == PX_OK);
    sendpacket('C', buf, n);
}
static void playmove(int dest, const px_move_t *mv) {
    assert(dest == roomidx);
    uint8_t buf[512];
    size_t n = px_move_pack(mv, buf, sizeof buf);
    sendpacket('G', buf, n);
}
static void receive(const char *data) {
    uint8_t buf[PX_BODY_MAX];
    size_t n = strlen(data + 1) / 2;
    assert(n <= sizeof buf);
    for (int j = 0; j < n; j++)
        assert(sscanf(data + 1 + 2 * j, "%2hhx", buf + j) == 1);
    px_room_t *room = &px_model()->rooms[roomidx];
    if (data[0] == 'G') {
        px_move_t mv, back;
        assert(px_move_unpack(&mv, buf, n));
        int f = px_game_heard(roomidx, peer, room->face, &mv, &back);
        if (f & PX_HEARD_REPLY)
            playmove(roomidx, &back);
        if (f & PX_HEARD_CHANGED) {
            px_ui_refresh();
            if (mv.what == PX_MOVE_INVITE)
                reel_sound(PX_SND_INVITE);
        }
    } else {
        px_msg_t *msg = px_model_add_msg(room);
        msg->card = calloc(1, sizeof *msg->card);
        assert(px_card_decode(buf, n, msg->card) == PX_OK);
        strcpy(msg->name, peer);
        msg->face = room->face;
        msg->status = PX_MSG_DELIVERED;
        if (px_ui_open_room() != roomidx)
            room->unread++;
        printf("card %u %u\n", msg->card->seg_count, msg->card->tune_len);
        px_ui_refresh();
        reel_sound(PX_SND_DIRECT);
        printf("received %s %u strokes %u notes\n", msg->card->text, msg->card->seg_count,
               msg->card->tune_len);
    }
}
static void tick(int n) {
    for (int j = 0; j < n; j++) {
        step(1);
        if (film) {
            if (sim_panel_take_dirty() || picture < 0) {
                assert(fwrite(sim_panel_levels(), 1, 480 * 800, film) == 480 * 800);
                picture++;
            }
            fwrite(&picture, sizeof picture, 1, index_file);
            int16_t pointer[3] = {ptr_down, ptr_x, ptr_y};
            fwrite(pointer, sizeof(pointer), 1, index_file);
            for (int i = 0; i < PX_SOUND_RATE / 25; i++) {
                int v = 0;
                if (reel_song)
                    reel_song = px_mix_next(&reel_mix, &v);
                else if (reel_voice.active) {
                    px_audio_t s;
                    if (px_voice_next(&reel_voice, &s))
                        v = s.sample;
                }
                int16_t sample = LV_CLAMP(-32000, v * 40, 32000);
                fwrite(&sample, 2, 1, pcm);
            }
        }
        frames++;
    }
}
static void printstate(const char *line, void *arg) { puts(line); }
int main(int argc, char **argv) {
    const px_profile_t *p = sim_profile("sticky");
    if (argc != 4 || strlen(argv[2]) > 12 || strlen(argv[3]) > 12)
        return 1;
    int second = atoi(argv[1]);
    lv_init();
    sim_pack_load();
    sim_panel_create(p->width, p->height, p->grey_levels);
    lv_indev_t *ptr = lv_indev_create();
    lv_indev_set_type(ptr, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(ptr, read_cb);
    peer = argv[3];
    px_model_start(argv[2], second ? 0x31c6 : 0x5a2d);
    roomidx = px_model_add_room(peer, PX_ROOM_DIRECT);
    px_room_t *room = &px_model()->rooms[roomidx];
    room->face = second ? 0x5a2d : 0x31c6;
    room->here = 1;
    px_ui_init(p);
    px_ui_battery_percent(second ? 89 : 76);
    px_ui_on_sound(reel_sound);
    px_ui_on_studio(reel_studio);
    px_ui_on_tune(reel_tune);
    px_ui_on_send(outbox);
    px_ui_on_move(playmove);
    px_ui_open_chat(roomidx, PX_COMPOSE_NONE);
    step(12);
    if (getenv("CAPTURE")) {
        index_file = fopen(second ? "dot.idx" : "pip.idx", "wb");
        film = fopen(second ? "dot.dat" : "pip.dat", "wb");
        pcm = fopen(second ? "dot.pcm" : "pip.pcm", "wb");
        assert(film && pcm && index_file);
    }
    char in[9000];
    int x, y, a, b;
    while (fgets(in, sizeof in, stdin)) {
        in[strcspn(in, "\r\n")] = 0;
        if (sscanf(in, "tick %d", &a) == 1)
            tick(a);
        else if (sscanf(in, "ptr %d %d %d", &x, &y, &a) == 3) {
            ptr_x = x;
            ptr_y = y;
            ptr_down = a;
        } else if (!strncmp(in, "hit ", 4)) {
            if (px_ui_find(in + 4, 0, &x, &y)) {
                ptr_x = x;
                ptr_y = y;
                ptr_down = 1;
                printf("tap %s %d %d\n", in + 4, x, y);
            } else {
                puts("MISSING");
                px_ui_dump(printstate, NULL);
            }
        } else if (!strcmp(in, "up"))
            ptr_down = 0;
        else if (!strcmp(in, "dump"))
            px_ui_dump(printstate, NULL);

        else if (!strncmp(in, "rx ", 3))
            receive(in + 3);
        else if (!strcmp(in, "ack")) {
            room->msgs[room->msg_count - 1].status = PX_MSG_DELIVERED;
            px_ui_refresh();
        } else if (!strncmp(in, "text ", 5))
            px_ui_text_input(in + 5);
        else if (!strcmp(in, "play"))
            px_ui_show_home(PX_TAB_PLAY);
        else if (!strcmp(in, "home"))
            px_ui_show_home(PX_TAB_CHATS);
        else if (!strcmp(in, "chat"))
            px_ui_open_chat(roomidx, PX_COMPOSE_NONE);
        else if (!strcmp(in, "song"))
            px_ui_show_studio(roomidx);
        else if (!strcmp(in, "score")) {
            px_game_t *g = px_model()->games;
            printf("score %d %d %d %d %d\n", g->state, g->four.moves, g->four.winner,
                   px_game_my_turn(g), g->seat);
        } else if (!strcmp(in, "splash"))
            px_ui_show_splash();
        else if (!strcmp(in, "lock"))
            px_ui_show_lock();
        else if (!strcmp(in, "exit"))
            break;
        else
            abort();
        printf("!%d\n", frames);
        fflush(stdout);
    }
    if (film && (fclose(film) || fclose(pcm) || fclose(index_file)))
        return 1;
}
