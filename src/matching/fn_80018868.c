typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 flags_00;
    char pad04[0x8];
    f32 field_0c;
    char pad10[0x18];
} BattleCharacterDrawSecondPassContext;

typedef struct {
    char pad0[0x5c];
    void *field_5c;
    void *field_60;
    char pad64[0x10];
    char field_74[0x10];
    char field_84[0xd0];
    void *field_154;
    char pad158[0x10c];
    f32 field_264;
    f32 field_268;
    f32 field_26c;
    f32 field_270;
    f32 field_274;
    f32 field_278;
    f32 field_27c;
    void *field_280;
    void *field_284;
    void *field_288;
    u8 field_28c;
} BattleCharacterDrawSecondPassState;

typedef struct {
    void *field_00;
    char pad04[0x48];
    BattleCharacterDrawSecondPassState *state;
} BattleCharacterDrawSecondPassInner;

typedef struct {
    char pad0[0x24];
    BattleCharacterDrawSecondPassInner *inner;
} BattleCharacterDrawSecondPassObj;

extern u8 character_pass_blend_low;
extern u8 character_pass_blend_high;

extern void draw_context_init_default(BattleCharacterDrawSecondPassContext *context);
extern void battle_state_set_bit_800(void *unused, u32 *state);
extern void material_set_blend_override(int value);
extern int draw_context_push(BattleCharacterDrawSecondPassContext *context);
extern void render_matrix_translate(int arg0, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_y(int arg0, void *arg1);
extern void render_matrix_rotate_z(int arg0, void *arg1);
extern void render_matrix_rotate_x(int arg0, void *arg1);
extern void render_matrix_scale(int arg0, f32 x, f32 y, f32 z);
extern void battle_model_dispatch_op3_scalar_alt(void *arg0, void *arg1, void *arg2, f32 arg3, int arg4);
extern void battle_model_dispatch_op2_scalar(void *arg0, void *arg1, f32 arg2, int arg3);
extern void battle_model_dispatch_op3_scalar(void *arg0, void *arg1, void *arg2, f32 arg3, int arg4);
extern void battle_model_dispatch_animation(void *arg0, void *arg1, f32 arg2, int arg3);
extern void battle_model_dispatch_op2_scalar_alt(void *arg0, void *arg1, f32 arg2, int arg3);
extern void draw_context_pop(BattleCharacterDrawSecondPassContext *context);

/* Second-pass draw of an actor (from battle_character_draw_and_advance when state flag 0x4000000
   of +0x50 is set) with its own transform at +0x264..+0x28C; `subtype` picks
   the draw helper and a negative value skips the pass. */
void battle_character_draw_second_pass(BattleCharacterDrawSecondPassObj *obj, f32 arg1, s8 subtype) {
    BattleCharacterDrawSecondPassContext context;
    BattleCharacterDrawSecondPassInner *inner;
    BattleCharacterDrawSecondPassState *state;
    void *owner;
    int high;
    int low;
    u32 flags;
    u32 mask;

    if (subtype >= 0) {
        inner = obj->inner;
        state = inner->state;
        owner = inner->field_00;

        draw_context_init_default(&context);
        battle_state_set_bit_800(state->field_154, (u32 *)&context);
        flags = context.flags_00;
        mask = 0x8000;
        flags |= mask;
        context.field_0c = state->field_264;
        context.flags_00 = flags;

        /* packed selector for material_set_blend_override: bits 11..13 and 8..10 */
        switch (character_pass_blend_high) {
        default:
        case 0:
            high = 0;
            break;
        case 1:
            high = 0x800;
            break;
        case 2:
            high = 0x1000;
            break;
        case 3:
            high = 0x1800;
            break;
        case 4:
            high = 0x2000;
            break;
        case 5:
            high = 0x2800;
            break;
        case 6:
            high = 0x3000;
            break;
        case 7:
            high = 0x3800;
            break;
        }

        switch (character_pass_blend_low) {
        default:
        case 0:
            low = 0;
            break;
        case 1:
            low = 0x100;
            break;
        case 2:
            low = 0x200;
            break;
        case 3:
            low = 0x300;
            break;
        case 4:
            low = 0x400;
            break;
        case 5:
            low = 0x500;
            break;
        case 6:
            low = 0x600;
            break;
        case 7:
            low = 0x700;
            break;
        }

        material_set_blend_override((u16)low | (u16)high);

        if (draw_context_push(&context) != 0) {
            render_matrix_translate(0, state->field_274, state->field_278, state->field_27c);

            /* rotation type: 0/1 rotate Y then Z, 3/4 rotate X */
            switch (state->field_28c) {
            case 0:
            case 1:
                render_matrix_rotate_y(0, state->field_284);
                render_matrix_rotate_z(0, state->field_288);
                break;
            case 3:
            case 4:
                render_matrix_rotate_x(0, state->field_280);
                break;
            }

            render_matrix_scale(0, state->field_268, state->field_26c, state->field_270);

            switch (subtype) {
            case 0:
                battle_model_dispatch_op3_scalar_alt(owner, state->field_74, state->field_84, arg1, 1);
                break;
            case 1:
                battle_model_dispatch_op2_scalar(owner, state->field_74, arg1, 1);
                break;
            case 2:
                battle_model_dispatch_op3_scalar(owner, state->field_5c, state->field_60, arg1, 1);
                break;
            case 4:
                battle_model_dispatch_animation(owner, state->field_5c, arg1, 1);
                break;
            case 3:
                battle_model_dispatch_op2_scalar_alt(owner, state->field_5c, arg1, 1);
                break;
            }

            draw_context_pop(&context);
        }
    }
}
