typedef unsigned int u32;

extern u32 texture_memory_at_setup;

u32 render_texture_memory_in_use(u32 *arg0, u32 *arg1);

u32 render_texture_memory_figures(u32 arg0) {
    u32 value0;
    u32 value1;

    if (arg0 == 2) {
        return texture_memory_at_setup;
    }

    render_texture_memory_in_use(&value0, &value1);
    if (arg0 == 0) {
        return value0;
    }
    return value1;
}
