typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct {
    float values[3];
} Vec3;

typedef struct {
    u8 pad_00[0x10];
    u32 type_10;
    s16 start_14;
    s16 finish_16;
    s16 first_duration_18;
    s16 second_duration_1A;
    s16 argument_1C;
    u8 pad_1E[2];
    Vec3 source_20;
    s16 resource_index_2C;
    u8 pad_2E[2];
    Vec3 target_30;
    float base_first_3C;
    float base_second_40;
    s16 vector_jitter_start_44;
    s16 vector_jitter_end_46;
    float vector_jitter_scale_48;
    s16 vector_jitter_step_4C;
    s16 vector_jitter_base_4E;
    s16 scalar_jitter_start_50;
    s16 scalar_jitter_end_52;
    float scalar_jitter_scale_54;
    s16 scalar_jitter_step_58;
    s16 scalar_jitter_base_5A;
    s16 period_5C;
    u8 pad_5E[2];
    float first_ramp_60;
    s16 first_ramp_start_64;
    s16 first_ramp_end_66;
    float second_ramp_68;
    s16 second_ramp_start_6C;
    s16 second_ramp_end_6E;
} EffectConfig;

typedef struct {
    u8 mode_00;
    u8 pad_01[3];
    u32 flags_04;
    s16 resource_index_08;
    u8 pad_0A[2];
    Vec3 first_0C;
    u8 pad_18[0x18];
    Vec3 second_30;
    u8 pad_3C[0x0C];
    float first_scalar_48;
    float second_scalar_4C;
    u8 pad_50[0x14];
} EffectControl;

typedef struct {
    s16 frame_00;
    s16 modulation_frame_02;
    void *context_04;
    void *transform_08;
    u8 pad_0C[4];
    Vec3 step_10;
    Vec3 source_1C;
    Vec3 current_28;
    float base_first_34;
    float base_second_38;
    EffectControl control_3C;
    u8 pad_A0[8];
    EffectConfig *config_A8;
} EffectWork;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    EffectWork *work_24;
} Task;

typedef struct {
    u8 pad_00[0x1C4];
    int pending_1C4;
} TaskGlobals;

extern TaskGlobals battle_state;
extern float lbl_80348700;
extern int battle_light_registry_slot_is_free(s16 index);
extern void battle_descriptor_registry_slot_init(s16 index, void *control, Task *task);
extern void battle_effect_attachment_matrix_create(u32 type, void *context, s16 argument,
                        void **transform);
extern void battle_effect_attachment_matrix_free(u32 type, void *context, u32 argument,
                        void **transform);
extern void battle_character_aim_at_last_node(const void *source, void *destination, void *context);
extern void battle_object_local_to_world(const void *source, void *destination, void *context);
extern void battle_vector_copy(const void *source, void *destination);
extern void battle_point_transform_optional(const void *source, void *destination, void *object);
extern void battle_effect_channels_apply(void *control);
extern int battle_descriptor_registry_release(void *task);
extern float angle_sine_16bit(int value);
extern int battle_command_task_abort_check(EffectConfig *config, u8 *state);
extern void *memset(void *destination, int value, unsigned int size);

