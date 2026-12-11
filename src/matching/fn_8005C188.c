typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandTokushutaikiTaskResource {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 first_14;
    s16 second_16;
} BattleCommandTokushutaikiTaskResource;

typedef struct BattleCommandTokushutaikiTaskState {
    u8 index_00;
    u8 pad_01[0x05];
    s16 mode_06;
    u8 pad_08[0x48];
    u32 flags_50;
    u8 pad_54[0x9C];
    u32 flags_F0;
    u8 pad_F4[0x110];
    s16 alternate_204;
} BattleCommandTokushutaikiTaskState;

typedef struct BattleCommandTokushutaikiTaskMiddle {
    u8 pad_00[0x4C];
    BattleCommandTokushutaikiTaskState *state_4C;
} BattleCommandTokushutaikiTaskMiddle;

typedef struct BattleCommandTokushutaikiTaskOwner {
    u8 pad_00[0x24];
    BattleCommandTokushutaikiTaskMiddle *middle_24;
} BattleCommandTokushutaikiTaskOwner;

typedef struct BattleCommandTokushutaikiTaskPayload {
    u8 pad_00[0x04];
    BattleCommandTokushutaikiTaskOwner *owner_04;
    u8 pad_08[0x04];
    BattleCommandTokushutaikiTaskResource *resource_0C;
} BattleCommandTokushutaikiTaskPayload;

typedef struct BattleCommandTokushutaikiTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandTokushutaikiTaskPayload *payload_24;
} BattleCommandTokushutaikiTaskTask;

typedef struct BattleCommandTokushutaikiTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandTokushutaikiTaskGlobals;

extern BattleCommandTokushutaikiTaskGlobals battle_state;
extern s32 current_battle_phase;

extern s32 battle_actor_find_record(BattleCommandTokushutaikiTaskMiddle *middle, s16 first, s16 second);
extern s32 battle_slot_status_bits(u8 index, u32 mask);
extern s32 battle_character_restart_looping_motion(BattleCommandTokushutaikiTaskOwner *owner);

void battle_command_tokushutaiki_task(BattleCommandTokushutaikiTaskTask *task) {
    BattleCommandTokushutaikiTaskPayload *payload = task->payload_24;
    BattleCommandTokushutaikiTaskMiddle *middle = payload->owner_04->middle_24;
    BattleCommandTokushutaikiTaskState *state = middle->state_4C;

    switch (task->state_19) {
    case 0: {
        s32 index = battle_actor_find_record(middle, payload->resource_0C->first_14,
                                payload->resource_0C->second_16);

        if ((s16)index >= 0) {
            if ((payload->resource_0C->flags_10 & 0x80000000) != 0) {
                state->flags_F0 |= 4u << 16;
            }
            if ((payload->resource_0C->flags_10 & 0x40000000) != 0) {
                state->flags_F0 |= 2u << 16;
            }
            state->alternate_204 = (s16)index;
        } else {
            task->state_19 = 0xFA;
            break;
        }
        if (current_battle_phase == 5) {
            task->state_19 = 1;
        }
        break;
    }
    case 1:
        if ((state->flags_50 & 0x40000000) != 0) {
            task->state_19 = 0xFA;
            break;
        }
        if (battle_slot_status_bits(state->index_00, 2) != 0) {
            break;
        }
        if ((state->flags_F0 & 0x00080000) != 0) {
            break;
        }
        if ((state->flags_F0 & 0x04000000) != 0) {
            task->state_19 = 0xFA;
            break;
        }
        state->flags_F0 &= ~(4u << 16);
        state->flags_F0 &= ~(2u << 16);
        state->alternate_204 = 0;
        switch (state->mode_06) {
        case 0x20:
        case 0x0B:
            break;
        default:
            battle_character_restart_looping_motion(payload->owner_04);
            break;
        }
        task->state_19 = 0xFA;
        break;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        break;
    default:
        break;
    }
}
