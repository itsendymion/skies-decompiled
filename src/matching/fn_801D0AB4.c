extern unsigned int scene_render_flags;
extern int scene_render_flags_extra;

extern void material_set_uses_default_texture(int value);

unsigned int render_flags_for_request(unsigned int arg0) {
    unsigned int result;

    if (scene_render_flags == 0x80000) {
        result = arg0;
    } else {
        result = scene_render_flags | (arg0 & 0x7F);
    }

    if (scene_render_flags_extra != 0 && (arg0 & 0xFFFFFF00) == 0) {
        result |= scene_render_flags_extra | (arg0 & 0x7F);
    }

    if ((result & 0x2000) != 0) {
        material_set_uses_default_texture(1);
    }

    return result;
}
