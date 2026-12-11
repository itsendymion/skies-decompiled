typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;
typedef double f64;

typedef struct BattleCommandWeaponContTaskState BattleCommandWeaponContTaskState;
typedef struct BattleCommandWeaponContTaskEntry BattleCommandWeaponContTaskEntry;
typedef struct BattleCommandWeaponContTaskPayload BattleCommandWeaponContTaskPayload;
typedef struct BattleCommandWeaponContTaskNode BattleCommandWeaponContTaskNode;

struct BattleCommandWeaponContTaskState {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x70];
    f32 value_164;
};

struct BattleCommandWeaponContTaskEntry {
    u8 pad_00[0x24];
    struct {
        u8 pad_00[0x4C];
        BattleCommandWeaponContTaskState *state_4C;
    } *middle_24;
};

struct BattleCommandWeaponContTaskPayload {
    u16 count_00;
    u8 pad_02[6];
    BattleCommandWeaponContTaskEntry *entry_08;
    f32 delta_0C;
    f32 delta_10;
    u8 pad_14[0x1C];
    s16 start_30;
    s16 duration_30;
    s16 start_34;
    s16 duration_34;
};

struct BattleCommandWeaponContTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandWeaponContTaskPayload *payload_24;
};

typedef struct {
    u8 pad_00[0x1C4];
    u32 active_count_1C4;
} BattleCommandWeaponContTaskGlobals;

extern f32 lbl_80348698;
extern f32 lbl_8034869C;
extern f32 lbl_803486A0;
extern f64 lbl_803486A8;
extern BattleCommandWeaponContTaskGlobals battle_state;
extern int battle_ma_model_find_first(BattleCommandWeaponContTaskEntry **out);
extern void battle_command_task_abort_check(void *object, u8 *state);

void battle_command_weapon_cont_task(BattleCommandWeaponContTaskNode *node) {
    BattleCommandWeaponContTaskPayload *payload = node->payload_24;
    s16 duration;
    BattleCommandWeaponContTaskState *state;

    switch (node->state_19) {
    case 0:
        if (battle_ma_model_find_first(&payload->entry_08) != 0) {
            node->state_19 = 1;
            state = payload->entry_08->middle_24->state_4C;
            state->flags_F0 |= 0x80000000;
        } else {
            node->state_19 = 250;
            break;
        }
        /* fall through */
    case 1:
        state = payload->entry_08->middle_24->state_4C;
        state->flags_F0 |= 0x80000000;

        if (payload->count_00 >= payload->start_34) {
            duration = payload->duration_34;

            if (duration != 0) {
                if (payload->count_00 == payload->start_34 &&
                    state->value_164 < lbl_803486A0) {
                    payload->delta_0C =
                        state->value_164 / (f32)duration * lbl_80348698;
                }
                if (payload->count_00 <
                    payload->start_34 + payload->duration_34) {
                    state->value_164 += payload->delta_0C;
                    if (state->value_164 > 0.0f) {
                        state->value_164 = 0.0f;
                    }
                }
            }
        }

        if (payload->count_00 >= payload->start_30) {
            duration = payload->duration_30;

            if (duration != 0) {
                if (payload->count_00 == payload->start_30 &&
                    state->value_164 > lbl_80348698) {
                    payload->delta_10 =
                        (lbl_8034869C + state->value_164) /
                        (f32)duration * lbl_80348698;
                }
                if (payload->count_00 <
                    payload->start_30 + payload->duration_30) {
                    state->value_164 += payload->delta_10;
                    if (state->value_164 <= -1.0f) {
                        state->value_164 = -1.0f;
                    }
                }
            }
        }

        if (payload->count_00 >= payload->start_34 + payload->duration_34 &&
            payload->count_00 >= payload->start_30 + payload->duration_30) {
            node->state_19 = 250;
        }
        break;

    case 249:
        payload->entry_08->middle_24->state_4C->value_164 = lbl_803486A0;
        /* fall through */
    case 250:
        payload->entry_08->middle_24->state_4C->flags_F0 &= ~0x80000000;
        node->flags_18 |= 0x40;
        battle_state.active_count_1C4--;
        return;

    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check((u8 *)payload + 0x14, &node->state_19);
}
