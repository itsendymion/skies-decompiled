typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef enum GXFogType {
    GX_FOG_NONE,
    GX_FOG_PERSP_LIN = 2,
    GX_FOG_PERSP_EXP = 4,
    GX_FOG_PERSP_EXP2,
    GX_FOG_PERSP_REVEXP,
    GX_FOG_PERSP_REVEXP2,
    GX_FOG_ORTHO_LIN = 10,
    GX_FOG_ORTHO_EXP = 12,
    GX_FOG_ORTHO_EXP2,
    GX_FOG_ORTHO_REVEXP,
    GX_FOG_ORTHO_REVEXP2
} GXFogType;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

extern GXData *gx;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

#define GX_WRITE_BP_REG(value) \
    do { \
        GXWGFifo.u8 = 0x61; \
        GXWGFifo.u32 = (value); \
        (void)0; \
    } while (0)

void fn_802517A8(
    GXFogType type,
    f32 start_z,
    f32 end_z,
    f32 near_z,
    f32 far_z,
    GXColor color
) {
    u32 fog_color;
    u32 fog_0;
    u32 fog_1;
    u32 fog_2;
    u32 fog_3;
    f32 coefficient_a;
    f32 coefficient_b;
    f32 mantissa_b;
    f32 coefficient_c;
    f32 encoded_a;
    f32 encoded_c;
    u32 exponent_b;
    u32 encoded_mantissa_b;
    u32 encoded_shift_b;
    u32 encoded_a_bits;
    u32 encoded_c_bits;

    if (far_z == near_z || end_z == start_z) {
        coefficient_a = 0.0f;
        coefficient_b = 0.5f;
        coefficient_c = 0.0f;
    } else {
        coefficient_a =
            (far_z * near_z) /
            ((far_z - near_z) * (end_z - start_z));
        coefficient_b = far_z / (far_z - near_z);
        coefficient_c = start_z / (end_z - start_z);
    }

    mantissa_b = coefficient_b;
    exponent_b = 0;
    while (mantissa_b > 1.0) {
        mantissa_b *= 0.5f;
        exponent_b++;
    }
    while (mantissa_b > 0.0f && mantissa_b < 0.5) {
        mantissa_b *= 2.0f;
        exponent_b--;
    }

    encoded_a = coefficient_a / (f32)(1 << (exponent_b + 1));
    encoded_mantissa_b = 8.388638e6f * mantissa_b;
    encoded_shift_b = exponent_b + 1;
    encoded_c = coefficient_c;

    fog_1 = 0;
    SET_REG_FIELD(fog_1, 24, 0, encoded_mantissa_b);
    SET_REG_FIELD(fog_1, 8, 24, 0xEF);

    fog_2 = 0;
    SET_REG_FIELD(fog_2, 5, 0, encoded_shift_b);
    SET_REG_FIELD(fog_2, 8, 24, 0xF0);

    encoded_a_bits = *(u32 *)&encoded_a;
    encoded_c_bits = *(u32 *)&encoded_c;

    fog_0 = 0;
    SET_REG_FIELD(fog_0, 11, 0, (encoded_a_bits >> 12) & 0x7FF);
    SET_REG_FIELD(fog_0, 8, 11, (encoded_a_bits >> 23) & 0xFF);
    SET_REG_FIELD(fog_0, 1, 19, encoded_a_bits >> 31);
    SET_REG_FIELD(fog_0, 8, 24, 0xEE);

    fog_3 = 0;
    SET_REG_FIELD(fog_3, 11, 0, (encoded_c_bits >> 12) & 0x7FF);
    SET_REG_FIELD(fog_3, 8, 11, (encoded_c_bits >> 23) & 0xFF);
    SET_REG_FIELD(fog_3, 1, 19, encoded_c_bits >> 31);
    SET_REG_FIELD(fog_3, 1, 20, 0);
    SET_REG_FIELD(fog_3, 3, 21, type);
    SET_REG_FIELD(fog_3, 8, 24, 0xF1);

    fog_color = 0;
    SET_REG_FIELD(fog_color, 8, 0, color.b);
    SET_REG_FIELD(fog_color, 8, 8, color.g);
    SET_REG_FIELD(fog_color, 8, 16, color.r);
    SET_REG_FIELD(fog_color, 8, 24, 0xF2);

    GX_WRITE_BP_REG(fog_0);
    GX_WRITE_BP_REG(fog_1);
    GX_WRITE_BP_REG(fog_2);
    GX_WRITE_BP_REG(fog_3);
    GX_WRITE_BP_REG(fog_color);
    gx->bp_sent = 0;
}
