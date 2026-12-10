typedef signed int s32;

extern s32 forced_strip_keep_mask;
extern s32 forced_strip_set_mask;

void chunk_cpu_set_forced_strip_flags(s32 arg0, s32 arg1) {
    forced_strip_keep_mask = arg0;
    forced_strip_set_mask = arg1;
}
