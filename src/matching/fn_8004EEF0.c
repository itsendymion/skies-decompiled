typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    u8 pad_00[0x14];
    s16 start_14;
    s16 finish_16;
    s16 first_duration_18;
    s16 second_duration_1A;
    s16 resource_index_1C;
    u8 pad_1E[2];
    Vec3 first_source_20;
    Vec3 second_source_2C;
    s16 jitter_start_38;
    s16 jitter_end_3A;
    float jitter_scale_3C;
    s16 jitter_step_40;
    s16 jitter_base_42;
    s16 period_44;
} EffectConfig;

typedef struct {
    u8 pad_00[0x0C];
    Vec3 first_0C;
    u8 pad_18[0x18];
    Vec3 second_30;
    Vec3 third_3C;
} EffectObject;

typedef struct {
    s16 frame_00;
    s16 jitter_frame_02;
    u8 pad_04[4];
    Vec3 first_step_08;
    Vec3 second_step_14;
    Vec3 third_step_20;
    Vec3 first_value_2C;
    Vec3 second_value_38;
    Vec3 third_value_44;
    Vec3 second_target_50;
    Vec3 first_target_5C;
    Vec3 third_target_68;
    Vec3 third_default_74;
    u8 control_80;
    u8 pad_81[3];
    u32 control_flags_84;
    s16 resource_index_88;
    u8 pad_8A[2];
    Vec3 control_third_8C;
    u8 pad_98[0x18];
    Vec3 control_first_B0;
    Vec3 control_second_BC;
    u8 pad_C8[0x1C];
    int owns_resource_E4;
    u32 resource_state_E8;
    EffectConfig *config_EC;
} EffectWork;

typedef struct {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    EffectWork *work_24;
} Task;

typedef struct { u8 pad_00[8]; u32 flags_08; } SharedFlags;
typedef struct { u8 pad_00[0x1C4]; int pending_1C4; } TaskGlobals;

extern SharedFlags battle_stage_state;
extern TaskGlobals battle_state;
extern float lbl_80348700;
extern const float lbl_80348720;
extern const float lbl_80348724;
extern const float lbl_80348728;

extern void battle_mld_add_reference(int resource);
extern void battle_mld_file_id_release(int resource);
extern int battle_light_registry_get_value(s16 index);
extern EffectObject *battle_descriptor_registry_entry(s16 index);
extern int battle_light_registry_slot_is_free(s16 index);
extern void battle_light_registry_set_value(s16 index, int value);
extern void battle_descriptor_registry_slot_init(s16 index, void *control, Task *task);
extern void battle_vector_copy(const void *source, void *destination);
extern void vec3_interpolation_deltas(EffectObject *context, Vec3 *step, Vec3 *value,
                        const Vec3 *source, s16 count, signed char mode);
extern void battle_effect_channels_apply(void *control);
extern float angle_sine_16bit(int value);
extern void battle_command_task_abort_check(EffectConfig *config, u8 *state);

