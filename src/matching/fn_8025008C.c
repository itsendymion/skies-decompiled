typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef enum GXTexFilter {
    GX_NEAR,
    GX_LINEAR,
    GX_NEAR_MIP_NEAR,
    GX_LIN_MIP_NEAR,
    GX_NEAR_MIP_LIN,
    GX_LIN_MIP_LIN
} GXTexFilter;

typedef enum GXAnisotropy {
    GX_ANISO_1,
    GX_ANISO_2,
    GX_ANISO_4
} GXAnisotropy;

typedef struct GXTexObject {
    u32 mode_0;
    u32 mode_1;
} GXTexObject;

extern u8 lbl_80346990[6];

#define filter_conversion lbl_80346990

void fn_8025008C(
    void *object,
    GXTexFilter minimum_filter,
    GXTexFilter magnification_filter,
    f32 minimum_level,
    f32 maximum_level,
    f32 level_bias,
    u8 bias_clamp,
    u8 edge_level,
    GXAnisotropy maximum_anisotropy
) {
    u8 encoded_bias;
    u8 encoded_minimum;
    u8 encoded_maximum;
    GXTexObject *texture = (GXTexObject *)object;

    if (level_bias < -4.0f) {
        level_bias = -4.0f;
    } else if (level_bias >= 4.0f) {
        level_bias = 3.99f;
    }
    encoded_bias = 32.0f * level_bias;
    texture->mode_0 =
        (texture->mode_0 & ~(0xFFU << 9)) |
        (encoded_bias << 9);
    texture->mode_0 =
        (texture->mode_0 & ~(1U << 4)) |
        (((magnification_filter == GX_LINEAR) ? 1 : 0) << 4);
    texture->mode_0 =
        (texture->mode_0 & ~(7U << 5)) |
        (filter_conversion[minimum_filter] << 5);
    texture->mode_0 =
        (texture->mode_0 & ~(1U << 8)) |
        ((edge_level ? 0 : 1) << 8);
    texture->mode_0 &= 0xFFFDFFFFU;
    texture->mode_0 &= 0xFFFBFFFFU;
    texture->mode_0 =
        (texture->mode_0 & ~(3U << 19)) |
        (maximum_anisotropy << 19);
    texture->mode_0 =
        (texture->mode_0 & ~(1U << 21)) |
        (bias_clamp << 21);

    if (minimum_level < 0.0f) {
        minimum_level = 0.0f;
    } else if (minimum_level > 10.0f) {
        minimum_level = 10.0f;
    }
    encoded_minimum = 16.0f * minimum_level;
    if (maximum_level < 0.0f) {
        maximum_level = 0.0f;
    } else if (maximum_level > 10.0f) {
        maximum_level = 10.0f;
    }
    encoded_maximum = 16.0f * maximum_level;
    texture->mode_1 =
        (texture->mode_1 & ~0xFFU) | encoded_minimum;
    texture->mode_1 =
        (texture->mode_1 & ~(0xFFU << 8)) |
        (encoded_maximum << 8);
}
