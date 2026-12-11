typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCharacterDrawAndAdvanceRecord {
    u8 pad_00[0x8];
    u32 flags_08;
    u8 pad_0C[0x8];
    f32 step_14;
} BattleCharacterDrawAndAdvanceRecord;

typedef struct BattleCharacterDrawAndAdvanceClip {
    u8 pad_00[0x4];
    u32 count_04;
} BattleCharacterDrawAndAdvanceClip;

typedef struct BattleCharacterDrawAndAdvanceState {
    u8 pad_00[0x50];
    u32 flags_50;
    u8 pad_54[0x8];
    BattleCharacterDrawAndAdvanceClip *clip_5C;
    void *blend_60;
    u8 pad_64[0x4];
    f32 frame_68;
    f32 rate_6C;
    s32 done_70;
    u8 pose_74[0x10];
    u8 pose_84[0x58];
    BattleCharacterDrawAndAdvanceRecord *records_DC;
    u8 pad_E0[0x8];
    s16 next_E8;
    s16 current_EA;
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x48];
    f32 position_13C[3];
    u32 rotation_148[3];
    void *model_154;
    u8 pad_158[0x8];
    f32 alpha_160;
    f32 value_164;
    u8 pad_168[0x8C];
    void *resource_1F4;
    u8 pad_1F8[0x4];
    void *matrix_1FC;
    u8 pad_200[0x96];
    s8 result_296;
} BattleCharacterDrawAndAdvanceState;

typedef struct BattleCharacterDrawAndAdvanceInner {
    u8 pad_00[0x8];
    void *resource_08;
    u8 pad_0C[0x10];
    f32 position_1C[3];
    s32 rotation_28[3];
    f32 scale_34[3];
    u8 pad_40[0x4];
    u8 id_44;
    u8 pad_45[0x7];
    BattleCharacterDrawAndAdvanceState *state_4C;
} BattleCharacterDrawAndAdvanceInner;

typedef struct BattleCharacterDrawAndAdvanceObject {
    u8 pad_00[0x24];
    BattleCharacterDrawAndAdvanceInner *inner_24;
} BattleCharacterDrawAndAdvanceObject;

typedef struct BattleCharacterDrawAndAdvanceAux {
    void *model_00;
    u8 pad_04[0x4];
    void *resource_08;
    u8 pad_0C[0x38];
    u8 id_44;
} BattleCharacterDrawAndAdvanceAux;

typedef struct BattleCharacterDrawAndAdvanceDraw {
    u32 words_00[3];
    f32 value_0C;
    u32 words_10[6];
} BattleCharacterDrawAndAdvanceDraw;

extern s32 current_battle_phase;
extern const f32 lbl_80348288;
extern const f32 lbl_8034828C;
extern const f32 lbl_80348290;
extern const f32 lbl_80348294;
extern const f32 lbl_803482BC;

extern s32 battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(s32 flags);
extern void deferred_set_alpha_threshold(u8 value);
extern s32 render_texture_select_list(void *resource);
extern s32 render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern s32 render_matrix_pop(void);
extern s32 battle_character_push_draw_context(void *arg);
extern void render_matrix_multiply(void *destination, void *source);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void battle_model_dispatch_op3_scalar_alt(void *model, void *a, void *b, f32 frame, s32 id);
extern void battle_model_dispatch_op2_scalar(void *model, void *a, f32 frame, s32 id);
extern void battle_model_dispatch_op3_scalar(void *model, void *clip, void *blend, f32 frame, s32 id);
extern void battle_model_dispatch_animation(void *model, void *clip, f32 frame, s32 id);
extern void battle_model_dispatch_op2_scalar_alt(void *model, void *clip, f32 frame, s32 id);
extern void battle_model_dispatch_op1(void *model, s32 id);
extern void battle_actor_mirror_zero_value_flag(BattleCharacterDrawAndAdvanceObject *object);
extern s32 battle_character_restart_looping_motion(BattleCharacterDrawAndAdvanceObject *object);
extern void battle_actor_apply_record_selection(BattleCharacterDrawAndAdvanceObject *object, s32 value);
extern void draw_context_init_default(void *record);
extern s32 draw_context_push(const void *record);
extern s32 draw_context_pop(void *record);
extern void battle_state_set_bit_800(void *model, void *record);
extern void battle_character_draw_second_pass(BattleCharacterDrawAndAdvanceObject *object, f32 frame, s8 result);
extern s32 float_store_zero_return_one(f32 *out, f32 x, f32 z);
extern void fog_turn_off(void);
extern void battle_character_mark_grid_cells(BattleCharacterDrawAndAdvanceObject *object);
extern void battle_vector_copy(f32 *source, f32 *destination);
extern void battle_vector_copy_words(u32 *source, u32 *destination);
extern void deferred_reset_alpha_threshold(void);

