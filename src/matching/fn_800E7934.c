typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Fade {
    s16 flags; u16 pad2; u32 value, start, end;
    s16 duration, field12, field14, field16;
} Fade;
typedef struct Movement { u8 pad[4]; float x,y; u8 rest[0x60]; } Movement;
typedef struct Event { u8 pad[4]; s16 kind,value,flags,fieldA; } Event;
typedef struct Group { s16 active[2], phase[2]; u8 rest[102]; } Group;
typedef struct Entry { s16 side; u8 shown[2]; s16 first[2],second[2]; float value[2]; } Entry;
typedef struct State {
    u8 pad0[4]; u32 mode; u8 pad8[0x368];
    Fade fades[22]; Movement objects[22]; Group groups[4];
    Entry entries[4]; Fade entry_fades[8]; Movement entry_objects[8];
    s16 head; u8 pad14F2[0x46]; Event events[15]; u8 pad15EC[12];
    u8 resources[4];
} State;
typedef struct ResourceData { u8 pad[0x14]; u32 color; } ResourceData;
typedef struct Resource { u8 pad[4]; ResourceData *data; } Resource;
extern State *battle_results_state;
extern const float lbl_80349778, lbl_803497A4, lbl_803497A8;
extern Resource *sprite_file_find_group(void *, int);
extern void panel_record_start_two_axis(void *,u16,s16,float,float);
extern void panel_record_set_animation_state(void *,u16,u16);
extern void level_up_queue_draw(int, Entry *, s16);
static inline void fade(Fade *f, s16 duration,u32 start,u32 end)
{
    f->duration=duration;
    f->field16=0; f->field12=0; f->field14=0;
    f->start=start; f->value=start; f->end=end;
    f->flags|=2; f->flags&=~0x38;
}
static inline void event(s16 kind)
{
    s16 head=battle_results_state->head;
    Event *e;
    if(head<14) battle_results_state->head=head+1;
    else battle_results_state->head=0;
    e=&battle_results_state->events[head];
    e->kind=kind; e->value=0; e->flags=0; e->flags|=1; e->fieldA=0;
}
static inline void move(Movement *m,float x,float y,float tx,float ty,u16 length)
{
    m->x=x; m->y=y;
    panel_record_start_two_axis(m,length,-1,tx,ty);
    panel_record_set_animation_state(m,15,0);
}
void results_gauge_phases(int arg)
{
    Resource *resource=sprite_file_find_group(battle_results_state->resources,20);
    s16 slot=arg;
    s16 side;
    for(side=0;side<2;side++) {
        s16 active=battle_results_state->groups[slot].active[side];
        s16 second=battle_results_state->entries[slot].second[side];
        s16 first=battle_results_state->entries[slot].first[side];
        u32 color;
        Fade *f;
        if(active) {
            switch(battle_results_state->groups[slot].phase[side]) {
            case 0:
                move(&battle_results_state->objects[second],lbl_803497A4,lbl_80349778,lbl_80349778,lbl_80349778,3);
                if(battle_results_state->mode<9) {
                    event(16);
                    if(!(battle_results_state->fades[slot].flags&0x30)) {
                        fade(&battle_results_state->fades[slot],15,0xFF16FF00,0x0016FF00);
                        f=&battle_results_state->fades[slot];
                        f->flags|=0x30;
                        f->flags&=~0x8000;
                    }
                } else event(26);
                break;
            case 3:
                fade(&battle_results_state->fades[second],7,0xFF160800,0xFF16C800);
                move(&battle_results_state->entry_objects[first],lbl_80349778,lbl_80349778,lbl_80349778,lbl_803497A8,15);
                break;
            case 5:
                color=resource->data->color;
                fade(&battle_results_state->entry_fades[first],2,color,color|0xFF000000);
                break;
            case 18:
                fade(&battle_results_state->entry_fades[first],2,
                     resource->data->color|0xFF000000,resource->data->color&0xFFFFFF);
                break;
            case 22:
                battle_results_state->groups[slot].active[side]=0;
                battle_results_state->groups[slot].phase[side]=-1;
                break;
            }
            battle_results_state->groups[slot].phase[side]++;
        }
        level_up_queue_draw(arg,&battle_results_state->entries[slot],side);
    }
}
