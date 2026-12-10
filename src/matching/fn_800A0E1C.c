typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn800A0E1CRecord Fn800A0E1CRecord;
typedef struct Fn800A0E1CDescriptor Fn800A0E1CDescriptor;
typedef struct Fn800A0E1CTriple Fn800A0E1CTriple;

struct Fn800A0E1CTriple {
    s32 value[3];
};

struct Fn800A0E1CRecord {
    u8 pad_00[0x38];
    Fn800A0E1CTriple position;
    Fn800A0E1CTriple rotation;
    Fn800A0E1CTriple output;
    u8 pad_5C[0x58];
    Fn800A0E1CTriple position_2;
    Fn800A0E1CTriple rotation_2;
    u8 pad_CC[0xA0];
    s16 enabled;
    u8 pad_16E[0x6A];
    Fn800A0E1CDescriptor *descriptor;
    u8 pad_1DC[0x30];
    Fn800A0E1CTriple transformed;
    u8 pad_218[0x34];
    Fn800A0E1CTriple source;
};

struct Fn800A0E1CDescriptor {
    u32 field_00;
    Fn800A0E1CRecord *field_04;
    Fn800A0E1CRecord *field_08;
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
extern const u32 lbl_802B0EA0[];

void effect_object_resolve_placement(Fn800A0E1CRecord *state) {
    Fn800A0E1CDescriptor *descriptor;
    Fn800A0E1CRecord *record;
    Fn800A0E1CRecord *node;
    s16 enabled;

    descriptor = state->descriptor;
    if (descriptor != 0 && (node = descriptor->field_04) != 0) {
        if ((s32)actor_has_script_target((struct Fn8015F1F0Root *)state) != 0) {
            record = descriptor->field_08;
        } else {
            record = (Fn800A0E1CRecord *)state;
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
            render_matrix_transform_point(0, lbl_802B0EA0, state->source.value);
            matrix_rotation_angles_zyx(0, state->transformed.value);
            render_matrix_pop();
        } else {
            if (record->rotation.value[2] == 0 ||
                (record->rotation.value[0] == 0 && record->rotation.value[1] == 0)) {
                *(Fn800A0E1CTriple *)state->source.value = record->position;
                *(Fn800A0E1CTriple *)state->transformed.value = record->rotation;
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
                *(Fn800A0E1CTriple *)state->source.value = record->position;
                matrix_rotation_angles_zyx(0, state->transformed.value);
                render_matrix_pop();
            }
        }

        (*(Fn800A0E1CRecord **)((u8 *)node + 0x24))->output = record->output;
    }
}