void battle_character_draw_and_advance(BattleCharacterDrawAndAdvanceObject *object, s16 index, s16 mode, BattleCharacterDrawAndAdvanceAux *aux, s16 kind)
{
    s32 k;
    BattleCharacterDrawAndAdvanceInner *inner;
    BattleCharacterDrawAndAdvanceState *state;
    void *model;
    s32 id;
    s8 result = -1;
    s32 saved;
    s32 selected;
    s32 flag;
    s32 matched;
    u32 *flags;
    BattleCharacterDrawAndAdvanceDraw shadow;
    BattleCharacterDrawAndAdvanceDraw overlay;
    f32 height;
    f32 value;

    saved = battle_render_get_secondary_mode();
    battle_render_set_secondary_mode(saved & ~0x4000);

    k = kind;
    flag = 0;
    switch (k) {
    case 0x23:
    case 0x26:
    case 0x51:
    case 0x89:
    case 0x8A:
    case 0x8B:
        flag = 1;
        deferred_set_alpha_threshold(0xD0);
        break;
    }
    if (flag) {
        battle_render_set_secondary_mode(0x10008000);
    }
    switch (k) {
    case 0x9D:
        battle_render_set_secondary_mode(0);
        break;
    case 0xA2:
    case 0xA7:
    case 0xAC:
    case 0xB1:
        battle_render_set_secondary_mode(0x8000);
        break;
    }

    inner = object->inner_24;
    state = inner->state_4C;
    switch (mode) {
    case 0:
        if (state->resource_1F4 != 0 && (state->flags_EC & 0x400)) {
            render_texture_select_list(state->resource_1F4);
        } else {
            render_texture_select_list(inner->resource_08);
        }
        model = state->model_154;
        id = inner->id_44;
        break;
    case 1:
        render_texture_select_list(aux->resource_08);
        model = aux->model_00;
        id = aux->id_44;
        break;
    }

    state->current_EA = index;
    value = state->value_164;
    if (current_battle_phase != 0 && value < lbl_803482BC) {
        id = 4;
    }

    selected = 0;
    matched = 0;
    switch (k) {
    case 0x1D:
    case 0x1E:
    case 0x29:
    case 0x3A:
    case 0x59:
    case 0x6D:
    case 0x79:
    case 0xFF:
        matched = 1;
        break;
    }
    if (matched) {
        selected = 1;
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (battle_character_push_draw_context(&state->value_164) != 0) {
        if (state->matrix_1FC != 0) {
            render_matrix_multiply(0, state->matrix_1FC);
        } else {
            render_matrix_translate(0, inner->position_1C[0], inner->position_1C[1], inner->position_1C[2]);
            render_matrix_rotate_zyx(0, inner->rotation_28[0], inner->rotation_28[1], inner->rotation_28[2]);
        }
        render_matrix_scale(0, inner->scale_34[0], inner->scale_34[1], inner->scale_34[2]);

        if (state->flags_EC & 0x80000000) {
            if (state->blend_60 != 0) {
                if (value > lbl_80348288) {
                    if (!(state->flags_50 & 0x2000000)) {
                        battle_model_dispatch_op3_scalar_alt(model, state->pose_74, state->pose_84, state->frame_68, id);
                    }
                    result = 0;
                }
            } else {
                if (value > lbl_80348288) {
                    if (!(state->flags_50 & 0x2000000)) {
                        battle_model_dispatch_op2_scalar(model, state->pose_74, state->frame_68, id);
                    }
                    result = 1;
                }
            }
            state->frame_68 += state->rate_6C;
            if (state->frame_68 > 1.0f) {
                state->frame_68 = 1.0f;
            }
        } else if (state->clip_5C != 0) {
            battle_actor_mirror_zero_value_flag(object);
            if (state->blend_60 != 0) {
                if (value > lbl_80348288) {
                    if (!(state->flags_50 & 0x2000000)) {
                        battle_model_dispatch_op3_scalar(model, state->clip_5C, state->blend_60, state->frame_68, id);
                    }
                    result = 2;
                }
            } else {
                flags = &state->records_DC->flags_08;
                if (((flags[index * 6] & 0x200000) ||
                     (flags[state->next_E8 * 6] & 0x200000)) && !selected) {
                    if (value > lbl_80348288) {
                        if (!(state->flags_50 & 0x2000000)) {
                            battle_model_dispatch_animation(model, state->clip_5C, state->frame_68, id);
                        }
                        result = 4;
                    }
                } else {
                    if (value > lbl_80348288) {
                        if (!(state->flags_50 & 0x2000000)) {
                            battle_model_dispatch_op2_scalar_alt(model, state->clip_5C, state->frame_68, id);
                        }
                        result = 3;
                    }
                }
                if (state->flags_EC & 0x2000000) {
                    battle_actor_apply_record_selection(object, -1);
                    draw_context_init_default(&shadow);
                    battle_state_set_bit_800(state->model_154, &shadow);
                    shadow.value_0C = lbl_8034828C;
                    if (draw_context_push(&shadow) != 0) {
                        battle_model_dispatch_op2_scalar_alt(state->model_154, state->clip_5C, state->frame_68, inner->id_44);
                        draw_context_pop(&shadow);
                    }
                }
            }
            if (state->flags_F0 & 0x1000) {
                draw_context_init_default(&overlay);
                battle_state_set_bit_800(state->model_154, &overlay);
                overlay.value_0C = state->alpha_160;
                render_texture_select_list(state->resource_1F4);
                if (draw_context_push(&overlay) != 0) {
                    render_matrix_scale(0, lbl_80348290, lbl_80348290, lbl_80348290);
                    if (state->blend_60 != 0) {
                        battle_model_dispatch_op3_scalar(state->model_154, state->clip_5C, state->blend_60, state->frame_68, inner->id_44);
                    } else {
                        battle_model_dispatch_op2_scalar_alt(state->model_154, state->clip_5C, state->frame_68, inner->id_44);
                    }
                    draw_context_pop(&overlay);
                }
            }
            if (((!(state->flags_EC & 0x20000000) && !(state->flags_F0 & 0x800)) ||
                 (state->flags_EC & 0x10000000)) && !(state->flags_F0 & 0x2000)) {
                state->frame_68 += state->records_DC[index].step_14;
            }
            if ((state->flags_EC & 0x20000000) && (state->flags_EC & 0x8000000)) {
                if (state->frame_68 >= state->records_DC[index].step_14) {
                    state->frame_68 -= state->records_DC[index].step_14;
                }
            }
            if (state->frame_68 > (f32)state->clip_5C->count_04 - lbl_80348290) {
                if (state->records_DC[index].flags_08 & 0x8000000) {
                    state->frame_68 = (f32)state->clip_5C->count_04 - lbl_80348290;
                } else {
                    state->frame_68 = lbl_80348294;
                }
                state->done_70 = 1;
            }
            if ((state->records_DC[index].flags_08 & 0x800000) || (state->flags_F0 & 0x800)) {
                state->done_70 = 1;
            }
        } else {
            battle_model_dispatch_op1(model, id);
            state->done_70 = 1;
        }

        if (state->flags_50 & 0x4000000) {
            battle_character_draw_second_pass(object, state->frame_68, result);
        }
        state->result_296 = result;
        float_store_zero_return_one(&height, inner->position_1C[0], inner->position_1C[2]);
        if (state->flags_EC & 0x200) {
            if (height > inner->position_1C[1]) {
                inner->position_1C[1] = height;
            }
        } else {
            inner->position_1C[1] = height;
        }
        draw_context_pop(0);
        fog_turn_off();
    }
    render_matrix_pop();

    if (state->done_70 != 0 && (state->flags_EC & 1)) {
        state->flags_EC &= 0xFFFFFFFE;
        battle_character_restart_looping_motion(object);
    }
    if (!(state->flags_F0 & 0x40000000)) {
        battle_character_mark_grid_cells(object);
        battle_vector_copy(inner->position_1C, state->position_13C);
        battle_vector_copy_words((u32 *)inner->rotation_28, state->rotation_148);
    }
    battle_render_set_secondary_mode(saved);
    deferred_reset_alpha_threshold();
}
