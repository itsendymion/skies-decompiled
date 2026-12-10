typedef unsigned short u16;
typedef signed int s32;

typedef struct RuntimeModeState {
    unsigned char reserved_00[0x1E];
    u16 mode_1E;
    u16 mode_20;
    unsigned char reserved_22[0x26];
    s32 selection_48;
} RuntimeModeState;

extern RuntimeModeState render_state_current;

typedef enum TextureClampMode {
    ClampNeither = 0,
    ClampV = 0x8000,
    ClampU = 0x10000,
    ClampBoth = ClampU | ClampV
} TextureClampMode;

static inline void apply_texture_clamp(TextureClampMode mask)
{
    switch (mask) {
    case ClampNeither:
        render_state_current.mode_1E = 1;
        render_state_current.mode_20 = 1;
        break;
    case ClampV:
        render_state_current.mode_20 = 0;
        break;
    case ClampU:
        render_state_current.mode_1E = 0;
        break;
    case ClampBoth:
        render_state_current.mode_1E = 0;
        render_state_current.mode_20 = 0;
        break;
    }
}

void render_set_clamped_wrap(s32 mode)
{
    const TextureClampMode mask = (TextureClampMode)mode;

    render_state_current.selection_48 = -1;
    apply_texture_clamp(mask);
}
