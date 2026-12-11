typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 flags_00;
    char pad04[8];
    f32 field_0c;
    char pad10[0x18];
} BattleCharacterDrawForRecordContext;

typedef struct {
    char pad0[0x8];
    u32 flags_08;
    char pad0c[8];
    f32 field_14;
} BattleCharacterDrawForRecordEntry;

typedef struct {
    char pad0[0x5c];
    void *field_5c;
    void *field_60;
    char pad64[4];
    f32 field_68;
    char pad6c[4];
    int flag_70;
    char pad74[0x68];
    BattleCharacterDrawForRecordEntry *entries_dc;
    char pade0[8];
    s16 previous_e8;
    s16 current_ea;
    u32 flags_ec;
    char padf0[0x64];
    void *field_154;
    char pad158[0xc];
    f32 field_164;
} BattleCharacterDrawForRecordState;

typedef struct {
    char pad0[8];
    void *field_08;
    char pad0c[8];
    s16 type_14;
    char pad16[6];
    f32 vec_1c[3];
    void *field_28;
    void *field_2c;
    void *field_30;
    f32 vec_34[3];
    char pad40[4];
    u8 field_44;
    char pad45[7];
    BattleCharacterDrawForRecordState *state;
} BattleCharacterDrawForRecordInner;

typedef struct {
    char pad0[0x24];
    BattleCharacterDrawForRecordInner *inner;
} BattleCharacterDrawForRecordObj;

extern f32 lbl_80348288;
extern f32 lbl_8034828C;
extern f32 lbl_80348290;
extern f32 lbl_80348294;
extern double lbl_80348298;
extern int battle_character_saved_mode;

extern void render_texture_select_list(void *arg0);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern int battle_character_push_draw_context(f32 *arg0);
extern void render_matrix_translate(int arg0, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(int arg0, void *arg1, void *arg2, void *arg3);
extern void render_matrix_scale(int arg0, f32 x, f32 y, f32 z);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int arg0);
extern void battle_model_dispatch_op3_scalar(void *arg0, void *arg1, void *arg2, f32 arg3, int arg4);
extern void battle_model_dispatch_animation(void *arg0, void *arg1, f32 arg2, int arg3);
extern void battle_model_dispatch_op2_scalar_alt(void *arg0, void *arg1, f32 arg2, int arg3);
extern void battle_model_dispatch_op1(void *arg0, int arg1);
extern void battle_actor_apply_record_selection(void *arg0, int arg1);
extern void draw_context_init_default(BattleCharacterDrawForRecordContext *context);
extern void battle_state_set_bit_800(void *arg0, u32 *arg1);
extern int draw_context_push(BattleCharacterDrawForRecordContext *context);
extern void draw_context_pop(BattleCharacterDrawForRecordContext *context);
extern int float_store_zero_return_one(f32 *arg0, f32 arg1, f32 arg2);
extern void fog_turn_off(void);
extern void render_matrix_pop(void);
extern void battle_character_restart_looping_motion(BattleCharacterDrawForRecordObj *obj);

/* Draws an actor for action record `index` and advances its animation
   frame (a reduced form of battle_character_draw_and_advance): pushes the draw context, applies
   translate/rotate/scale, draws through the clip/blend helpers plus an
   optional shadow pass, snaps the height and sets flag_70 when done. */
