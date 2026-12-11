typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptFadeOverlayDrawGlobal {
    u8 pad_0000[0xC5C];
    s32 enabled;
    u32 flags;
    float value;
} ScriptFadeOverlayDrawGlobal;

extern ScriptFadeOverlayDrawGlobal field_script_state;
extern const float lbl_8034C2C8;
extern const float lbl_8034C2CC;
extern const float lbl_8034C2D0;
extern void script_fade_quad_draw(u32 *flags, float value, float arg2, float arg3,
                        float arg4, float arg5);

void script_fade_overlay_draw(void)
{
    if (field_script_state.enabled != 0 &&
        (field_script_state.flags & 0xFF000000) != 0) {
        script_fade_quad_draw(&field_script_state.flags, field_script_state.value,
                    lbl_8034C2C8, lbl_8034C2CC, lbl_8034C2C8,
                    lbl_8034C2D0);
    }
}
