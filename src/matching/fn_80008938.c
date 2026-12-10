typedef signed short s16;
typedef unsigned char u8;

extern int battle_match_find_next_run(void* arg0, s16 arg1, s16 arg2, s16* arg3, s16* arg4, int arg5);
extern int arena_allocate_filled(void** out, int size, u8 value);

/* Builds one 16-byte run node {a, b, first, second} for the first run of
   entries matching (a, b). Returns null when nothing matches. */
void* battle_match_build_node(void* arg0, s16 arg1, s16 arg2) {
    void* out = 0;
    s16 first;
    s16 second;

    if (arg0 != 0) {
        if ((s16)battle_match_find_next_run(arg0, arg1, arg2, &first, &second, 0) != 0) {
            if (arena_allocate_filled(&out, 0x10, 0) != 0) {
                ((s16*)out)[0] = arg1;
                ((s16*)out)[1] = arg2;
                ((s16*)out)[2] = first;
                ((s16*)out)[3] = second;
                return out;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }

    return 0;
}
