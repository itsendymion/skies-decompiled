typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattlePartyCharacterWaitingTaskRecord {
    char pad_00[0x10];
    f32 value_10;
    f32 value_14;
} BattlePartyCharacterWaitingTaskRecord;

typedef struct BattlePartyCharacterWaitingTaskState {
    u8 field_00;
    char pad_01[0x1];
    s16 field_02;
    char pad_04[0x2];
    s16 field_06;
    s16 field_08;
    char pad_0A[0x8];
    s16 field_12;
    char pad_14[0x5C];
    s32 field_70;
    char pad_74[0x68];
    BattlePartyCharacterWaitingTaskRecord *records_DC;
    char pad_E0[0x4];
    s16 field_E4;
    s16 field_E6;
    s16 field_E8;
    char pad_EA[0x2];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x28];
    f32 field_11C;
    f32 field_120;
    f32 field_124;
    f32 field_128;
    f32 field_12C;
    f32 field_130;
    char pad_134[0x28];
    f32 field_15C;
} BattlePartyCharacterWaitingTaskState;

typedef struct BattlePartyCharacterWaitingTaskInner {
    char pad_00[0x2C];
    s32 field_2C;
    char pad_30[0x1C];
    BattlePartyCharacterWaitingTaskState *state_4C;
} BattlePartyCharacterWaitingTaskInner;

typedef struct BattlePartyCharacterWaitingTaskObject {
    char pad_00[0x24];
    BattlePartyCharacterWaitingTaskInner *inner_24;
} BattlePartyCharacterWaitingTaskObject;

typedef struct BattlePartyCharacterWaitingTaskGlobal {
    char pad_00[0x2C];
    s32 field_2C;
    char pad_30[0xBC];
    f32 field_EC;
} BattlePartyCharacterWaitingTaskGlobal;

extern BattlePartyCharacterWaitingTaskGlobal battle_state;
extern const f32 lbl_80348294;
extern const f32 lbl_803482C0;

extern s32 battle_record_table_first_type0(BattlePartyCharacterWaitingTaskRecord *records);
extern s16 battle_actor_find_record_with_callback(BattlePartyCharacterWaitingTaskInner *inner, s16 first, s16 second, s8 third);
extern s32 battle_character_record_size(u8 value, f32 *destination);
extern s32 battle_character_set_scale_from_record(u8 value);
extern s32 battle_actor_turn_toward_target(BattlePartyCharacterWaitingTaskObject *object);
extern s32 battle_actor_choose_record_for_motion(BattlePartyCharacterWaitingTaskObject *object, s16 first, s16 *output, s16 second);
extern void battle_actor_start_motion(BattlePartyCharacterWaitingTaskObject *object, s16 value);
extern s32 battle_character_start_action_motion(BattlePartyCharacterWaitingTaskObject *object, s16 action, s16 slot);
extern s32 battle_character_restart_looping_motion(BattlePartyCharacterWaitingTaskObject *object);
extern s32 battle_actor_pending_bit31_done(BattlePartyCharacterWaitingTaskObject *object);
extern s32 float_step_toward_limit(f32 *current, f32 limit, f32 delta);
extern s8 battle_actor_move_finished(BattlePartyCharacterWaitingTaskObject *object);
extern s32 game_rand(void);
extern void battle_character_draw_and_advance(BattlePartyCharacterWaitingTaskObject *object, s16 field, s32 arg2, s32 arg3,
                        s16 value);

void battle_party_character_waiting_task(BattlePartyCharacterWaitingTaskObject *object)
{
    BattlePartyCharacterWaitingTaskInner *inner = object->inner_24;
    BattlePartyCharacterWaitingTaskState *state = inner->state_4C;
    BattlePartyCharacterWaitingTaskRecord *records;
    s16 index;
    s16 result;
    s16 output;
    f32 value;

    switch (state->field_12) {
    case 0: {
        BattlePartyCharacterWaitingTaskGlobal *global;

        records = state->records_DC;
        index = battle_record_table_first_type0(records);
        global = &battle_state;
        state->field_128 = records[index].value_14;
        state->field_12C = global->field_EC * records[index].value_10;
        index = battle_actor_find_record_with_callback(inner, 1, -1, 1);
        value = records[index].value_10;
        if (value != lbl_80348294) {
            state->field_130 = global->field_EC * records[index].value_10;
        } else {
            state->field_130 = state->field_12C;
        }
        battle_character_record_size(state->field_00, &state->field_15C);
        battle_character_set_scale_from_record(state->field_00);
        state->flags_F0 |= (u32)0x2000 << 16;
        if (battle_actor_turn_toward_target(object) != 0) {
            result = (s8)battle_actor_choose_record_for_motion(object, 3, &output, -1);
            switch (result) {
            case 2:
                battle_actor_start_motion(object, output);
                state->field_12 = 2;
                goto state_machine_common;
            case 1:
                battle_character_start_action_motion(object, 3, -1);
                break;
            }
            state->field_12 = 1;
            break;
        }
        result = (s8)battle_actor_choose_record_for_motion(object, state->field_06, &output, state->field_08);
        if (result == 2) {
            battle_actor_start_motion(object, output);
            state->field_12 = 3;
        } else {
            battle_character_restart_looping_motion(object);
            state->field_12 = 4;
        }
        break;
    }

    case 2:
        if (battle_actor_pending_bit31_done(object) == 0) {
            break;
        }
        battle_character_start_action_motion(object, 3, -1);
        state->field_12 = 1;
        break;

    case 1:
        if (float_step_toward_limit(&state->field_11C, state->field_120, state->field_124) != 0) {
            inner->field_2C = (s32)(lbl_803482C0 * state->field_120);
            result = (s8)battle_actor_choose_record_for_motion(object, state->field_06, &output, state->field_08);
            switch (result) {
            case 2:
                battle_actor_start_motion(object, output);
                state->field_12 = 3;
                goto state_machine_common;
            case 1:
                battle_character_restart_looping_motion(object);
                break;
            }
            state->field_12 = 4;
        } else {
            inner->field_2C = (s32)(lbl_803482C0 * state->field_11C);
        }
        break;

    case 3:
        if (battle_actor_pending_bit31_done(object) == 0) {
            break;
        }
        battle_character_restart_looping_motion(object);
        state->field_12 = 4;
        break;

    case 4:
        state->field_12 = 5;
    case 5:
        result = battle_actor_move_finished(object);
        switch (result) {
        case 1:
        case 2:
            state->flags_EC |= 1;
            if (battle_character_start_action_motion(object, 4, -1) == 0) {
                state->flags_EC &= 0xFFFFFFFE;
            }
            state->field_12 = 7;
            break;
        }
        break;

    case 6:
        break;

    case 7:
        if (state->field_70 == 0) {
            break;
        }
        switch (game_rand() % 3) {
        case 0:
            battle_character_start_action_motion(object, 8, -1);
            break;
        case 1:
            battle_character_start_action_motion(object, 4, -1);
            break;
        case 2:
            battle_character_start_action_motion(object, 0xD, -1);
            break;
        }
        break;
    }

state_machine_common:
    switch (state->field_12) {
    case 7:
        battle_character_draw_and_advance(object, state->field_E6, 0, 0, state->field_02);
        break;
    default:
        battle_character_draw_and_advance(object, state->field_E4, 0, 0, state->field_02);
        break;
    }
}
