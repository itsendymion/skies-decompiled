typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 flags_00;
    char pad04[0x8];
    f32 field_0c;
    char pad10[0x18];
} BattleCharacterDrawShadowPassContext;

typedef struct {
    char pad0[0x5c];
    void *field_5c;
    char pad60[0x8];
    f32 field_68;
    char pad6c[0xe8];
    void *field_154;
} BattleCharacterDrawShadowPassState;

typedef struct {
    char pad0[0x44];
    u8 field_44;
} BattleCharacterDrawShadowPassActor;

extern float lbl_8034828C;

extern void battle_actor_apply_record_selection(void *arg0, int arg1);
extern void draw_context_init_default(BattleCharacterDrawShadowPassContext *context);
extern void battle_state_set_bit_800(void *unused, u32 *state);
extern int draw_context_push(BattleCharacterDrawShadowPassContext *context);
extern void battle_model_dispatch_op2_scalar_alt(void *arg0, void *arg1, f32 arg2, int arg3);
extern void draw_context_pop(BattleCharacterDrawShadowPassContext *context);

/* Shadow pass of battle_character_draw_for_record as a standalone call: clears state flag
   0x02000000 (battle_actor_apply_record_selection) and draws the clip frame with context value -0.8f. */
void battle_character_draw_shadow_pass(void *arg0, BattleCharacterDrawShadowPassState *state, BattleCharacterDrawShadowPassActor *actor) {
    BattleCharacterDrawShadowPassContext context;

    battle_actor_apply_record_selection(arg0, -1);
    draw_context_init_default(&context);
    battle_state_set_bit_800(state->field_154, (u32 *)&context);
    context.field_0c = lbl_8034828C;

    if (draw_context_push(&context) != 0) {
        battle_model_dispatch_op2_scalar_alt(state->field_154, state->field_5c, state->field_68, actor->field_44);
        draw_context_pop(&context);
    }
}