void battle_command_stage_light_task(Task *task)
{
    EffectWork *work = task->work_24;
    s16 index = work->config_EC->resource_index_1C;
    EffectObject *object;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(1);
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (work->frame_00 < work->config_EC->start_14) break;

        if (index == 0) {
            float default_x;

            work->resource_state_E8 = battle_light_registry_get_value(index);
            switch (work->resource_state_E8) {
            case 1:
                work->resource_state_E8 = 0;
                break;
            }
            object = battle_descriptor_registry_entry(index);
            battle_vector_copy(&object->third_3C, &work->first_target_5C);
            battle_vector_copy(&object->second_30, &work->second_target_50);
            battle_vector_copy(&object->first_0C, &work->third_target_68);
            default_x = lbl_80348720;
            work->third_default_74.x = default_x;
            work->third_default_74.y = lbl_80348724;
            work->third_default_74.z = lbl_80348728;
            battle_stage_state.flags_08 |= 0x02000000U;
        }

        if (battle_light_registry_slot_is_free(index) == 0) {
            if (index == 0) {
                work->owns_resource_E4 = 1;
                battle_light_registry_set_value(index, 1);
                object = battle_descriptor_registry_entry(index);
                if (work->config_EC->first_duration_18 != 0) {
                    vec3_interpolation_deltas(object, &work->second_step_14,
                                &work->second_value_38,
                                &work->config_EC->second_source_2C,
                                work->config_EC->first_duration_18, 0);
                    vec3_interpolation_deltas(object, &work->first_step_08,
                                &work->first_value_2C,
                                &work->config_EC->first_source_20,
                                work->config_EC->first_duration_18, 1);
                    vec3_interpolation_deltas(object, &work->third_step_20,
                                &work->third_value_44, &work->third_default_74,
                                work->config_EC->first_duration_18, 2);
                } else {
                    work->first_value_2C.x = work->config_EC->first_source_20.x;
                    work->second_value_38.x = work->config_EC->second_source_2C.x;
                    work->third_value_44.x = work->third_default_74.x;
                    work->first_value_2C.y = work->config_EC->first_source_20.y;
                    work->second_value_38.y = work->config_EC->second_source_2C.y;
                    work->third_value_44.y = work->third_default_74.y;
                    work->first_value_2C.z = work->config_EC->first_source_20.z;
                    work->second_value_38.z = work->config_EC->second_source_2C.z;
                    work->third_value_44.z = work->third_default_74.z;
                }
            } else {
                task->state_19 = 250;
                return;
            }
        } else {
            work->owns_resource_E4 = 0;
            battle_descriptor_registry_slot_init(index, &work->control_80, task);
            if (work->config_EC->first_duration_18 != 0) {
                vec3_interpolation_deltas(0, &work->second_step_14,
                            &work->second_value_38,
                            &work->config_EC->second_source_2C,
                            work->config_EC->first_duration_18, 0);
                vec3_interpolation_deltas(0, &work->first_step_08,
                            &work->first_value_2C,
                            &work->config_EC->first_source_20,
                            work->config_EC->first_duration_18, 1);
                vec3_interpolation_deltas(0, &work->third_step_20,
                            &work->third_value_44, &work->third_default_74,
                            work->config_EC->first_duration_18, 2);
            } else {
                work->first_value_2C.x = work->config_EC->first_source_20.x;
                work->second_value_38.x = work->config_EC->second_source_2C.x;
                work->third_value_44.x = work->third_default_74.x;
                work->first_value_2C.y = work->config_EC->first_source_20.y;
                work->second_value_38.y = work->config_EC->second_source_2C.y;
                work->third_value_44.y = work->third_default_74.y;
                work->first_value_2C.z = work->config_EC->first_source_20.z;
                work->second_value_38.z = work->config_EC->second_source_2C.z;
                work->third_value_44.z = work->third_default_74.z;
            }
        }
        task->state_19 = 3;
        break;

    case 3:
        if (work->frame_00 < work->config_EC->start_14 + work->config_EC->first_duration_18) {
            work->first_value_2C.x += work->first_step_08.x;
            work->second_value_38.x += work->second_step_14.x;
            work->third_value_44.x += work->third_step_20.x;
            work->first_value_2C.y += work->first_step_08.y;
            work->second_value_38.y += work->second_step_14.y;
            work->third_value_44.y += work->third_step_20.y;
            work->first_value_2C.z += work->first_step_08.z;
            work->second_value_38.z += work->second_step_14.z;
            work->third_value_44.z += work->third_step_20.z;
        }

        if (work->frame_00 >= work->config_EC->finish_16 + work->config_EC->second_duration_1A) {
            task->state_19 = 250;
            goto prepare_control;
        }
        if (work->frame_00 == work->config_EC->finish_16) {
            if (work->config_EC->second_duration_1A != 0) {
                object = battle_descriptor_registry_entry(index);
                if (battle_light_registry_slot_is_free(index) == 0) {
                    vec3_interpolation_deltas(object, &work->second_step_14,
                                &work->second_value_38, &work->first_target_5C,
                                work->config_EC->second_duration_1A, 4);
                    vec3_interpolation_deltas(object, &work->first_step_08,
                                &work->first_value_2C, &work->second_target_50,
                                work->config_EC->second_duration_1A, 4);
                    vec3_interpolation_deltas(object, &work->third_step_20,
                                &work->third_value_44, &work->third_target_68,
                                work->config_EC->second_duration_1A, 4);
                } else {
                    vec3_interpolation_deltas(0, &work->second_step_14,
                                &work->second_value_38, &work->config_EC->second_source_2C,
                                work->config_EC->second_duration_1A, 4);
                    vec3_interpolation_deltas(0, &work->first_step_08,
                                &work->first_value_2C, &work->config_EC->first_source_20,
                                work->config_EC->second_duration_1A, 4);
                    vec3_interpolation_deltas(0, &work->third_step_20,
                                &work->third_value_44, &work->third_default_74,
                                work->config_EC->second_duration_1A, 4);
                }
            } else {
                task->state_19 = 250;
                goto prepare_control;
            }
        } else if (work->frame_00 > work->config_EC->finish_16) {
            work->first_value_2C.x += work->first_step_08.x;
            work->second_value_38.x += work->second_step_14.x;
            work->third_value_44.x += work->third_step_20.x;
            work->first_value_2C.y += work->first_step_08.y;
            work->second_value_38.y += work->second_step_14.y;
            work->third_value_44.y += work->third_step_20.y;
            work->first_value_2C.z += work->first_step_08.z;
            work->second_value_38.z += work->second_step_14.z;
            work->third_value_44.z += work->third_step_20.z;
        }

prepare_control:
        work->control_flags_84 = 0;
        work->control_80 = 4;
        work->resource_index_88 = work->config_EC->resource_index_1C;
        battle_vector_copy(&work->second_value_38, &work->control_second_BC);
        battle_vector_copy(&work->first_value_2C, &work->control_first_B0);
        battle_vector_copy(&work->third_value_44, &work->control_third_8C);
        if (work->config_EC->period_44 != 0) {
            if (work->jitter_frame_02 % work->config_EC->period_44 == 0) {
                work->control_flags_84 |= 0x40000000U;
            }
        } else {
            work->control_flags_84 |= 0x40000000U;
        }
        if (work->frame_00 < work->config_EC->finish_16 &&
            work->frame_00 >= work->config_EC->jitter_start_38 &&
            work->frame_00 < work->config_EC->jitter_end_3A) {
            int phase = work->jitter_frame_02 *
                        work->config_EC->jitter_step_40 +
                        work->config_EC->jitter_base_42;
            float jitter = angle_sine_16bit(
                (int)(lbl_80348700 * (float)phase)) *
                work->config_EC->jitter_scale_3C;
            work->control_second_BC.x += jitter;
            work->control_second_BC.y += jitter;
            work->control_second_BC.z += jitter;
            work->control_first_B0.x += jitter;
            work->control_first_B0.y += jitter;
            work->control_first_B0.z += jitter;
        }
        battle_effect_channels_apply(&work->control_80);
        work->jitter_frame_02++;
        break;

    case 4:
    case 249:
    case 250:
        battle_mld_file_id_release(1);
        if (index == 0) battle_stage_state.flags_08 &= ~0x02000000U;
        if (work->owns_resource_E4 != 0) {
            battle_light_registry_set_value(index, work->resource_state_E8);
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    battle_command_task_abort_check(work->config_EC, &task->state_19);
    work->frame_00++;
}
