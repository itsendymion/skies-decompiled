typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSmokeDrawParticleVec {
    f32 x;
    f32 y;
    f32 z;
} ShipSmokeDrawParticleVec;

typedef struct ShipSmokeDrawParticleWords {
    u32 x;
    u32 y;
    u32 z;
} ShipSmokeDrawParticleWords;

typedef struct ShipSmokeDrawParticleConfig {
    u8 pad_00[0x10];
    u32 word_10;
    u8 pad_14[4];
    ShipSmokeDrawParticleVec vector_18;
    u8 pad_24[0x0C];
    s16 half_30;
    u8 pad_32[2];
    void *table_34;
} ShipSmokeDrawParticleConfig;

typedef struct ShipSmokeDrawParticleInput {
    f32 x_00;
    f32 y_04;
    u16 index_08;
    u8 pad_0A[0x0A];
    u8 alpha_14;
} ShipSmokeDrawParticleInput;

typedef struct ShipSmokeDrawParticleState {
    u32 flags_00;
    u8 pad_04[0x0C];
    u32 word_10;
    u8 pad_14[6];
    s16 mode_1A;
    u8 pad_1C[0x0C];
    s32 count_28;
    void *table_2C;
    u8 pad_30[8];
    s32 scale_38;
    f32 fade_3C;
    ShipSmokeDrawParticleInput input_40;
} ShipSmokeDrawParticleState;

typedef struct ShipSmokeDrawParticleResource {
    u8 pad_00[4];
    u32 handle_04;
} ShipSmokeDrawParticleResource;

typedef struct ShipSmokeDrawParticleObject {
    u8 pad_000[0x1C];
    f32 level_1C;
    u8 pad_020[0x18];
    ShipSmokeDrawParticleVec origin_38;
    ShipSmokeDrawParticleVec position_44;
    f32 f_50;
    f32 f_54;
    u8 pad_058[0xA8];
    ShipSmokeDrawParticleResource *resource_100;
    u8 pad_104[0x108];
    ShipSmokeDrawParticleVec offset_20C;
    u8 pad_218[0x34];
    ShipSmokeDrawParticleVec target_24C;
    u8 pad_258[8];
    ShipSmokeDrawParticleConfig *config_260;
} ShipSmokeDrawParticleObject;

typedef struct ShipSmokeDrawParticleOther {
    u8 pad_000[0x260];
    ShipSmokeDrawParticleState *state_260;
} ShipSmokeDrawParticleOther;

typedef struct ShipSmokeDrawParticleDefaults {
    u8 pad_00[0x1C];
    u32 x_1C;
    u32 y_20;
} ShipSmokeDrawParticleDefaults;

extern ShipSmokeDrawParticleDefaults live_camera;
extern const f32 lbl_8034A6EC;
extern const f32 lbl_8034A738;

extern u32 pair_table_first_word(void *table, void *index, s32 count);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *arg0);
extern void render_matrix_current_rotate_euler(void *vector, s32 mode);
extern void matrix_rotation_angles_yxz(s32 mode, void *vector);
extern void render_matrix_pop(void);
extern void render_matrix_current_translate(void *vector);
extern void effect_rotation_from_points(ShipSmokeDrawParticleVec *from, ShipSmokeDrawParticleVec *to, void *out, s8 mode, u32 mask);
extern void ship_smoke_billboard(void *input);
extern void effect_object_draw_offset(ShipSmokeDrawParticleObject *object, u32 index, u32 resource);

