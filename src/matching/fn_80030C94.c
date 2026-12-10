typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    u8 pad1[0xEB];
    u32 flags;
} fn_80030C94_inner;

typedef struct {
    u8 pad0[0x4C];
    fn_80030C94_inner *unk4C;
} fn_80030C94_actor_data;

typedef struct {
    u8 pad0[0x24];
    fn_80030C94_actor_data *unk24;
} fn_80030C94_actor;

typedef struct {
    fn_80030C94_actor *actor0;
    fn_80030C94_actor *actor4;
    s16 timer;
} fn_80030C94_work;

typedef struct {
    u8 pad0[0x18];
    u8 flags18;
    u8 state;
    u8 pad1A[0xA];
    fn_80030C94_work *work;
} fn_80030C94_obj;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[0x16C];
    s32 unk180;
    s32 unk184;
} fn_80030C94_globals;

extern fn_80030C94_globals battle_state;

extern void battle_match_dispatch_list_nodes(void *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void battle_character_face_character(u8 arg0, u8 arg1);
extern s32 battle_slot_status_bits(u8 arg0, s32 arg1);
extern s32 battle_characters_on_opposite_sides(u8 arg0, fn_80030C94_actor *actor);
extern void battle_character_finish_history_entry(fn_80030C94_inner *inner);
extern fn_80030C94_actor *battle_character_tasks[];

void battle_pair_task_launch_both(fn_80030C94_obj *obj) {
    fn_80030C94_obj *self = obj;
    fn_80030C94_inner *left = self->work->actor0->unk24->unk4C;
    fn_80030C94_actor *actor;
    fn_80030C94_inner *right = self->work->actor4->unk24->unk4C;
    s16 i;
    s8 result;

    switch (self->state) {
    case 0:
        right->flags = right->flags | (8 << 16);
        right->flags = right->flags | (4 << 16);
        self->state = 1;
    case 1:
        switch (self->work->timer) {
        case 90:
            goto ready;
        default:
            break;
        }
        break;

ready:
        battle_character_face_character(left->unk0, right->unk0);
        battle_match_dispatch_list_nodes(self->work->actor0, 0x1E, 0x2B, battle_state.unk10, battle_state.unk184);

        result = battle_slot_status_bits(right->unk0, 0x200) ? 2 : 0;
        if (result == 2) {
            battle_match_dispatch_list_nodes(self->work->actor4, 0x1E, 0x19, battle_state.unkC, battle_state.unk180);
        } else {
            for (i = 0; i < 12; i++) {
                actor = battle_character_tasks[i];
                if (actor != 0) {
                    fn_80030C94_inner *inner = actor->unk24->unk4C;
                    if (battle_characters_on_opposite_sides(inner->unk0, self->work->actor0) == 0) {
                        battle_match_dispatch_list_nodes(actor, 0x23, -1, battle_state.unkC, battle_state.unk180);
                    }
                }
            }
        }
        self->state = 2;
        break;
    case 2:
        battle_character_finish_history_entry(right);
        self->flags18 |= 0x40;
        return;
    default:
        break;
    }

    self->work->timer++;
}
