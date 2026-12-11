typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    u8 pad1[0xEB];
    u32 flags;
} BattlePairTaskLaunchBothInner;

typedef struct {
    u8 pad0[0x4C];
    BattlePairTaskLaunchBothInner *unk4C;
} BattlePairTaskLaunchBothActor_data;

typedef struct {
    u8 pad0[0x24];
    BattlePairTaskLaunchBothActor_data *unk24;
} BattlePairTaskLaunchBothActor;

typedef struct {
    BattlePairTaskLaunchBothActor *actor0;
    BattlePairTaskLaunchBothActor *actor4;
    s16 timer;
} BattlePairTaskLaunchBothWork;

typedef struct {
    u8 pad0[0x18];
    u8 flags18;
    u8 state;
    u8 pad1A[0xA];
    BattlePairTaskLaunchBothWork *work;
} BattlePairTaskLaunchBothObj;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[0x16C];
    s32 unk180;
    s32 unk184;
} BattlePairTaskLaunchBothGlobals;

extern BattlePairTaskLaunchBothGlobals battle_state;

extern void battle_match_dispatch_list_nodes(void *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void battle_character_face_character(u8 arg0, u8 arg1);
extern s32 battle_slot_status_bits(u8 arg0, s32 arg1);
extern s32 battle_characters_on_opposite_sides(u8 arg0, BattlePairTaskLaunchBothActor *actor);
extern void battle_character_finish_history_entry(BattlePairTaskLaunchBothInner *inner);
extern BattlePairTaskLaunchBothActor *battle_character_tasks[];

void battle_pair_task_launch_both(BattlePairTaskLaunchBothObj *obj) {
    BattlePairTaskLaunchBothObj *self = obj;
    BattlePairTaskLaunchBothInner *left = self->work->actor0->unk24->unk4C;
    BattlePairTaskLaunchBothActor *actor;
    BattlePairTaskLaunchBothInner *right = self->work->actor4->unk24->unk4C;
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
                    BattlePairTaskLaunchBothInner *inner = actor->unk24->unk4C;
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
