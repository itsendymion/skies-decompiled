typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandScreenBullerTaskCopy {
    void *value_00;
    u8 pad_04[0x24];
    u32 words_28[3];
    u32 pad_34[6];
} BattleCommandScreenBullerTaskCopy;

typedef struct BattleCommandScreenBullerTaskOwner {
    u8 pad_00[0x08];
    int helper_08;
    u8 pad_0C[0x04];
    u32 flags_10;
    u8 pad_14[0x04];
    s16 threshold_18;
    s16 threshold_1A;
    u8 pad_1C[0x02];
    s16 mode_1E;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    f32 step_2C;
    f32 value_30;
    f32 value_34;
    f32 value_38;
} BattleCommandScreenBullerTaskOwner;

typedef struct BattleCommandScreenBullerTaskPayload {
    BattleCommandScreenBullerTaskCopy copy_00;
    u32 pad_4C;
    s16 count_50;
    u8 pad_52[0x02];
    void *source_54;
    f32 value_58;
    void *callback_5C;
    int callback_state_60;
    u8 pad_64[0x08];
    f32 vector_6C[4];
    u8 pad_7C[0x0C];
    void *callback_88;
    int callback_flags_8C;
    f32 value_90;
    f32 value_94;
    f32 value_98;
    f32 value_9C;
    f32 value_A0;
    f32 value_A4;
    u8 pad_A8[0x0C];
    BattleCommandScreenBullerTaskOwner *owner_B4;
} BattleCommandScreenBullerTaskPayload;

typedef struct BattleCommandScreenBullerTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandScreenBullerTaskPayload *payload_24;
} BattleCommandScreenBullerTaskTask;

typedef struct BattleCommandScreenBullerTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x154];
    int pending_1C4;
} BattleCommandScreenBullerTaskGlobals;

extern BattleCommandScreenBullerTaskGlobals battle_state;
extern const f32 lbl_80348820;
extern const f32 lbl_80348838;
extern const f32 lbl_8034883C;
extern const f32 lbl_80348844;
extern int capture_texture_setup_retry(void);
extern void battle_deferred_queue_append(void *callback, void *argument, int flags);
extern void battle_command_screen_effect(void);
extern void battle_mld_add_reference(int value);
extern void battle_mld_file_id_release(int value);
extern void capture_release_texture(void);
extern void battle_command_task_abort_check(void *value, u8 *state);

void battle_command_screen_buller_task(BattleCommandScreenBullerTaskTask *task) {
    BattleCommandScreenBullerTaskPayload *payload = task->payload_24;
    BattleCommandScreenBullerTaskPayload *active = 0;

    if (payload->copy_00.value_00 != 0) {
        active = payload;
    }

    switch (task->state_19) {
    case 0:
        if (payload->owner_B4->helper_08 != 0) {
            battle_mld_add_reference(payload->owner_B4->helper_08);
        } else {
            battle_mld_add_reference(1);
        }
        if (active != 0) {
            active->copy_00.words_28[0] =
                (s32)(lbl_80348844 * payload->owner_B4->value_30);
            active->copy_00.words_28[1] =
                (s32)(lbl_80348844 * payload->owner_B4->value_34);
            active->copy_00.words_28[2] =
                (s32)(lbl_80348844 * payload->owner_B4->value_38);
        }
        task->state_19 = 1;
        if (capture_texture_setup_retry() == 0) {
            task->state_19 = 3;
            return;
        }
        /* fall through */
    case 1:
        if (payload->count_50 != payload->owner_B4->threshold_18) {
            goto advance;
        }
        if (capture_texture_setup_retry() == 0) {
            task->state_19 = 3;
            return;
        }
        battle_state.flags_6C |= 0x40000000;
        payload->callback_state_60 = 0;
        payload->callback_5C = active;
        payload->vector_6C[0] = lbl_80348820;
        payload->vector_6C[1] = lbl_80348838;
        payload->vector_6C[2] = lbl_80348838;
        payload->vector_6C[3] = lbl_80348838;
        battle_deferred_queue_append(battle_command_screen_effect, &payload->callback_5C, 0);
        payload->callback_flags_8C = 0;
        payload->callback_88 = active;
        payload->value_98 = payload->owner_B4->step_2C;
        if (payload->value_98 < -1.0f) {
            payload->value_98 = -1.0f;
        }
        if (payload->value_98 > 0.0f) {
            payload->value_98 = 0.0f;
        }
        payload->value_9C = lbl_80348838 + payload->owner_B4->value_20;
        payload->value_A0 = lbl_80348838 + payload->owner_B4->value_24;
        payload->value_A4 = lbl_80348838;
        task->state_19 = 2;
        if (payload->owner_B4->mode_1E != 0) {
            payload->value_58 = payload->owner_B4->value_28;
            goto advance;
        } else {
            payload->value_58 = payload->owner_B4->step_2C;
            goto advance;
        }
        /* fall through */
    case 2:
        if (payload->count_50 == payload->owner_B4->mode_1E &&
            payload->owner_B4->mode_1E != 0) {
            battle_state.flags_6C &= ~0x40000000u;
        }
        if (payload->count_50 >= payload->owner_B4->threshold_18) {
            battle_deferred_queue_append(battle_command_screen_effect, &payload->callback_88, 0x80000000);
            if ((battle_state.flags_6C & 0x40000000U) != 0) {
                battle_deferred_queue_append(battle_command_screen_effect, &payload->callback_5C, 0);
            }
        }
        if (payload->count_50 >=
            payload->owner_B4->threshold_1A +
                (s16)(lbl_8034883C * (lbl_80348838 / payload->value_58))) {
            battle_state.flags_6C &= ~0x40000000u;
            task->state_19 = 4;
        }
        if (payload->count_50 < payload->owner_B4->threshold_1A) {
            goto advance;
        }
        payload->value_98 += payload->value_58;
        if (payload->value_98 < -1.0f) {
            payload->value_98 = -1.0f;
        }
        if (payload->value_98 > 0.0f) {
            payload->value_98 = 0.0f;
        }
        goto advance;
    case 0xF9:
        battle_state.flags_6C &= ~0x40000000u;
        /* fall through */
    case 4:
        capture_release_texture();
        /* fall through */
    case 3:
        if (payload->owner_B4->helper_08 != 0) {
            battle_mld_file_id_release(payload->owner_B4->helper_08);
        } else {
            battle_mld_file_id_release(1);
        }
        if ((payload->owner_B4->flags_10 & 0x00008000) != 0) {
            battle_state.flags_6C |= 0x800;
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    case 5:
        capture_release_texture();
        if ((payload->owner_B4->flags_10 & 0x00008000) != 0) {
            battle_state.flags_6C |= 0x800;
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        goto advance;
    }

advance:
    payload->count_50++;
    battle_command_task_abort_check(payload->owner_B4, &task->state_19);
}