void ship_smoke_draw_particle(ShipSmokeDrawParticleObject *self, ShipSmokeDrawParticleOther *other)
{
    s32 origin;
    ShipSmokeDrawParticleState *state;
    ShipSmokeDrawParticleConfig *config;
    s32 offset;
    ShipSmokeDrawParticleWords vector;
    ShipSmokeDrawParticleWords second;
    ShipSmokeDrawParticleWords third;
    ShipSmokeDrawParticleWords fourth;
    u32 resource;
    ShipSmokeDrawParticleInput *input;

    state = other->state_260;
    config = self->config_260;
    origin = *(s32 *)&self->position_44.z;
    offset = origin + state->scale_38 * config->half_30;
    if (state->flags_00 & 2) {
        if (self->resource_100 == 0) {
            goto done;
        }
        input = &state->input_40;
        input->x_00 = self->f_50;
        input->y_04 = self->f_54;
        input->index_08 = pair_table_first_word(state->table_2C, config->table_34, state->count_28);
        input->alpha_14 = (s32)(lbl_8034A738 * (lbl_8034A6EC + self->level_1C));
        input->alpha_14 = (s32)((f32)input->alpha_14 * state->fade_3C);
        switch (state->mode_1A) {
        case 0:
        default:
            *(u32 *)&self->position_44.x = live_camera.x_1C;
            *(u32 *)&self->position_44.y = live_camera.y_20;
            *(s32 *)&self->position_44.z = offset;
            break;
        case 1:
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            vector.z = 0;
            vector.y = config->word_10;
            vector.x = state->word_10;
            render_matrix_set_identity(0);
            render_matrix_current_rotate_euler(&self->offset_20C, 0);
            render_matrix_current_rotate_euler(&vector, 0);
            matrix_rotation_angles_yxz(0, &self->position_44);
            *(s32 *)&self->position_44.z += offset;
            render_matrix_pop();
            break;
        case 2:
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            second.z = 0;
            second.x = 0;
            second.y = config->word_10;
            render_matrix_set_identity(0);
            render_matrix_current_rotate_euler(&self->offset_20C, 0);
            render_matrix_current_rotate_euler(&second, 0);
            matrix_rotation_angles_yxz(0, &self->position_44);
            *(s32 *)&self->position_44.z += offset;
            render_matrix_pop();
            break;
        case 3:
            self->position_44 = config->vector_18;
            *(s32 *)&self->position_44.z += offset;
            break;
        case 4:
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_set_identity(0);
            render_matrix_current_translate(&self->target_24C);
            render_matrix_current_rotate_euler(&self->offset_20C, 0);
            effect_rotation_from_points(&self->origin_38, &self->target_24C, &self->position_44, 0, 2);
            *(u32 *)&self->position_44.x = state->word_10;
            *(s32 *)&self->position_44.z = offset;
            render_matrix_pop();
            break;
        }
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_current_translate(&self->origin_38);
        render_matrix_current_rotate_euler(&self->position_44, 1);
        ship_smoke_billboard(input);
        render_matrix_pop();
        goto done;
    }
    switch (state->mode_1A) {
    case 0:
    default:
        *(u32 *)&self->position_44.x = live_camera.x_1C;
        *(u32 *)&self->position_44.y = live_camera.y_20;
        *(s32 *)&self->position_44.z = offset;
        break;
    case 1:
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        third.z = 0;
        third.y = config->word_10;
        third.x = state->word_10;
        render_matrix_set_identity(0);
        render_matrix_current_rotate_euler(&self->offset_20C, 0);
        render_matrix_current_rotate_euler(&third, 0);
        matrix_rotation_angles_yxz(0, &self->position_44);
        *(s32 *)&self->position_44.z += offset;
        render_matrix_pop();
        break;
    case 2:
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        fourth.z = 0;
        fourth.x = 0;
        fourth.y = config->word_10;
        render_matrix_set_identity(0);
        render_matrix_current_rotate_euler(&self->offset_20C, 0);
        render_matrix_current_rotate_euler(&fourth, 0);
        matrix_rotation_angles_yxz(0, &self->position_44);
        *(s32 *)&self->position_44.z += offset;
        render_matrix_pop();
        break;
    case 3:
        *(u32 *)&self->position_44.x = *(u32 *)&config->vector_18.x;
        *(u32 *)&self->position_44.y = *(u32 *)&config->vector_18.y;
        *(s32 *)&self->position_44.z = *(s32 *)&config->vector_18.z + offset;
        break;
    case 4:
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        render_matrix_current_translate(&self->target_24C);
        render_matrix_current_rotate_euler(&self->offset_20C, 0);
        effect_rotation_from_points(&self->origin_38, &self->target_24C, &self->position_44, 0, 2);
        *(u32 *)&self->position_44.x = state->word_10;
        *(s32 *)&self->position_44.z = offset;
        render_matrix_pop();
        break;
    }
    if (self->resource_100 != 0) {
        resource = self->resource_100->handle_04;
    } else {
        resource = 0;
    }
    if (state->table_2C != 0) {
        effect_object_draw_offset(self, pair_table_first_word(state->table_2C, config->table_34, state->count_28), resource);
    } else {
        effect_object_draw_offset(self, 0, resource);
    }
done:
    *(s32 *)&self->position_44.z = origin;
}