void battle_character_draw_for_record(BattleCharacterDrawForRecordObj *obj, s16 index) {
    BattleCharacterDrawForRecordContext context;
    BattleCharacterDrawForRecordInner *inner = obj->inner;
    BattleCharacterDrawForRecordState *state = inner->state;
    f32 saved;
    u32 flags;

    render_texture_select_list(inner->field_08);
    state->current_ea = index;
    /* +0x164: display scalar; at or below -1.0f suppresses the clip draws */
    saved = state->field_164;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();

    /* pushes the draw context; popped by draw_context_pop(0) below */
    if (battle_character_push_draw_context(&state->field_164) != 0) {
        render_matrix_translate(0, inner->vec_1c[0], inner->vec_1c[1], inner->vec_1c[2]);
        render_matrix_rotate_zyx(0, inner->field_28, inner->field_2c, inner->field_30);
        render_matrix_scale(0, inner->vec_34[0], inner->vec_34[1], inner->vec_34[2]);
        /* save the render flags; restored for the same types below */
        battle_character_saved_mode = battle_render_get_secondary_mode();

        switch (inner->type_14) {
        case 0x4D:
            battle_render_set_secondary_mode(0x8000);
            break;
        case 0x2F:
        case 0x76:
            battle_render_set_secondary_mode(0x20000000);
            break;
        }

        /* +0x5C: animation clip (count at +4), +0x60: blend clip */
        if (state->field_5c != 0) {
            if (state->field_60 != 0) {
                if (saved > lbl_80348288) {
                    battle_model_dispatch_op3_scalar(state->field_154, state->field_5c, state->field_60, state->field_68, inner->field_44);
                }
            } else {
                if ((state->entries_dc[index].flags_08 & 0x200000) ||
                    (state->entries_dc[state->previous_e8].flags_08 & 0x200000)) {
                    if (saved > lbl_80348288) {
                        battle_model_dispatch_animation(state->field_154, state->field_5c, state->field_68, inner->field_44);
                    }
                } else if (saved > lbl_80348288) {
                    battle_model_dispatch_op2_scalar_alt(state->field_154, state->field_5c, state->field_68, inner->field_44);
                }

                /* shadow pass: battle_actor_apply_record_selection(obj, -1) also clears this flag */
                if (state->flags_ec & 0x02000000) {
                    battle_actor_apply_record_selection(obj, -1);
                    draw_context_init_default(&context);
                    battle_state_set_bit_800(state->field_154, (u32 *)&context);
                    context.field_0c = lbl_8034828C;
                    if (draw_context_push(&context) != 0) {
                        battle_model_dispatch_op2_scalar_alt(state->field_154, state->field_5c, state->field_68, inner->field_44);
                        draw_context_pop(&context);
                    }
                }
            }

            flags = state->flags_ec;
            /* advance frame +0x68 by the record step +0x14 */
            if (!(flags & 0x20000000) || (flags & 0x10000000)) {
                state->field_68 += state->entries_dc[index].field_14;
            }
            if ((state->flags_ec & 0x20000000) && (state->flags_ec & 0x8000000) &&
                state->field_68 >= state->entries_dc[index].field_14) {
                state->field_68 -= state->entries_dc[index].field_14;
            }

            /* past the last frame: clamp (record flag 0x8000000) or restart */
            if (state->field_68 > (f32)*(u32 *)((char *)state->field_5c + 4) - lbl_80348290) {
                if (state->entries_dc[index].flags_08 & 0x8000000) {
                    state->field_68 = (f32)*(u32 *)((char *)state->field_5c + 4) - lbl_80348290;
                } else {
                    state->field_68 = lbl_80348294;
                }
                state->flag_70 = 1;
            }
            if (state->entries_dc[index].flags_08 & 0x800000) {
                state->flag_70 = 1;
            }
        } else {
            battle_model_dispatch_op1(state->field_154, inner->field_44);
            state->flag_70 = 1;
        }

        {
        f32 value;

        /* retail float_store_zero_return_one takes one argument and always yields 0.0f */
        float_store_zero_return_one(&value, inner->vec_1c[0], inner->vec_1c[2]);
        if (state->flags_ec & 0x200) {
            if (value > inner->vec_1c[1]) {
                inner->vec_1c[1] = value;
            }
        } else {
            inner->vec_1c[1] = value;
        }

        switch (inner->type_14) {
        case 0x2F:
        case 0x4D:
        case 0x76:
            battle_render_set_secondary_mode(battle_character_saved_mode);
            break;
        }
        draw_context_pop(0);
        fog_turn_off();
        }
    }

    render_matrix_pop();
    if (state->flag_70 != 0 && (state->flags_ec & 1)) {
        state->flags_ec &= 0xFFFFFFFE;
        battle_character_restart_looping_motion(obj);
    }
}
