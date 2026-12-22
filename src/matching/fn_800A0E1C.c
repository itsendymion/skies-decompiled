typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EffectObjectResolvePlacementRecord EffectObjectResolvePlacementRecord;
typedef struct EffectObjectResolvePlacementDescriptor EffectObjectResolvePlacementDescriptor;
typedef struct EffectObjectResolvePlacementTriple EffectObjectResolvePlacementTriple;

struct EffectObjectResolvePlacementTriple {
    s32 value[3];
};

struct EffectObjectResolvePlacementRecord {
    u8 pad_00[0x38];
    EffectObjectResolvePlacementTriple position;
    EffectObjectResolvePlacementTriple rotation;
    EffectObjectResolvePlacementTriple output;
    u8 pad_5C[0x58];
    EffectObjectResolvePlacementTriple position_2;
    EffectObjectResolvePlacementTriple rotation_2;
    u8 pad_CC[0xA0];
    s16 enabled;
    u8 pad_16E[0x6A];
    EffectObjectResolvePlacementDescriptor *descriptor;
    u8 pad_1DC[0x30];
    EffectObjectResolvePlacementTriple transformed;
    u8 pad_218[0x34];
    EffectObjectResolvePlacementTriple source;
};

struct EffectObjectResolvePlacementDescriptor {
    u32 field_00;
    EffectObjectResolvePlacementRecord *field_04;
    EffectObjectResolvePlacementRecord *field_08;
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
extern const u32 effect_placement_origin[];

void effect_object_resolve_placement(EffectObjectResolvePlacementRecord *state) {
    EffectObjectResolvePlacementDescriptor *descriptor;
    EffectObjectResolvePlacementRecord *record;
    EffectObjectResolvePlacementRecord *node;
    s16 enabled;

    descriptor = state->descriptor;
    if (descriptor != 0 && (node = descriptor->field_04) != 0) {
        if ((s32)actor_has_script_target((struct Fn8015F1F0Root *)state) != 0) {
            record = descriptor->field_08;
        } else {
            record = (EffectObjectResolvePlacementRecord *)state;
        }

        enabled = record->enabled;

        if (enabled != 0) {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);

            render_matrix_current_translate(&record->position);
            render_matrix_current_rotate_euler(&record->rotation, 1);
            render_matrix_current_translate(&record->position_2);
            render_matrix_current_rotate_euler(&record->rotation_2, 0);
            render_matrix_transform_point(0, effect_placement_origin, state->source.value);
            matrix_rotation_angles_zyx(0, state->transformed.value);
            render_matrix_pop();
        } else {
            if (record->rotation.value[2] == 0 ||
                (record->rotation.value[0] == 0 && record->rotation.value[1] == 0)) {
                *(EffectObjectResolvePlacementTriple *)state->source.value = record->position;
                *(EffectObjectResolvePlacementTriple *)state->transformed.value = record->rotation;
                if (state->transformed.value[0] >= 0x8000) {
                    do {
                        state->transformed.value[0] -= 0x10000;
                    } while (state->transformed.value[0] >= 0x8000);
                } else if (state->transformed.value[0] < -0x8000) {
                    do {
                        state->transformed.value[0] += 0x10000;
                    } while (state->transformed.value[0] < -0x8000);
                }
                if (state->transformed.value[1] >= 0x8000) {
                    do {
                        state->transformed.value[1] -= 0x10000;
                    } while (state->transformed.value[1] >= 0x8000);
                } else if (state->transformed.value[1] < -0x8000) {
                    do {
                        state->transformed.value[1] += 0x10000;
                    } while (state->transformed.value[1] < -0x8000);
                }
                if (state->transformed.value[2] >= 0x8000) {
                    do {
                        state->transformed.value[2] -= 0x10000;
                    } while (state->transformed.value[2] >= 0x8000);
                } else if (state->transformed.value[2] < -0x8000) {
                    do {
                        state->transformed.value[2] += 0x10000;
                    } while (state->transformed.value[2] < -0x8000);
                }
            } else {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
                render_matrix_current_translate(&record->position);
                render_matrix_current_rotate_euler(&record->rotation, 1);
                *(EffectObjectResolvePlacementTriple *)state->source.value = record->position;
                matrix_rotation_angles_zyx(0, state->transformed.value);
                render_matrix_pop();
            }
        }

        (*(EffectObjectResolvePlacementRecord **)((u8 *)node + 0x24))->output = record->output;
    }
}
