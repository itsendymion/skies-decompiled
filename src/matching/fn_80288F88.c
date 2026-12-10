typedef signed int s32;

extern s32 chunk_draw_flags;

void chunk_cpu_set_control_flags(s32 arg0) {
    chunk_draw_flags = arg0;
}
