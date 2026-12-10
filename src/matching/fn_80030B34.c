typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x4];
    u8 unk4;
    u8 pad5[0x1];
    s16 unk6;
    s16 unk8;
    u8 padA[0x16];
    s16 unk20;
    u8 pad22[0xCA];
    u32 flags;
} fn_80030B34_inner;

typedef struct {
    u8 unk0;
} fn_80030B34_right_inner;

typedef struct {
    u8 pad0[0x4C];
    fn_80030B34_inner *unk4C;
} fn_80030B34_actor_data;

typedef struct {
    u8 pad0[0x4C];
    fn_80030B34_right_inner *unk4C;
} fn_80030B34_right_actor_data;

typedef struct {
    u8 pad0[0x24];
    fn_80030B34_actor_data *unk24;
} fn_80030B34_actor;

typedef struct {
    u8 pad0[0x24];
    fn_80030B34_right_actor_data *unk24;
} fn_80030B34_right_actor;

typedef struct {
    fn_80030B34_actor *actor0;
    fn_80030B34_right_actor *actor4;
    s16 timer;
    s16 x;
    s16 y;
} fn_80030B34_work;

typedef struct {
    u8 pad0[0x18];
    u8 flags18;
    u8 state;
    u8 pad1A[0xA];
    fn_80030B34_work *work;
} fn_80030B34_obj;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[0x16C];
    s32 unk180;
    s32 unk184;
} fn_80030B34_globals;

extern fn_80030B34_globals battle_state;

extern s8 battle_actor_move_finished(fn_80030B34_actor *actor);
extern void battle_match_dispatch_list_nodes(void *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void battle_character_face_character(u8 arg0, u8 arg1);
extern s32 battle_slot_status_bits(u8 arg0, s32 arg1);
extern s32 battle_characters_on_opposite_sides(u8 arg0, fn_80030B34_actor *actor);
extern void battle_character_finish_history_entry(fn_80030B34_right_inner *inner);
extern fn_80030B34_actor *battle_character_tasks[];

void battle_pair_task_launch_left(fn_80030B34_obj *obj) {
    fn_80030B34_obj *self = obj;
    fn_80030B34_inner *left = self->work->actor0->unk24->unk4C;
    fn_80030B34_right_inner *right = self->work->actor4->unk24->unk4C;
    s32 ready = 0;

    switch (self->state) {
    case 0:
        left->flags = left->flags | (4 << 16);
        self->state = 1;
    case 1:
        switch (left->unk20) {
        case 0xD:
            if (battle_actor_move_finished(self->work->actor0) != 0) {
                ready = 1;
            }
            break;
        default:
            if (self->work->timer >= 100) {
                ready = 1;
            }
            break;
        }

        if (ready != 0) {
            left->unk6 = self->work->x;
            left->unk8 = self->work->y;
            left->unk4 = right->unk0;
            left->flags &= ~0x8000U;
            battle_match_dispatch_list_nodes(self->work->actor0, left->unk6, left->unk8, battle_state.unk10, battle_state.unk184);
            self->state = 2;
        }
        break;
    case 2:
        self->flags18 |= 0x40;
        return;
    default:
        break;
    }

    self->work->timer++;
}
