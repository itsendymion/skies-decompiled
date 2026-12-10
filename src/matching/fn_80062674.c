typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Record {
    u8 pad_00[6];
    s16 mode_06;
    u8 pad_08[0xE8];
    u32 flags_F0;
} Record;

typedef struct ContextInner {
    u8 pad_00[0x4C];
    Record *record_4C;
} ContextInner;

typedef struct Context {
    u8 pad_00[0x24];
    ContextInner *inner_24;
} Context;

typedef struct Payload {
    Context *context_00;
    s16 desired_mode_04;
    s16 previous_mode_06;
} Payload;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

typedef struct SharedState {
    u8 pad_00[8];
    f32 value_08;
    f32 value_0C;
    f32 value_10;
    u8 pad_14[0x14];
    f32 angle_28;
    u8 pad_2C[0x14];
    f32 value_40;
    f32 value_44;
    u8 pad_48[0x18];
    u32 phase_60;
    u8 pad_64[0x18];
    u32 flags_7C;
    u8 pad_80[8];
    s16 control_88;
    u8 pad_8A[4];
    s16 current_mode;
} SharedState;

extern SharedState *battle_cut_record;

extern s32 battle_character_start_action_motion(Context *context, s32 action, s32 slot);
extern f32 angle_sine_16bit(s32 phase);

