/* Reuse the dressing room's exact neutral pose and mounts. Render only the
 * six clothing slots. Props, flags and routes have no place on a chat card. */
static unsigned outfit_count(int slot) { return bp_max[slot]+1u; }
static bool outfit_valid(const uint8_t *v)
{
    for (int i=0;i<6;i++) if (v[i]>bp_max[i]) return false;
    return true;
}

static bool draw_outfit(lv_layer_t *l,const uint8_t *v,int x,int y,int s,bool mirror,px_bird_pose_t style)
{
    bool nap=style==PX_BIRD_NAP;
    if (!px_pack_ok()) return false;
    if (!outfit_valid(v)) v=plain_bird;
    int n=0;
    px_part_t parts[18];
    int pose=nap ? 6*12+4 : 4;
    for (int i=bp_start[pose];i<bp_start[pose+1];i++) {
        const bp_part_t *p=bp_parts+i;
        int id=bp_sheet[p->sheet].id, cols=bp_sheet[p->sheet].cols, index=p->offset;
        if ((nap && id==PIXEON_POST_FEET) || p->slot>=6 || id==PIXEON_POST_SPARK || id==PIXEON_POST_HAND || id==PIXEON_POST_POLE) continue;
        if (p->slot>=0) {
            int choice=v[(int)p->slot]-(p->slot!=BP_PLUME);
            if(choice<0) continue;
            index+=choice;
        }
        int tile=id+index/cols, f=index%cols;
        if(n>=(int)(sizeof parts/sizeof *parts)) return false;
        parts[n++]=(px_part_t){tile,f,p->x,p->y};
    }
    px_art_bird(l,v,parts,n,x,y,s,mirror,style);
    return true;
}

static bool dressed_bird(lv_layer_t *l,const uint8_t *v,int x,int y,int height,bool mirror)
{
    return draw_outfit(l,v,x,y,height,mirror,PX_BIRD_STANDING);
}
