typedef unsigned int u32;

extern void render_set_mirrored_wrap(u32 value);
extern void render_set_clamped_wrap(u32 value);

void battle_render_set_blend_from_flags(u32 flags) {
    if ((flags & 0x80000000U) && (flags & 0x40000000U)) {
        render_set_clamped_wrap(0x18000);
    } else {
        if (flags & 0x80000000U) {
            render_set_clamped_wrap(0x10000);
        } else if (flags & 0x40000000U) {
            render_set_clamped_wrap(0x8000);
        } else {
            render_set_clamped_wrap(0);
        }
    }

    if ((flags & 0x20000000U) && (flags & 0x10000000U)) {
        render_set_mirrored_wrap(0x60000);
    } else {
        if (flags & 0x20000000U) {
            render_set_mirrored_wrap(0x40000);
        } else if (flags & 0x10000000U) {
            render_set_mirrored_wrap(0x20000);
        } else {
            render_set_mirrored_wrap(0);
        }
    }
}
