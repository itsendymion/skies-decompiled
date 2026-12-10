typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef struct {
    float x[3];
} Vec3;
typedef struct {
    u8 pad_00[0x14];
    s16 start_14, ends_16[3], first_duration_1C, durations_1E[3], resource_24;
    u8 pad_26[2];
    Vec3 first_28[3], second_4C[3];
    s16 jitter_start_70[3], jitter_end_76[3];
    float jitter_scale_7C[3];
    s16 jitter_step_88[3], jitter_base_8E[3], period_94[3], count_9A;
} Config;
typedef struct {
    s16 frame, tick;
    u8 pad04[4];
    Vec3 first_step, second_step, third_step, first_value, second_value, third_value;
    Vec3 first_target, second_target, third_target, third_default;
    u8 control;
    u8 pad81[3];
    u32 control_flags;
    s16 resource;
    u8 pad8A[2];
    Vec3 control_third;
    u8 pad98[0x18];
    Vec3 control_first, control_second;
    u8 padC8[0x1C];
    s16 segment;
    u8 padE6[2];
    int owns_resource, saved_resource;
    Config *config;
} Work;
typedef struct {
    u8 pad[0x18];
    u8 flags, state;
    u8 pad1A[0xA];
    Work *work;
} Task;
typedef struct {
    u8 pad[0xC];
    Vec3 third;
    u8 pad18[0x18];
    Vec3 second, first;
} Object;
extern struct {
    u8 pad[8];
    u32 flags;
} battle_stage_state;
extern struct {
    u8 pad[0x1C4];
    int pending;
} battle_state;
extern float lbl_8034886C, lbl_80348888;
extern int battle_light_registry_slot_is_free(s16);
extern int battle_light_registry_get_value(s16);
extern void battle_light_registry_set_value(s16, int);
extern Object *battle_descriptor_registry_entry(s16);
extern void battle_command_light_default_vector(Vec3 *);
extern void battle_vector_copy(const void *, void *);
extern void vec3_interpolation_deltas(Object *, Vec3 *, Vec3 *, const Vec3 *, s16, signed char);
extern float angle_sine_16bit(int);
extern void battle_effect_channels_apply(void *);
extern void battle_command_task_abort_check(Config *, u8 *);
void battle_command_stage_light2_task(Task *task) {
    Work *w = task->work;
    s16 index = w->config->resource_24;
    Object *object;
    s16 i;
    switch (task->state) {
    case 0:
        if (w->frame < w->config->start_14)
            break;
        if (battle_light_registry_slot_is_free(index) == 0) {
            battle_stage_state.flags |= 0x02000000U;
            if (index == 0) {
                if (w->segment == 0) {
                    w->saved_resource = battle_light_registry_get_value(index);
                    w->owns_resource = 1;
                    battle_light_registry_set_value(index, 1);
                }
                battle_command_light_default_vector(&w->third_default);
                object = battle_descriptor_registry_entry(index);
                if (w->segment == 0) {
                    battle_vector_copy(&object->first, &w->second_target);
                    battle_vector_copy(&object->second, &w->first_target);
                    battle_vector_copy(&object->third, &w->third_target);
                }
                if (w->config->first_duration_1C != 0 && w->segment == 0) {
                    vec3_interpolation_deltas(object, &w->second_step, &w->second_value,
                                &w->config->second_4C[w->segment], w->config->first_duration_1C,
                                0);
                    vec3_interpolation_deltas(object, &w->first_step, &w->first_value,
                                &w->config->first_28[w->segment], w->config->first_duration_1C,
                                1);
                    vec3_interpolation_deltas(object, &w->third_step, &w->third_value, &w->third_default,
                                w->config->first_duration_1C, 2);
                } else {
                    w->first_value.x[0] = w->config->first_28[w->segment].x[0];
                    w->second_value.x[0] = w->config->second_4C[w->segment].x[0];
                    w->third_value.x[0] = w->third_default.x[0];
                    w->first_value.x[1] = w->config->first_28[w->segment].x[1];
                    w->second_value.x[1] = w->config->second_4C[w->segment].x[1];
                    w->third_value.x[1] = w->third_default.x[1];
                    w->first_value.x[2] = w->config->first_28[w->segment].x[2];
                    w->second_value.x[2] = w->config->second_4C[w->segment].x[2];
                    w->third_value.x[2] = w->third_default.x[2];
                }
            } else {
                task->state = 0xFA;
                return;
            }
        }
        task->state = 2;
        break;
    case 2:
        if (w->segment == 0 && w->frame < w->config->start_14 + w->config->first_duration_1C) {
            w->first_value.x[0] += w->first_step.x[0];
            w->second_value.x[0] += w->second_step.x[0];
            w->third_value.x[0] += w->third_step.x[0];
            w->first_value.x[1] += w->first_step.x[1];
            w->second_value.x[1] += w->second_step.x[1];
            w->third_value.x[1] += w->third_step.x[1];
            w->first_value.x[2] += w->first_step.x[2];
            w->second_value.x[2] += w->second_step.x[2];
            w->third_value.x[2] += w->third_step.x[2];
        }
        if (w->frame >= w->config->ends_16[w->segment] + w->config->durations_1E[w->segment]) {
            w->segment++;
            if (w->segment >= w->config->count_9A) {
                if (w->owns_resource)
                    battle_light_registry_set_value(index, w->saved_resource);
                task->state = 0xFA;
            } else
                task->state = 0;
        } else if (w->frame == w->config->ends_16[w->segment]) {
            object = battle_descriptor_registry_entry(index);
            if (w->config->durations_1E[w->segment] != 0) {
                if (battle_light_registry_slot_is_free(index) == 0) {
                    if (w->config->count_9A != 0) {
                        if (w->config->count_9A - 1 == w->segment) {
                            vec3_interpolation_deltas(object, &w->second_step, &w->second_value,
                                        &w->second_target, w->config->durations_1E[w->segment],
                                        4);
                            vec3_interpolation_deltas(object, &w->first_step, &w->first_value,
                                        &w->first_target, w->config->durations_1E[w->segment],
                                        4);
                            vec3_interpolation_deltas(object, &w->third_step, &w->third_value,
                                        &w->third_target, w->config->durations_1E[w->segment],
                                        4);
                        } else {
                            vec3_interpolation_deltas(object, &w->second_step, &w->second_value,
                                        &w->config->second_4C[w->segment + 1],
                                        w->config->durations_1E[w->segment], 4);
                            vec3_interpolation_deltas(object, &w->first_step, &w->first_value,
                                        &w->config->first_28[w->segment + 1],
                                        w->config->durations_1E[w->segment], 4);
                            vec3_interpolation_deltas(object, &w->third_step, &w->third_value,
                                        &w->third_value, w->config->durations_1E[w->segment],
                                        4);
                        }
                    } else {
                        vec3_interpolation_deltas(object, &w->second_step, &w->second_value,
                                    &w->second_target, w->config->durations_1E[w->segment], 4);
                        vec3_interpolation_deltas(object, &w->first_step, &w->first_value, &w->first_target,
                                    w->config->durations_1E[w->segment], 4);
                        vec3_interpolation_deltas(object, &w->third_step, &w->third_value, &w->third_target,
                                    w->config->durations_1E[w->segment], 4);
                    }
                }
            } else {
                w->segment++;
                if (w->segment >= w->config->count_9A)
                    task->state = 0xFA;
                else
                    task->state = 0;
            }
        } else if (w->frame > w->config->ends_16[w->segment]) {
            for (i = 0; i < 3; i++) {
                w->first_value.x[i] += w->first_step.x[i];
                w->second_value.x[i] += w->second_step.x[i];
                w->third_value.x[i] += w->third_step.x[i];
                if (w->config->count_9A - 1 == w->segment) {
                    if (w->first_step.x[i] > lbl_8034886C) {
                        if (w->first_value.x[i] > w->first_target.x[i])
                            w->first_value.x[i] = w->first_target.x[i];
                    } else if (w->first_step.x[i] < lbl_8034886C) {
                        if (w->first_value.x[i] < w->first_target.x[i])
                            w->first_value.x[i] = w->first_target.x[i];
                    }
                    if (w->second_step.x[i] > lbl_8034886C) {
                        if (w->second_value.x[i] > w->second_target.x[i])
                            w->second_value.x[i] = w->second_target.x[i];
                    } else if (w->second_step.x[i] < lbl_8034886C) {
                        if (w->second_value.x[i] < w->second_target.x[i])
                            w->second_value.x[i] = w->second_target.x[i];
                    }
                    if (w->third_step.x[i] > lbl_8034886C) {
                        if (w->third_value.x[i] > w->third_target.x[i])
                            w->third_value.x[i] = w->third_target.x[i];
                    } else if (w->third_step.x[i] < lbl_8034886C) {
                        if (w->third_value.x[i] < w->third_target.x[i])
                            w->third_value.x[i] = w->third_target.x[i];
                    }
                }
            }
        }
        w->control_flags = 0;
        w->control = 4;
        w->resource = w->config->resource_24;
        battle_vector_copy(&w->second_value, &w->control_second);
        battle_vector_copy(&w->first_value, &w->control_first);
        battle_vector_copy(&w->third_value, &w->control_third);
        if (w->config->period_94[w->segment] != 0) {
            if (w->tick % w->config->period_94[w->segment] == 0)
                w->control_flags |= 0x40000000U;
        } else
            w->control_flags |= 0x40000000U;
        if (w->frame >= w->config->jitter_start_70[w->segment] &&
            w->frame < w->config->jitter_end_76[w->segment]) {
            float jitter =
                w->config->jitter_scale_7C[w->segment] *
                angle_sine_16bit(
                    (int)(lbl_80348888 * (w->config->jitter_base_8E[w->segment] +
                                          w->tick * w->config->jitter_step_88[w->segment])));
            w->control_second.x[0] += jitter;
            w->control_second.x[1] += jitter;
            w->control_second.x[2] += jitter;
            w->control_first.x[0] += jitter;
            w->control_first.x[1] += jitter;
            w->control_first.x[2] += jitter;
        }
        battle_effect_channels_apply(&w->control);
        w->tick++;
        break;
    case 0xF9:
        if (w->owns_resource)
            battle_light_registry_set_value(index, w->saved_resource);
    case 3:
    case 0xFA:
        battle_stage_state.flags &= ~0x02000000U;
        task->flags |= 0x40;
        battle_state.pending--;
        return;
    default:
        break;
    }
    w->frame++;
    battle_command_task_abort_check(w->config, &task->state);
}
