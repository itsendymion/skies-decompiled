typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandExtCharaTaskResource {
    u8 pad_00[0x02];
    s16 kind_02;
    u8 pad_04[0x4C];
    s32 flags_50;
    u8 pad_54[0x10C];
    f32 value_160;
    f32 value_164;
    u8 pad_168[0x12E];
    u8 mode_296;
} BattleCommandExtCharaTaskResource;

typedef struct BattleCommandExtCharaTaskMiddle {
    u8 pad_00[0x4C];
    BattleCommandExtCharaTaskResource *resource_4C;
} BattleCommandExtCharaTaskMiddle;

typedef struct BattleCommandExtCharaTaskObject {
    u8 pad_00[0x24];
    BattleCommandExtCharaTaskMiddle *middle_24;
} BattleCommandExtCharaTaskObject;

typedef struct BattleCommandExtCharaTaskConfig {
    u8 pad_00[0x10];
    u32 value_10;
    s16 threshold_14;
    s16 threshold_16;
    f32 value_18;
    f32 value_1C;
    s16 value_20;
    s16 value_22;
    s16 value_24;
    s16 value_26;
    s16 value_28;
    s16 threshold_2A;
} BattleCommandExtCharaTaskConfig;

typedef struct BattleCommandExtCharaTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    BattleCommandExtCharaTaskObject *object_04;
    BattleCommandExtCharaTaskObject *object_08;
    u8 value_0C;
    u8 value_0D;
    u8 pad_0E[0x02];
    u32 value_10;
    u8 pad_14[0x04];
    f32 value_18;
    s32 value_1C;
    BattleCommandExtCharaTaskConfig *config_20;
} BattleCommandExtCharaTaskPayload;

typedef struct BattleCommandExtCharaTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandExtCharaTaskPayload *payload_24;
} BattleCommandExtCharaTaskTask;

typedef struct BattleCommandExtCharaTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandExtCharaTaskGlobals;

extern BattleCommandExtCharaTaskGlobals battle_state;
extern s32 battle_mode_state;
extern f32 lbl_80348874;
extern const f32 lbl_80348880;
extern const f32 lbl_80348884;
extern const f32 lbl_80348888;

extern f32 angle_sine_16bit(s32 angle);
extern void battle_ext_chara_deferred_draw(void);
extern void battle_deferred_queue_append(void (*callback)(void), void *argument, s32 flags);
extern void battle_two_pass_enable(void);
extern int battle_command_task_abort_check(BattleCommandExtCharaTaskConfig *config, u8 *state);

/*
 * "EXT CHARA" task: after the start threshold, queue the battle_ext_chara_deferred_draw
 * model render each frame with a sine-driven alpha, until the config
 * end frame (+0x16, < 900).
 */
void battle_command_ext_chara_task(BattleCommandExtCharaTaskTask *task) {
    BattleCommandExtCharaTaskPayload *payload = task->payload_24;
    BattleCommandExtCharaTaskObject *object = payload->object_04;
    BattleCommandExtCharaTaskResource *resource = object->middle_24->resource_4C;

    switch (task->state_19) {
    case 0:
        payload->object_08 = object;
        /* The payload from +0x08 is the battle_ext_chara_deferred_draw render block. */
        payload->value_1C = payload->config_20->value_26 << 11;
        payload->value_1C |= payload->config_20->value_28 << 8;
        payload->value_18 = payload->config_20->value_1C;
        payload->value_0D = payload->config_20->value_20;
        payload->value_10 = payload->config_20->value_10;
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->count_00 >= payload->config_20->threshold_14) {
            task->state_19 = 2;
            resource->flags_50 |= 0x02000000;
        }
        break;
    case 2: {
        f32 current_value;
        if (payload->config_20->threshold_2A != 0 &&
            payload->count_00 >= payload->config_20->threshold_2A) {
            current_value = payload->value_18;
            if (current_value >= 0.0f) {
                payload->value_18 = 0.0f;
                goto update_resource;
            }
        }
        {
            /* lbl_80348888 = 182.04445, lbl_80348884 = 1.5, lbl_80348880 = 1.0. */
            s32 frame = (s32)(lbl_80348888 * payload->count_00);
            f32 frame_value = (f32)frame;
            s32 angle =
                (s32)(frame_value * payload->config_20->value_18 * lbl_80348884);
            payload->value_18 = lbl_80348880 - angle_sine_16bit(angle);
            if (payload->value_18 > 0.0f) {
                if (payload->config_20->threshold_2A != 0 &&
                    payload->count_00 >= payload->config_20->threshold_2A) {
                    payload->value_18 = 0.0f;
                } else {
                    /* lbl_80348874 = -1.0. */
                    payload->value_18 *= lbl_80348874;
                }
            }
        }
    update_resource:
        resource->flags_50 |= 0x02000000;
        payload->value_0C = resource->mode_296;
        if (payload->config_20->value_22 > payload->config_20->threshold_14 &&
            payload->count_00 >= payload->config_20->value_22) {
            payload->value_0D = payload->config_20->value_24;
        }
        /* End frame +0x16; 900 or more means no end frame. */
        if (payload->count_00 >= payload->config_20->threshold_16 &&
            payload->config_20->threshold_16 < 900) {
            resource->flags_50 &= ~0x02000000u;
            resource->value_164 = 0.0f;
            task->state_19 = 0xFA;
        }
        battle_deferred_queue_append(battle_ext_chara_deferred_draw, &payload->object_08, 0);
        /* Battle phase 4, kind 157: extra hook (meaning unknown). */
        if (battle_mode_state == 4 && resource->kind_02 == 157) {
            battle_two_pass_enable();
        }
        break;
    }
    case 0xF9:
        resource->flags_50 &= ~0x02000000u;
        /* fall through */
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(payload->config_20, &task->state_19);
}
