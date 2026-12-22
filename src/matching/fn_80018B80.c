typedef unsigned int u32;
typedef float f32;

typedef struct BattleCharacterPushDrawContextContext {
    u32 flags_00;
    u32 mask_04;
    u32 flags_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
} BattleCharacterPushDrawContextContext;

typedef struct BattleCharacterPushDrawContextArg {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    char pad_10[8];
    u32 word_18;
    u32 word_1C;
    char pad_20[8];
    int flag_28;
    u32 word_2C;
    int flag_30;
} BattleCharacterPushDrawContextArg;

extern void *battle_debug_root;
extern f32 lbl_80348294;

extern void draw_context_copy_current(BattleCharacterPushDrawContextContext *context);
extern int draw_context_push(BattleCharacterPushDrawContextContext *context);
extern void battle_object_submit_glow(BattleCharacterPushDrawContextArg *arg0);

/* Pushes the draw context for the display block at arg0 (state + 0x164):
   copies its four floats and words into the current template record and
   applies the colour effect when +0x30 is set. Returns 0 when the stack is
   full; the caller pops with draw_context_pop. */
int battle_character_push_draw_context(BattleCharacterPushDrawContextArg *arg0) {
    BattleCharacterPushDrawContextContext context;

    draw_context_copy_current(&context);
    context.flags_00 |= 0x800;

    context.field_0C = arg0->field_00;
    context.field_10 = arg0->field_04;
    context.field_14 = arg0->field_08;
    context.field_18 = arg0->field_0C;

    /* both branches are identical in retail */
    if (battle_debug_root != 0) {
        context.mask_04 &= ~0x700;
    } else {
        context.mask_04 &= ~0x700;
    }

    if (arg0->field_00 < lbl_80348294) {
        context.flags_08 |= 0x800;
    } else {
        /* already clear after the ~0x700 above */
        context.mask_04 &= ~0x500;
    }

    if (arg0->flag_28 != 1) {
        context.flags_00 &= ~0x40;
    }

    context.word_1C = arg0->word_18;
    context.word_20 = arg0->word_1C;
    context.word_24 = arg0->word_2C;

    if (draw_context_push(&context) == 0) {
        return 0;
    }

    if (arg0->flag_30 != 0) {
        battle_object_submit_glow(arg0);
    }
    return 1;
}
