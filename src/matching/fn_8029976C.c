typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct GXTexObj { u32 words[8]; } GXTexObj;
typedef struct GXTlutObj { u32 words[3]; } GXTlutObj;
typedef struct Texture {
    u32 format, unknown04, palette_format;
    s32 width, height;
    u32 unknown14, flags;
    u8 *data;
    GXTexObj object;
} Texture;
typedef struct RenderState {
    u16 mode00, mode02, mode04, bias_clamp, edge_lod, anisotropy;
    float scale0C, distance10, lod_bias;
    u16 filter, min_filter, mag_filter, wrap_s, wrap_t;
    u16 mode22, mode24, mode26, mode28, mode2A;
    u8 unknown2C[0x18];
    void *resource;
    s32 pending;
    u32 count;
} RenderState;
extern RenderState render_state_current;
extern u32 tlut_embedded_256_slot, tlut_embedded_16_slot, tlut_external_16_base, tlut_external_256_base;
extern s32 texture_palette_upload_on;
extern const float lbl_8034D2D8, lbl_8034D2DC, lbl_8034D2E0, lbl_8034D2E4;
extern const float lbl_8034D2E8, lbl_8034D2EC, lbl_8034D2F0, lbl_8034D2F4, lbl_8034D2F8;
extern void fn_802504F8(void *, void *, u32, u16);
extern void fn_80250540(void *, u32);
extern void fn_80250044(void *, void *, u16, u16, u32, u32, u32, u8, u32);
extern void fn_8024FDD0(void *, void *, u16, u16, u32, u32, u32, u8);
extern void fn_8025008C(void *, u32, u32, float, float, float, u8, u8, u32);
extern void fn_802504A4(void *, u32);
static inline void initialize_texture(Texture *texture, GXTexObj *object, u32 mipmap)
{
    if (texture->flags & 0x40000000) {
        GXTlutObj palette;
        u32 prefix = 0;
        u32 slot;
        if ((u8)texture->format == 9) {
            slot = tlut_embedded_256_slot;
            if (texture_palette_upload_on) {
                prefix = 0x200;
                fn_802504F8(&palette, texture->data, texture->palette_format, 256);
                fn_80250540(&palette, slot);
            }
        } else {
            slot = tlut_embedded_16_slot;
            if (texture_palette_upload_on) {
                prefix = 0x20;
                fn_802504F8(&palette, texture->data, texture->palette_format, 16);
                fn_80250540(&palette, slot);
            }
        }
        fn_80250044(object, texture->data + prefix, texture->width, texture->height,
            texture->format & 255, render_state_current.wrap_s, render_state_current.wrap_t, mipmap, slot);
    } else if (texture->flags & 0x8000) {
        u32 slot;
        if ((u8)texture->format == 9)
            slot = tlut_external_256_base + (render_state_current.count >> 4);
        else
            slot = tlut_external_16_base + render_state_current.count;
        fn_80250044(object, texture->data, texture->width, texture->height,
            texture->format & 255, render_state_current.wrap_s, render_state_current.wrap_t, mipmap, slot);
    } else {
        fn_8024FDD0(object, texture->data, texture->width, texture->height,
            texture->format & 255, render_state_current.wrap_s, render_state_current.wrap_t, mipmap);
    }
}

void render_texture_init_gx_object(Texture *texture, u32 unit)
{
    GXTexObj *object = &texture->object;
    s32 mipmap = (u8)(texture->flags >> 31);
    float min_lod, max_lod;
    initialize_texture(texture, object, mipmap);
    if (mipmap) {
        /* Retail leaves max_lod unassigned for unsupported mipmapped widths. */
        switch (texture->width) {
        case 8: max_lod = lbl_8034D2D8; break;
        case 16: max_lod = lbl_8034D2DC; break;
        case 32: max_lod = lbl_8034D2E0; break;
        case 64: max_lod = lbl_8034D2E4; break;
        case 128: max_lod = lbl_8034D2E8; break;
        case 256: max_lod = lbl_8034D2EC; break;
        case 512: max_lod = lbl_8034D2F0; break;
        case 1024: max_lod = lbl_8034D2F4; break;
        }
        min_lod = lbl_8034D2F8;
    } else {
        min_lod = max_lod = lbl_8034D2F8;
    }
    if (mipmap) {
        if (texture->flags & 0x40000000) {
            switch (render_state_current.filter) {
            case 0: render_state_current.min_filter = 2; render_state_current.mag_filter = 0; break;
            case 0x2000: render_state_current.min_filter = 3; render_state_current.mag_filter = 1; break;
            case 0x4000: render_state_current.min_filter = 2; render_state_current.mag_filter = 1; break;
            case 0x6000: render_state_current.min_filter = 3; render_state_current.mag_filter = 1; break;
            }
        } else {
            switch (render_state_current.filter) {
            case 0: render_state_current.min_filter = 2; render_state_current.mag_filter = 0; break;
            case 0x2000: render_state_current.min_filter = 3; render_state_current.mag_filter = 1; break;
            case 0x4000: render_state_current.min_filter = 4; render_state_current.mag_filter = 1; break;
            case 0x6000: render_state_current.min_filter = 5; render_state_current.mag_filter = 1; break;
            }
        }
    } else {
        switch (render_state_current.filter) {
        case 0: render_state_current.min_filter = 0; render_state_current.mag_filter = 0; break;
        case 0x2000: render_state_current.min_filter = 1; render_state_current.mag_filter = 1; break;
        case 0x4000: render_state_current.min_filter = 0; render_state_current.mag_filter = 0; break;
        case 0x6000: render_state_current.min_filter = 0; render_state_current.mag_filter = 0; break;
        }
    }
    fn_8025008C(object, render_state_current.min_filter, render_state_current.mag_filter,
        min_lod, max_lod, render_state_current.lod_bias, render_state_current.bias_clamp,
        render_state_current.edge_lod, render_state_current.anisotropy);
    fn_802504A4(object, unit);
}
