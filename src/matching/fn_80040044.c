typedef float f32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 flags_00;
    u32 flags_04;
    u32 flags_08;
    f32 value_0C;
} BattleEffectRenderContextInitState;

extern f32 lbl_80348638;

/*
 * Initialise an effect render context from the fade value and the
 * effect header flags; *out receives 2 for the 0x00800000 and
 * 0x01000000 header bits.
 */
void battle_effect_render_context_init(BattleEffectRenderContextInitState *state, f32 value, u32 flags, u8 *out) {
    u32 flags_00 = state->flags_00;
    f32 zero = lbl_80348638;

    state->flags_00 = flags_00 | 0x800;
    state->value_0C = value;

    /* Non-zero fade: overwrite flags_08. */
    if (zero != value) {
        state->flags_08 = 0x800;
    }

    state->flags_04 &= ~0x200u;
    state->flags_00 &= ~0x100u;

    if (flags & 0x00800000) {
        *out = 2;
        state->flags_08 |= 0x300;
    }

    if (flags & 0x01000000) {
        state->flags_04 &= ~0x700u;
        state->flags_08 = 0x4000;
        *out = 2;
    }

    if (flags & 0x20000000) {
        state->flags_08 |= 0x800;
    }
}
