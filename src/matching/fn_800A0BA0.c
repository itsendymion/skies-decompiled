typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EffectEmitterPoseResolveRecord EffectEmitterPoseResolveRecord;
typedef struct EffectEmitterPoseResolveDescriptor EffectEmitterPoseResolveDescriptor;
typedef struct EffectEmitterPoseResolveTriple EffectEmitterPoseResolveTriple;

struct EffectEmitterPoseResolveTriple {
    s32 value[3];
};

struct EffectEmitterPoseResolveRecord {
    u8 pad_00[0x38];
    EffectEmitterPoseResolveTriple position;
    EffectEmitterPoseResolveTriple rotation;
    EffectEmitterPoseResolveTriple output;
    u8 pad_5C[0x58];
    EffectEmitterPoseResolveTriple position_2;
    EffectEmitterPoseResolveTriple rotation_2;
    u8 pad_CC[0xA0];
    s16 enabled;
    u8 pad_16E[0x6A];
    EffectEmitterPoseResolveDescriptor *descriptor;
    u8 pad_1DC[0x30];
    EffectEmitterPoseResolveTriple transformed;
    u8 pad_218[0x34];
    EffectEmitterPoseResolveTriple source;
};

struct EffectEmitterPoseResolveDescriptor {
    u32 field_00;
    EffectEmitterPoseResolveRecord *field_04;
    EffectEmitterPoseResolveRecord *field_08;
};

struct Fn8015F1F0Root;
extern u32 actor_has_script_target(struct Fn8015F1F0Root *root);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_current_translate(void *value);
extern void render_matrix_current_rotate_euler(void *value, s32 repeat_z);
extern void render_matrix_transform_point(s32 matrix, const void *input, void *output);
extern void render_matrix_copy_current_out(void *matrix);
extern void render_matrix_clear_translation(void *matrix);
extern void render_matrix_pop(void);
extern void matrix_rotation_angles_zyx(s32 matrix, void *output);
extern const u32 effect_emitter_pose_origin[];

void effect_emitter_pose_resolve(EffectEmitterPoseResolveRecord *state, void *matrix) {
    EffectEmitterPoseResolveDescriptor *descriptor;
    EffectEmitterPoseResolveRecord *record;
    s32 *source;
    s32 *transformed;
    s16 enabled;

    descriptor = state->descriptor;
    if (descriptor != 0 && descriptor->field_04 != 0) {
        if ((s32)actor_has_script_target((struct Fn8015F1F0Root *)state) != 0) {
            record = descriptor->field_08;
        } else {
            record = (EffectEmitterPoseResolveRecord *)state;
        }

        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        enabled = record->enabled;
        source = state->source.value;
        transformed = state->transformed.value;

        if (enabled != 0) {
            render_matrix_current_translate(&record->position);
            render_matrix_current_rotate_euler(&record->rotation, 1);
            render_matrix_current_translate(&record->position_2);
            render_matrix_current_rotate_euler(&record->rotation_2, 0);
            render_matrix_transform_point(0, effect_emitter_pose_origin, source);
            matrix_rotation_angles_zyx(0, transformed);
        } else {
            render_matrix_current_translate(&record->position);
            render_matrix_current_rotate_euler(&record->rotation, 1);
            if (record->rotation.value[2] == 0 ||
                (record->rotation.value[0] == 0 && record->rotation.value[1] == 0)) {
                *(EffectEmitterPoseResolveTriple *)source = record->position;
                *(EffectEmitterPoseResolveTriple *)transformed = record->rotation;
                if (transformed[0] >= 0x8000) {
                    do {
                        transformed[0] -= 0x10000;
                    } while (transformed[0] >= 0x8000);
                } else if (transformed[0] < -0x8000) {
                    do {
                        transformed[0] += 0x10000;
                    } while (transformed[0] < -0x8000);
                }
                if (transformed[1] >= 0x8000) {
                    do {
                        transformed[1] -= 0x10000;
                    } while (transformed[1] >= 0x8000);
                } else if (transformed[1] < -0x8000) {
                    do {
                        transformed[1] += 0x10000;
                    } while (transformed[1] < -0x8000);
                }
                if (transformed[2] >= 0x8000) {
                    do {
                        transformed[2] -= 0x10000;
                    } while (transformed[2] >= 0x8000);
                } else if (transformed[2] < -0x8000) {
                    do {
                        transformed[2] += 0x10000;
                    } while (transformed[2] < -0x8000);
                }
            } else {
                *(EffectEmitterPoseResolveTriple *)source = record->position;
                matrix_rotation_angles_zyx(0, transformed);
            }
        }

        render_matrix_copy_current_out(matrix);
        render_matrix_clear_translation(matrix);
        render_matrix_pop();
        state->output = record->output;
    }
}
