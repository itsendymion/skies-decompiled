typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct BattleCommandScreenEffTaskResource {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 threshold_14;
    s16 threshold_16;
    u8 pad_18[0x04];
    s16 start_1C;
    s16 end_1E;
    s16 initial_20;
    s16 initial_22;
    s16 initial_24;
    u8 pad_26[0x02];
    f32 value_28;
    f32 scale_2C;
    s16 angle_x_30;
    s16 angle_y_32;
    s16 duration_x_34;
    s16 duration_y_36;
    f32 value_38;
    f32 delta_3C;
    f32 value_40;
} BattleCommandScreenEffTaskResource;

typedef struct BattleCommandScreenEffTaskPayload {
    s16 count_00;
    u8 pad_02[0x1E];
    f32 value_20;
    f32 value_24;
    f32 value_28;
    f32 value_2C;
    f32 value_30;
    s16 value_34;
    s16 value_36;
    s16 value_38;
    u8 pad_3A[0x02];
    BattleCommandScreenEffTaskResource *resource_3C;
} BattleCommandScreenEffTaskPayload;

typedef struct BattleCommandScreenEffTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandScreenEffTaskPayload *payload_24;
} BattleCommandScreenEffTaskTask;

typedef struct BattleCommandScreenEffTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x154];
    s32 pending_1C4;
} BattleCommandScreenEffTaskGlobals;

extern BattleCommandScreenEffTaskGlobals battle_state;
extern const f32 lbl_8034886C;
extern const f32 lbl_80348888;
extern const f64 lbl_80348878;
extern int capture_texture_setup_retry(void);
extern void battle_deferred_queue_append(void *callback, void *argument, int flags);
extern void battle_draw_fullscreen_fade(void);
extern void capture_release_texture(void);
extern f32 angle_sine_16bit(s32 angle);
extern void battle_command_task_abort_check(BattleCommandScreenEffTaskResource *resource, u8 *state);

void battle_command_screen_eff_task(BattleCommandScreenEffTaskTask *task) {
    BattleCommandScreenEffTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        payload->value_20 = payload->resource_3C->value_28;
        payload->value_34 = payload->resource_3C->initial_20;
        payload->value_36 = payload->resource_3C->initial_22;
        payload->value_38 = payload->resource_3C->initial_24;
        payload->value_30 = payload->resource_3C->value_38;
        task->state_19 = 1;
        if (capture_texture_setup_retry() == 0) {
            task->state_19 = 3;
            return;
        }
        /* fall through */
    case 1:
        if (payload->count_00 < payload->resource_3C->threshold_14) {
            break;
        }
        if ((battle_state.flags_6C & 0x40000000) == 0) {
            if (capture_texture_setup_retry() == 0) {
                task->state_19 = 3;
                return;
            }
            task->state_19 = 2;
            battle_state.flags_6C |= 0x40000000;
        } else {
            task->state_19 = 2;
        }
        /* fall through */
    case 2:
        payload->value_24 = (f32)payload->resource_3C->angle_x_30;
        payload->value_28 = (f32)payload->resource_3C->angle_y_32;
        if (payload->resource_3C->duration_x_34 != 0) {
            f32 angle = angle_sine_16bit(
                (s32)(payload->resource_3C->scale_2C * (f32)payload->count_00 *
                      lbl_80348888));
            payload->value_24 = (f32)payload->resource_3C->duration_x_34 * angle +
                                payload->value_24;
        }
        if (payload->resource_3C->duration_y_36 != 0) {
            f32 angle = angle_sine_16bit(
                (s32)(payload->resource_3C->scale_2C * (f32)payload->count_00 *
                      lbl_80348888));
            payload->value_28 = (f32)payload->resource_3C->duration_y_36 * angle +
                                payload->value_28;
        }
        if (payload->count_00 == payload->resource_3C->start_1C &&
            payload->resource_3C->value_38 != payload->resource_3C->value_40) {
            if (payload->resource_3C->delta_3C == lbl_8034886C) {
            } else {
                payload->value_30 = payload->resource_3C->value_40;
            }
        }
        if (payload->count_00 >= payload->resource_3C->start_1C &&
            payload->count_00 < payload->resource_3C->end_1E) {
            payload->value_30 += payload->resource_3C->delta_3C;
        }
        if ((battle_state.flags_6C & 0x40000000) == 0) {
            task->state_19 = 0xFA;
            break;
        }
        if (payload->count_00 >= payload->resource_3C->threshold_16 &&
            payload->resource_3C->threshold_16 < 0x384) {
            task->state_19 = 0xFA;
        }
        battle_deferred_queue_append(battle_draw_fullscreen_fade, (u8 *)payload + 0x10, 0);
        break;
    case 0xF9:
    case 0xFA:
        if ((payload->resource_3C->flags_10 & 0x00008000) != 0) {
            battle_state.flags_6C &= ~0x40000000u;
            capture_release_texture();
        }
        /* fall through */
    case 3:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(payload->resource_3C, &task->state_19);
}
