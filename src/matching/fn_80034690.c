typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawFullscreenFadeObject {
    u8 pad_00[0x10];
    f32 alpha_10;
    f32 x_14;
    f32 y_18;
    u8 pad_1C[4];
    f32 depth_20;
    s16 mode_24;
    s16 width_26;
    s16 height_28;
} BattleDrawFullscreenFadeObject;

typedef struct BattleDrawFullscreenFadeQuad {
    f32 xy[4][2];
    u8 pad_20[8];
    u8 color[4][4];
    f32 uv[4][2];
} BattleDrawFullscreenFadeQuad;

typedef struct BattleDrawFullscreenFadeContext {
    u32 words[10];
} BattleDrawFullscreenFadeContext;


extern void draw_context_init_default(BattleDrawFullscreenFadeContext *);
extern s32 draw_context_push(BattleDrawFullscreenFadeContext *);
extern void draw_context_pop(s32);
extern s32 battle_two_pass_enabled(void);
extern s32 battle_two_pass_fill_sizes(BattleDrawFullscreenFadeContext *, s32 *);
extern void battle_two_pass_advance_counter(void);
extern void battle_draw_screen_quad_at_depth(BattleDrawFullscreenFadeQuad *, s8, f32);
extern void boot_set_depth_state_and_quad(void);

void battle_draw_fullscreen_fade(BattleDrawFullscreenFadeObject *object)
{
    s32 first;
    BattleDrawFullscreenFadeContext context;
    BattleDrawFullscreenFadeQuad quad;
    s32 handled;
    s16 i;

    draw_context_init_default(&context);
    if (battle_two_pass_enabled() != 0) {
        handled = battle_two_pass_fill_sizes(&context, &first);
    } else {
        context.words[7] = object->width_26;
        context.words[8] = object->height_28;
    }
    if (draw_context_push(&context) == 0) {
        return;
    }
    quad.xy[0][0] = -(object->x_14 - 1.0f);
    quad.xy[0][1] = -(object->y_18 - 1.0f);
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.xy[1][0] = -(object->x_14 - 1.0f);
    quad.xy[1][1] = 480.0f + (object->y_18 - 1.0f);
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 0.9375f;
    quad.xy[2][0] = 640.0f + (object->x_14 - 1.0f);
    quad.xy[2][1] = -(object->y_18 - 1.0f);
    quad.uv[2][0] = 0.625f;
    quad.uv[2][1] = 0.0f;
    quad.xy[3][0] = 640.0f + (object->x_14 - 1.0f);
    quad.xy[3][1] = 480.0f + (object->y_18 - 1.0f);
    quad.uv[3][0] = 0.625f;
    quad.uv[3][1] = 0.9375f;
    for (i = 0; i < 4; i++) {
        quad.color[i][0] = (s32)(255.0f * object->alpha_10) + 0xFF;
        if (object->mode_24 != 2) {
            quad.color[i][1] = 0xFF;
            quad.color[i][2] = 0xFF;
            quad.color[i][3] = 0xFF;
        } else {
            quad.color[i][1] = 0x80;
            quad.color[i][2] = 0x80;
            quad.color[i][3] = 0x80;
        }
    }
    if (battle_two_pass_enabled() != 0) {
        if (handled != 0) {
            battle_draw_screen_quad_at_depth(&quad, (s8)object->mode_24, object->depth_20);
            if (first != 0) {
                boot_set_depth_state_and_quad();
            }
        }
    } else {
        battle_draw_screen_quad_at_depth(&quad, (s8)object->mode_24, object->depth_20);
    }
    draw_context_pop(0);
    battle_two_pass_advance_counter();
}