void battle_command_fp_wait_task(Task *task)
{
    Payload *payload = task->payload_24;
    Context *context = payload->context_00;
    Record *record = context->inner_24->record_4C;
    s32 done;
    u32 flags;

    switch (payload->previous_mode_06) {
    case 3:
        switch (record->mode_06) {
        case 0x1A:
        case 0x1B:
        case 0x1C:
            battle_cut_record->flags_7C &= 0xBFFFFFFF;
            record->flags_F0 |= 0x80000000;
            battle_cut_record->control_88 = 0;
            battle_cut_record->flags_7C &= 0xF7FFFFFF;
            task->state_19 = 6;
            break;
        default:
            if (battle_cut_record->current_mode != payload->previous_mode_06) {
                battle_cut_record->flags_7C &= 0xBFFFFFFF;
                if (record->mode_06 != payload->desired_mode_04 &&
                    task->state_19 != 6) {
                    task->state_19 = 5;
                } else {
                    task->state_19 = 0;
                    battle_cut_record->control_88 = 0;
                }
            }
            break;
        }
        break;
    default:
        switch (record->mode_06) {
        case 0x0B:
        case 0x0C:
        case 0x0D:
        case 0x20:
            battle_cut_record->phase_60 = 0;
            battle_cut_record->value_0C = 0.0f;
            battle_cut_record->value_10 = 0.0f;
            battle_cut_record->value_44 = 0.0f;
            battle_cut_record->value_40 = 0.0f;
            battle_cut_record->control_88 = 0;
            battle_cut_record->flags_7C &= 0xF7FFFFFF;
            task->state_19 = 6;
            break;
        case 0x1A:
        case 0x1B:
        case 0x1C:
            record->flags_F0 |= 0x80000000;
            battle_cut_record->control_88 = 0;
            battle_cut_record->flags_7C &= 0xF7FFFFFF;
            task->state_19 = 6;
            break;
        default:
            if (record->mode_06 != payload->desired_mode_04 &&
                task->state_19 != 6) {
                task->state_19 = 5;
            }
            break;
        }
        break;
    }

    switch (task->state_19) {
    case 1:
        task->state_19 = 0;
        battle_cut_record->value_0C = 0.0f;
        battle_cut_record->value_44 = 0.0f;
        battle_cut_record->value_40 = 0.0f;
        battle_cut_record->control_88 = 0;
        battle_cut_record->flags_7C &= 0xF7FFFFFF;
        break;

    case 2:
        switch (battle_cut_record->current_mode) {
        case 4:
            done = 0;
            battle_cut_record->value_0C -= 0.2f;
            if (battle_cut_record->value_0C <= -3.2f) {
                battle_cut_record->value_0C = -3.2f;
                done = 1;
            }
            battle_cut_record->value_10 += 0.2f;
            if (battle_cut_record->value_10 >= 3.2f) {
                battle_cut_record->value_10 = 3.2f;
                done++;
            }
            battle_cut_record->angle_28 -= 10.0f;
            if (battle_cut_record->angle_28 <= 0.0f) {
                battle_cut_record->angle_28 = 0.0f;
                done++;
            }
            if (done == 3) {
                task->state_19 = 3;
            }
            break;
        default:
            task->state_19 = 4;
            break;
        }
        break;

    case 3:
        switch (battle_cut_record->current_mode) {
        case 4:
            battle_cut_record->value_08 = 4.0f;
            battle_cut_record->value_40 -= 10.0f;
            if (battle_cut_record->value_40 <= -90.0f) {
                battle_cut_record->value_40 = -90.0f;
                battle_character_start_action_motion(context, 0x1D, battle_cut_record->current_mode);
                task->state_19 = 3;
            }
            break;
        default:
            task->state_19 = 4;
            break;
        }
        break;

    case 0:
        battle_cut_record->control_88 = 0;
        battle_cut_record->value_0C = 0.0f;
        payload->previous_mode_06 = battle_cut_record->current_mode;

        switch (battle_cut_record->current_mode) {
        case 4:
            task->state_19 = 2;
            battle_character_start_action_motion(context, 2, -1);
            break;
        case -1:
            task->state_19 = 4;
            battle_character_start_action_motion(context, 2, -1);
            break;
        case 3:
            flags = battle_cut_record->flags_7C;
            battle_cut_record->flags_7C = flags | 0x40000000U;
            battle_cut_record->control_88 = 4;
        case 1:
        case 7:
            flags = battle_cut_record->flags_7C;
            battle_cut_record->flags_7C = flags | 0x08000000U;
        default:
            battle_character_start_action_motion(context, 0x1D, battle_cut_record->current_mode);
            task->state_19 = 4;
            break;
        }

        /* fall through */
    case 4:
        if (battle_cut_record->current_mode != payload->previous_mode_06) {
            task->state_19 = 1;
        }
        switch (battle_cut_record->current_mode) {
        case -1:
        case 6:
            battle_cut_record->angle_28 -= 5.0f;
            while (battle_cut_record->angle_28 < 0.0f) {
                battle_cut_record->angle_28 += 360.0f;
            }
            battle_cut_record->value_0C =
                0.5f * angle_sine_16bit((s32)battle_cut_record->phase_60);
            battle_cut_record->phase_60 += 0x5B0;
            break;
        case 1:
        case 7:
            battle_cut_record->angle_28 -= 2.5f;
            while (battle_cut_record->angle_28 < 0.0f) {
                battle_cut_record->angle_28 += 360.0f;
            }
            battle_cut_record->value_0C =
                2.0f * angle_sine_16bit((s32)battle_cut_record->phase_60);
            battle_cut_record->phase_60 += 0x2D8;
            battle_cut_record->value_44 -= 2.0f;
            if (battle_cut_record->value_44 < 0.0f) {
                battle_cut_record->value_44 += 360.0f;
            }
            break;
        case 3:
            break;
        }
        break;

    case 5:
        switch (payload->previous_mode_06) {
        case 3:
            battle_cut_record->control_88 = 0;
            task->state_19 = 6;
            break;
        case 1:
        case 7:
            done = 0;
            if (0.0f == battle_cut_record->value_0C ||
                record->mode_06 == 0x0C) {
                done = 1;
            } else if (battle_cut_record->value_0C > 0.0f) {
                battle_cut_record->value_0C =
                    2.0f * angle_sine_16bit((s32)battle_cut_record->phase_60);
                battle_cut_record->phase_60 += 0x71C;
                if (battle_cut_record->value_0C <= 0.0f) {
                    battle_cut_record->phase_60 = 0;
                    battle_cut_record->value_0C = 0.0f;
                    done = 1;
                }
            } else {
                battle_cut_record->value_0C =
                    2.0f * angle_sine_16bit((s32)battle_cut_record->phase_60);
                battle_cut_record->phase_60 += 0x71C;
                if (battle_cut_record->value_0C >= 0.0f) {
                    battle_cut_record->phase_60 = 0;
                    battle_cut_record->value_0C = 0.0f;
                    done = 1;
                }
            }
            if (battle_cut_record->value_44 <= 0.0f) {
                battle_cut_record->value_44 = 0.0f;
                done++;
            } else {
                battle_cut_record->value_44 -= 10.0f;
            }
            if (done == 2) {
                battle_cut_record->control_88 = 0;
                battle_cut_record->flags_7C &= 0xF7FFFFFF;
                task->state_19 = 6;
            }
            break;
        case 4:
            if (record->mode_06 == 0x0C) {
                battle_cut_record->control_88 = 0;
                task->state_19 = 6;
            } else {
                done = 0;
                battle_cut_record->value_0C += 0.2f;
                if (battle_cut_record->value_0C >= 0.0f) {
                    battle_cut_record->value_0C = 0.0f;
                    done = 1;
                }
                battle_cut_record->value_10 -= 0.2f;
                if (battle_cut_record->value_10 <= 0.0f) {
                    battle_cut_record->value_10 = 0.0f;
                    done++;
                }
                battle_cut_record->value_40 += 10.0f;
                if (battle_cut_record->value_40 >= 0.0f) {
                    battle_cut_record->value_40 = 0.0f;
                    done++;
                }
                if (done == 3) {
                    task->state_19 = 6;
                    battle_cut_record->control_88 = 0;
                }
            }
            break;
        default:
            battle_cut_record->control_88 = 0;
            task->state_19 = 6;
            break;
        }
        break;

    case 6:
        task->flags_18 |= 0x40;
        break;
    }
}
