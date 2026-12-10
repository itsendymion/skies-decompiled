typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Entry8026F20C {
    u8 pad0[0x0c];
    u8 state;
    u8 pad0d[0x3f];
    u32 field_4c;
    u8 pad50[0x09];
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    u8 pending0;
    u8 pending1;
    u8 pad60[0x04];
} Entry8026F20C;

extern Entry8026F20C lbl_8032C730[64];
extern u8 lbl_8032B388[];
extern u32 lbl_80347CAC;
extern f32 lbl_8034CD60;

extern void fn_80285544(void);
extern void fn_8028550C(void);
extern void fn_80283CB4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6);

void fn_8026F20C(void) {
    u32 flags;
    u8 value0;
    u8 value1;

    fn_80285544();

    {
        u32 i = 0;

        while (i < lbl_8032B388[0x210]) {
            Entry8026F20C *entry = &lbl_8032C730[i];
            if (entry->state != 0) {
                value0 = entry->pending0;
                flags = lbl_80347CAC;
                entry->color1 = value0;
                value1 = entry->pending1;
                entry->color2 = value1;

                if (flags & 1) {
                    entry->color1 = 0x40;
                    entry->color2 = 0;
                } else if (!(flags & 2)) {
                    entry->color2 = 0;
                }

                if (entry->state != 3) {
                    fn_80283CB4(entry->field_4c, 0, entry->color1 << 16, entry->color2 << 16,
                                 lbl_8034CD60 * (f32)entry->color0,
                                 lbl_8034CD60 * (f32)entry->color3,
                                 lbl_8034CD60 * (f32)entry->color4);
                }
            }
            i++;
        }
    }

    fn_8028550C();
}
