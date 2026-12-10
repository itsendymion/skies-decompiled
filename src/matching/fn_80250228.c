typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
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
    u32 image_0;
    u32 image_3;
    void *user_data;
    u32 format;
    u32 palette_name;
    u16 load_count;
    u8 load_format;
    u8 flags;
} GXTexObject;

extern u8 lbl_80346998[8];

void fn_80250228(
    const void *object,
    GXTexFilter *minimum_filter,
    GXTexFilter *magnification_filter,
    f32 *minimum_level,
    f32 *maximum_level,
    f32 *level_bias,
    u8 *bias_clamp,
    u8 *edge_level,
    GXAnisotropy *maximum_anisotropy
) {
    const GXTexObject *texture = (const GXTexObject *)object;
    s16 encoded_bias;

    *minimum_filter =
        lbl_80346998[(texture->mode_0 >> 5) & 7];
    *magnification_filter =
        (texture->mode_0 >> 4) & 1;
    *minimum_level =
        (u8)texture->mode_1 / 16.0f;
    *maximum_level =
        ((texture->mode_1 >> 8) & 0xFF) / 16.0f;
    encoded_bias =
        (s32)((texture->mode_0 >> 9) & 0xFF);
    *level_bias = (s8)encoded_bias / 32.0f;
    *bias_clamp =
        (texture->mode_0 >> 21) & 1;
    *edge_level =
        !((texture->mode_0 >> 8) & 1);
    *maximum_anisotropy =
        (texture->mode_0 >> 19) & 3;
}
