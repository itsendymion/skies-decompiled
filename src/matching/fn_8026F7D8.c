typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Pair8026F7D8 {
    s16 first;
    s16 second;
} Pair8026F7D8;

typedef struct Entry8026F7D8 {
    u32 next;
    u32 key;
    u8 pad8[4];
    u8 active;
    u8 pad0d[0x17];
    s16 count;
    u8 pad26[6];
    Pair8026F7D8 values[8];
    u8 pad4c[0x18];
} Entry8026F7D8;

extern Entry8026F7D8 lbl_8032C730[64];
extern void fn_80285544(void);
extern void fn_8028550C(void);
extern s32 fn_8026ED50(u32 key);

static inline s32 find_local(u32 key) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_8032C730[i].active && key == lbl_8032C730[i].key) {
            return i;
        }
    }
    return -1;
}

#define COPY_ENTRY(index, source) \
    for (j = 0; j < 8; j++) { \
        lbl_8032C730[(index)].values[j].first = (source)[j].first; \
        lbl_8032C730[(index)].values[j].second = (source)[j].second; \
    } \
    lbl_8032C730[(index)].count = 8

void fn_8026F7D8(u32 key, Pair8026F7D8 *values) {
    u32 i;
    s32 j;
    fn_80285544();
    i = find_local(key);
    if (i != -1) {
        COPY_ENTRY(i, values);
        key = lbl_8032C730[i].next;
        if (key != -1) {
            u32 i;
            s32 j;

            fn_80285544();
            i = find_local(key);
            if (i != -1) {
                COPY_ENTRY(i, values);
                key = lbl_8032C730[i].next;
                if (key != -1) {
                    u32 i;
                    s32 j;

                    fn_80285544();
                    i = find_local(key);
                    if (i != -1) {
                        COPY_ENTRY(i, values);
                        key = lbl_8032C730[i].next;
                        if (key != -1) {
                            u32 i;
                            s32 j;

                            fn_80285544();
                            i = fn_8026ED50(key);
                            if (i != -1) {
                                COPY_ENTRY(i, values);
                                key = lbl_8032C730[i].next;
                                if (key != -1) {
                                    fn_8026F7D8(key, values);
                                }
                            }
                            fn_8028550C();
                        }
                    }
                    fn_8028550C();
                }
            }
            fn_8028550C();
        }
    }
    fn_8028550C();
}
