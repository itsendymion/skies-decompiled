typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct GXData {
    u8 pad0[8];
    u32 reg08;
    u32 pad0C;
    u32 reg10;
} GXData;

extern GXData *gx;
extern volatile u16 *__cpReg;

void fn_8024CA2C(void) {
    GXData *data = gx;

    data->reg08 = (data->reg08 & ~1U) | 1U;
    __cpReg[1] = data->reg08;
}

void fn_8024CA50(void) {
    GXData *data = gx;

    data->reg08 &= ~1U;
    __cpReg[1] = data->reg08;
}

void fn_8024CA70(u8 enable) {
    u32 value = enable ? 1U : 0U;
    GXData *data = gx;

    data->reg08 = (data->reg08 & ~0x10U) | (value << 4);
    __cpReg[1] = data->reg08;
}

void fn_8024CAAC(u8 arg0, u8 arg1) {
    GXData *data = gx;

    data->reg08 = (data->reg08 & ~0x4U) | ((u32)arg0 << 2);
    data->reg08 = (data->reg08 & ~0x8U) | ((u32)arg1 << 3);
    __cpReg[1] = data->reg08;
}

void fn_8024CAE8(u8 arg0, u8 arg1) {
    GXData *data = gx;

    data->reg10 = (data->reg10 & ~1U) | (u32)arg0;
    data->reg10 = (data->reg10 & ~0x2U) | ((u32)arg1 << 1);
    __cpReg[2] = data->reg10;
}
