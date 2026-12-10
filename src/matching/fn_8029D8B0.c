typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad_000[0x30C];
    u32 field_30C;
    u32 field_310;
    u32 field_314;
    u32 field_318;
    u32 field_31C;
    u32 field_320;
} ResourceBlock;

extern void fn_8024FA9C(int enabled);
extern void fn_8024FAE0(int slot, int value, int arg2, int mode,
                        u32 resource0, u32 resource1, u32 resource2);

void material_set_lit_channels(ResourceBlock *block, int unused, u8 selector, u8 value) {
    fn_8024FA9C(1);

    switch (selector) {
    case 34:
    case 36:
    case 41:
    case 43:
        fn_8024FAE0(0, value, 0, 0,
                    block->field_30C, block->field_310, block->field_314);
        fn_8024FAE0(2, 0, 0, 0,
                    block->field_318, block->field_31C, block->field_320);
        fn_8024FAE0(1, 0, 0, 0, 0, 0, 2);
        fn_8024FAE0(3, 0, 0, 0, 0, 0, 2);
        break;

    case 35:
    case 42:
        fn_8024FAE0(0, value, 0, 1,
                    block->field_30C, block->field_310, block->field_314);
        fn_8024FAE0(2, 0, 0, 1,
                    block->field_318, block->field_31C, block->field_320);
        fn_8024FAE0(1, 0, 0, 0, 0, 0, 2);
        fn_8024FAE0(3, 0, 0, 0, 0, 0, 2);
        break;
    }
}