#pragma fp_contract on
void battle_command_point_light_task(Task *task)
{
    EffectWork *work = task->work_24;
    s16 index = work->config_A8->resource_index_2C;

    switch (task->state_19) {
    case 0:
        if (work->frame_00 < work->config_A8->start_14) break;
        if (battle_light_registry_slot_is_free(index) == 0) {
            task->state_19 = 3;
            break;
        }
        battle_descriptor_registry_slot_init(index, &work->control_3C, task);
        battle_effect_attachment_matrix_create(work->config_A8->type_10, work->context_04,
                    work->config_A8->argument_1C, &work->transform_08);
        {
            s16 i;

            for (i = 0; i < 3; i++) {
                if (work->config_A8->first_duration_18 != 0) {
                    work->step_10.values[i] =
                        work->config_A8->target_30.values[i] /
                        work->config_A8->first_duration_18;
                    work->current_28.values[i] = work->step_10.values[i];
                } else {
                    work->current_28.values[i] =
                        work->config_A8->target_30.values[i];
                }
            }
        }
        work->base_first_34 = work->config_A8->base_first_3C;
        work->base_second_38 = work->config_A8->base_second_40;
        task->state_19 = 2;
        break;

    case 2:
        if (work->frame_00 <
            work->config_A8->start_14 + work->config_A8->first_duration_18) {
            work->current_28.values[0] += work->step_10.values[0];
            work->current_28.values[1] += work->step_10.values[1];
            work->current_28.values[2] += work->step_10.values[2];
        }

        if (work->frame_00 >=
            work->config_A8->finish_16 + work->config_A8->second_duration_1A) {
            task->state_19 = 250;
            goto prepare_control;
        }
        if (work->frame_00 == work->config_A8->finish_16) {
            if (work->config_A8->second_duration_1A != 0) {
                work->step_10.values[0] = work->config_A8->target_30.values[0] /
                                  work->config_A8->second_duration_1A;
                work->current_28.values[0] -= work->step_10.values[0];
                work->step_10.values[1] = work->config_A8->target_30.values[1] /
                                  work->config_A8->second_duration_1A;
                work->current_28.values[1] -= work->step_10.values[1];
                work->step_10.values[2] = work->config_A8->target_30.values[2] /
                                  work->config_A8->second_duration_1A;
                work->current_28.values[2] -= work->step_10.values[2];
            } else {
                task->state_19 = 250;
                goto prepare_control;
            }
        } else if (work->frame_00 > work->config_A8->finish_16) {
            work->current_28.values[0] -= work->step_10.values[0];
            work->current_28.values[1] -= work->step_10.values[1];
            work->current_28.values[2] -= work->step_10.values[2];
        }

prepare_control:
        if (work->transform_08 == 0) {
            switch (work->config_A8->type_10 & 0xF) {
            case 3:
                battle_character_aim_at_last_node(&work->config_A8->source_20,
                            &work->source_1C, work->context_04);
                break;
            case 0:
                battle_object_local_to_world(&work->config_A8->source_20,
                            &work->source_1C, work->context_04);
                break;
            case 1:
                battle_vector_copy(&work->config_A8->source_20, &work->source_1C);
                break;
            }
        } else {
            battle_point_transform_optional(&work->config_A8->source_20,
                        &work->source_1C, work->transform_08);
        }
        memset(&work->control_3C, 0, 0x64);
        work->control_3C.mode_00 = 4;
        work->control_3C.resource_index_08 = work->config_A8->resource_index_2C;
        battle_vector_copy(&work->source_1C, &work->control_3C.first_0C);
        battle_vector_copy(&work->current_28, &work->control_3C.second_30);
        work->control_3C.first_scalar_48 = work->config_A8->base_first_3C;
        work->control_3C.second_scalar_4C = work->config_A8->base_second_40;

        if (work->config_A8->period_5C != 0) {
            if (work->modulation_frame_02 % work->config_A8->period_5C == 0) {
                work->control_3C.flags_04 |= 0x40000000U;
            }
        } else {
            work->control_3C.flags_04 |= 0x40000000U;
        }

        if (work->frame_00 >= work->config_A8->scalar_jitter_start_50 &&
            work->frame_00 < work->config_A8->scalar_jitter_end_52) {
            int phase = work->modulation_frame_02 *
                        work->config_A8->scalar_jitter_step_58 +
                        work->config_A8->scalar_jitter_base_5A;
            float jitter = angle_sine_16bit(
                (int)(lbl_80348700 * (float)phase)) *
                work->config_A8->scalar_jitter_scale_54;
            work->control_3C.first_scalar_48 += jitter;
            work->control_3C.second_scalar_4C += jitter;
        }

        if (work->frame_00 >= work->config_A8->first_ramp_start_64 &&
            work->frame_00 < work->config_A8->first_ramp_end_66) {
            work->control_3C.first_scalar_48 +=
                work->config_A8->first_ramp_60 *
                (work->frame_00 - work->config_A8->first_ramp_start_64);
        } else if (work->frame_00 >= work->config_A8->first_ramp_end_66) {
            work->control_3C.first_scalar_48 +=
                work->config_A8->first_ramp_60 *
                (work->config_A8->first_ramp_end_66 -
                 work->config_A8->first_ramp_start_64);
        }

        if (work->frame_00 >= work->config_A8->second_ramp_start_6C &&
            work->frame_00 < work->config_A8->second_ramp_end_6E) {
            work->control_3C.second_scalar_4C +=
                work->config_A8->second_ramp_68 *
                (work->frame_00 - work->config_A8->second_ramp_start_6C);
        } else if (work->frame_00 >= work->config_A8->second_ramp_end_6E) {
            work->control_3C.second_scalar_4C +=
                work->config_A8->second_ramp_68 *
                (work->config_A8->second_ramp_end_6E -
                 work->config_A8->second_ramp_start_6C);
        }

        if (work->frame_00 >= work->config_A8->vector_jitter_start_44 &&
            work->frame_00 < work->config_A8->vector_jitter_end_46) {
            int phase = work->modulation_frame_02 *
                        work->config_A8->vector_jitter_step_4C +
                        work->config_A8->vector_jitter_base_4E;
            float jitter = angle_sine_16bit(
                (int)(lbl_80348700 * (float)phase)) *
                work->config_A8->vector_jitter_scale_48;
            work->control_3C.second_30.values[0] += jitter;
            work->control_3C.second_30.values[1] += jitter;
            work->control_3C.second_30.values[2] += jitter;
        }
        battle_effect_channels_apply(&work->control_3C);
        work->modulation_frame_02++;
        break;

    case 249:
    case 250:
        memset(&work->control_3C, 0, 0x64);
        work->control_3C.resource_index_08 = work->config_A8->resource_index_2C;
        work->control_3C.mode_00 = 4;
        battle_effect_channels_apply(&work->control_3C);
        battle_descriptor_registry_release(task);
        task->state_19 = 3;
        break;

    case 3:
    case 248:
        battle_effect_attachment_matrix_free(work->config_A8->type_10, work->context_04,
                    work->config_A8->argument_1C, &work->transform_08);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    work->frame_00++;
    switch (task->state_19) {
    case 0:
        if (battle_command_task_abort_check(work->config_A8, &task->state_19) != 0) {
            task->state_19 = 248;
        }
        /* fall through */
    case 3:
        return;
    default:
        battle_command_task_abort_check(work->config_A8, &task->state_19);
        break;
    }
}
#pragma fp_contract reset
