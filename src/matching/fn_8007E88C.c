typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCharacterPushDrawContextArg {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    u8 pad_10[8];
    u32 word_18;
    u32 word_1C;
    u8 pad_20[8];
    int flag_28;
    u32 word_2C;
} BattleCharacterPushDrawContextArg;

typedef struct BattleStageBackdropMotionWork {
    u8 pad_00[0x0C];
    f32 field_0C;
    BattleCharacterPushDrawContextArg motion;
    u32 field_40;
    u32 field_44;
    f32 field_48;
} BattleStageBackdropMotionWork;

typedef struct BattleStageBackdropMotionInner {
    void *object;
    u8 pad_04[4];
    void *resource;
    u8 pad_0C[0x40];
    BattleStageBackdropMotionWork *work;
} BattleStageBackdropMotionInner;

typedef struct BattleStageBackdropMotionState {
    u8 pad_00[0x19];
    u8 initialized;
    u8 pad_1A[0xA];
    BattleStageBackdropMotionInner *inner;
} BattleStageBackdropMotionState;

typedef struct BattleStageBackdropMotionGlobal {
    u8 pad_00[8];
    u32 flags;
    u8 pad_0C[4];
    f32 value_10;
    f32 value_14;
    u32 value_18;
    f32 value_1C;
} BattleStageBackdropMotionGlobal;

extern BattleStageBackdropMotionGlobal battle_stage_state;
typedef struct BattleStageForegroundMotionContext {
    u32 flags;
    int identifier;
    u32 value;
    f32 values[4];
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} BattleStageForegroundMotionContext;

extern void draw_context_init_default(BattleStageForegroundMotionContext *context);

extern int battle_character_push_draw_context(BattleCharacterPushDrawContextArg *arg0);
extern void render_texture_select_list(void *resource);
extern void battle_model_reference_draw(BattleStageBackdropMotionInner *inner);
extern void battle_character_pop_draw_context(void);

void battle_stage_foreground_motion(BattleStageBackdropMotionState *state) {
    BattleStageBackdropMotionInner *inner = state->inner;
    BattleStageBackdropMotionWork *work = inner->work;
    BattleStageForegroundMotionContext context;

    switch (state->initialized) {
    case 0:
        state->initialized = 1;
        work->field_0C = 0.0f;
        return;
    default:
        break;
    }

    draw_context_init_default(&context);
    if ((battle_stage_state.flags & 0x20000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_14;
        if (work->motion.field_00 <= -1.0f) {
            work->motion.field_00 = -1.0f;
        }
    } else if ((battle_stage_state.flags & 0x10000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_14;
        if (work->motion.field_00 >= 0.0f) {
            work->motion.field_00 = 0.0f;
            battle_stage_state.flags &= ~0x10000000u;
        }
    } else {
        work->motion.field_00 = 0.0f;
    }

    if ((battle_stage_state.flags & 0x08000000u) != 0) {
        work->field_40 = 1;
        work->field_44 = battle_stage_state.value_18;
        work->field_48 = battle_stage_state.value_1C;
    } else {
        work->field_40 = 0;
    }

    if (battle_character_push_draw_context(&work->motion) != 0) {
        render_texture_select_list(inner->resource);
        if (work->motion.field_00 > -1.0f) {
            battle_model_reference_draw(inner);
        }
        battle_character_pop_draw_context();
    }
}
