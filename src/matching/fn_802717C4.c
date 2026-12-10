typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct StreamEntry {
    u32 next;
    u32 key;
    u8 unknown08[4];
    u8 state;
    u8 unknown0D[0x3F];
    u32 voice;
    u8 unknown50[0x14];
} StreamEntry;

extern StreamEntry lbl_8032C730[64];
extern void fn_80279AA8(u32 voice);
extern void fn_80285544(void);
extern void fn_8028550C(void);
extern s32 fn_8026ED50(u32 key);

static inline s32 find_local(u32 key) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (lbl_8032C730[i].state && key == lbl_8032C730[i].key) {
            return i;
        }
    }
    return -1;
}

#define STOP_ENTRY(index) \
    if (lbl_8032C730[(index)].state == 1 || \
        lbl_8032C730[(index)].state == 2) { \
        fn_80279AA8(lbl_8032C730[(index)].voice); \
        lbl_8032C730[(index)].state = 3; \
    }

void fn_802717C4(u32 key) {
    u32 i;

    fn_80285544();
    i = find_local(key);
    if (i != -1) {
        STOP_ENTRY(i);
        key = lbl_8032C730[i].next;
        if (key != -1) {
            u32 i;

            fn_80285544();
            i = find_local(key);
            if (i != -1) {
                STOP_ENTRY(i);
                key = lbl_8032C730[i].next;
                if (key != -1) {
                    u32 i;

                    fn_80285544();
                    i = find_local(key);
                    if (i != -1) {
                        STOP_ENTRY(i);
                        key = lbl_8032C730[i].next;
                        if (key != -1) {
                            u32 i;

                            fn_80285544();
                            i = find_local(key);
                            if (i != -1) {
                                STOP_ENTRY(i);
                                key = lbl_8032C730[i].next;
                                if (key != -1) {
                                    u32 i;

                                    fn_80285544();
                                    i = fn_8026ED50(key);
                                    if (i != -1) {
                                        STOP_ENTRY(i);
                                        key = lbl_8032C730[i].next;
                                        if (key != -1) {
                                            fn_802717C4(key);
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
    }
    fn_8028550C();
}
