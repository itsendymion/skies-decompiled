typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandCameraEffectTaskCurve {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
} BattleCommandCameraEffectTaskCurve;

typedef struct BattleCommandCameraEffectTaskSource {
    u8 pad_00[0x14];
    u32 flags_14;
    s16 first_frame_18;
    s16 last_frame_1A;
    f32 position_1C[3];
} BattleCommandCameraEffectTaskSource;

typedef struct BattleCommandCameraEffectTaskPayload {
    s16 frame_00;
    u8 pad_02[0x06];
    s16 curve_index_08;
    u8 pad_0A[0x02];
    BattleCommandCameraEffectTaskCurve curve_0C;
    u16 curve_count_20;
    u8 pad_22[0x02];
    BattleCommandCameraEffectTaskSource *source_24;
} BattleCommandCameraEffectTaskPayload;

typedef struct BattleCommandCameraEffectTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandCameraEffectTaskPayload *payload_24;
} BattleCommandCameraEffectTaskTask;

typedef struct BattleCommandCameraEffectTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandCameraEffectTaskGlobals;

extern BattleCommandCameraEffectTaskGlobals battle_state;
extern const f32 lbl_80348820;
extern const f32 lbl_80348864;
extern s32 oscillation_count_settle_steps(const BattleCommandCameraEffectTaskCurve *curve);
extern s32 oscillation_after_steps(const BattleCommandCameraEffectTaskCurve *curve, s16 index, f32 *value);
extern void battle_camera_shake_set_offset(f32 *value);
extern void battle_camera_shake_set_angles(f32 *value);
extern void battle_command_task_abort_check(BattleCommandCameraEffectTaskSource *source, u8 *state);

void battle_command_camera_effect_task(BattleCommandCameraEffectTaskTask *task) {
    f32 value;
    f32 first[3] = {0.0f, 0.0f, 0.0f};
    f32 second[3] = {0.0f, 0.0f, 0.0f};
    BattleCommandCameraEffectTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0: {
        payload->curve_0C.a = payload->source_24->position_1C[0];
        payload->curve_0C.b = payload->source_24->position_1C[1];
        payload->curve_0C.c = payload->source_24->position_1C[2];
        payload->curve_0C.d = lbl_80348820;
        payload->curve_0C.e = lbl_80348864;
        payload->curve_count_20 = oscillation_count_settle_steps(&payload->curve_0C);
        if (payload->curve_count_20 > 0x12C) {
            payload->curve_count_20 = 0x12C;
        }
        task->state_19 = 1;
    }
        /* fall through */
    case 1: {
        if (payload->frame_00 >= payload->source_24->first_frame_18) {
            if (payload->curve_index_08 >= payload->curve_count_20) {
                task->state_19 = 0xFA;
            } else {
                oscillation_after_steps(&payload->curve_0C, payload->curve_index_08, &value);
                if ((payload->source_24->flags_14 & 0x40000000) != 0) {
                    first[0] = value;
                }
                if ((payload->source_24->flags_14 & 0x80000000) != 0) {
                    first[1] = value;
                }
                if ((payload->source_24->flags_14 & 0x20000000) != 0) {
                    first[2] = value;
                }
                battle_camera_shake_set_offset(first);
                if ((payload->source_24->flags_14 & 0x08000000) != 0) {
                    second[0] = value;
                }
                if ((payload->source_24->flags_14 & 0x10000000) != 0) {
                    second[1] = value;
                }
                if ((payload->source_24->flags_14 & 0x04000000) != 0) {
                    second[2] = value;
                }
                battle_camera_shake_set_angles(second);
            }
            payload->curve_index_08++;
        }
        if (payload->source_24->first_frame_18 < payload->source_24->last_frame_1A &&
            payload->frame_00 >= payload->source_24->last_frame_1A) {
            task->state_19 = 0xFA;
        }
        break;
    }
    case 0xF9:
    case 0xFA:
        battle_camera_shake_set_offset(first);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->frame_00++;
    battle_command_task_abort_check(payload->source_24, &task->state_19);
}
