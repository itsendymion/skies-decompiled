typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 lbl_80347C80;
extern u8 *lbl_80347DB0;

extern void fn_80285544(void);
extern void fn_8028550C(void);
extern u32 fn_8026CED0(u32 voice_id);

void fn_802804EC(u16 *keys, u32 count)
{
    u8 *node;

    node = lbl_80347DB0;
    while (node != 0) {
        u32 index;
        u16 *key = keys;
        u8 *next = *(u8 **)node;

        for (index = 0; index < count; ++index) {
            if (*(u16 *)(node + 0x44) == *key) {
                if (lbl_80347C80 != 0) {
                    fn_80285544();
                    if ((*(u32 *)(node + 0x10) & 0x10000) != 0) {
                        if (*(u8 **)node != 0) {
                            *(u8 **)(*(u8 **)node + 4) = *(u8 **)(node + 4);
                        }

                        if (*(u8 **)(node + 4) != 0) {
                            *(u8 **)(*(u8 **)(node + 4)) = *(u8 **)node;
                        } else {
                            lbl_80347DB0 = *(u8 **)node;
                        }

                        {
                            u32 flags = *(u32 *)(node + 0x10);
                            flags &= 0xFFFF;
                            *(u32 *)(node + 0x10) = flags;
                        }
                        if (*(u32 *)(node + 0x3C) != 0xFFFFFFFF) {
                            fn_8026CED0(*(u32 *)(node + 0x3C));
                        }
                    }
                    fn_8028550C();
                }
                break;
            }
            key = (u16 *)((u8 *)key + 0xA);
        }

        node = next;
    }
}
