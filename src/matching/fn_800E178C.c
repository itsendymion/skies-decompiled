typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct Fn800E178CVec {
    f32 x;
    f32 y;
    f32 z;
} Fn800E178CVec;

typedef struct Fn800E178CState {
    char pad_00[0x08];
    s8 direction_08;
    char pad_09[0x03];
    f32 depth_0C;
    f32 fade_10;
} Fn800E178CState;

typedef struct Fn800E178CObject {
    char pad_00[0x38];
    Fn800E178CVec position_38;
    char pad_44[0x214];
    f32 angle_258;
} Fn800E178CObject;

extern const f32 lbl_803496CC;
extern const f32 lbl_803496D4;
extern const f32 lbl_803496E8;
extern const f32 lbl_803496EC;
extern const f32 lbl_803496F0;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_project_to_screen(s32 mode, Fn800E178CVec *in, f32 *out);
extern void render_matrix_pop(void);

void marker_label_place_and_fade(Fn800E178CState *state, Fn800E178CObject *object)
{
    Fn800E178CVec position;
    f32 projected[2];

    position.x = object->position_38.x;
    position.y = object->position_38.y;
    position.z = object->position_38.z;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_project_to_screen(0, &position, projected);
    render_matrix_pop();
    state->depth_0C = projected[0] - 104.0f;
    if (state->depth_0C > 430.0f) {
        state->depth_0C = 430.0f;
    } else if (state->depth_0C < 0.0f) {
        state->depth_0C = 0.0f;
    }
    state->fade_10 = 0.0f;
    object->angle_258 += (f32)state->direction_08 / 15.0f;
    if (object->angle_258 > 1.0f) {
        object->angle_258 = 1.0f;
    } else if (object->angle_258 < 0.0f) {
        object->angle_258 = 0.0f;
    }
}
