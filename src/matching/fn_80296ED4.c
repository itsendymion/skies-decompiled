typedef signed short s16;
typedef signed int s32;

typedef struct {
    unsigned char pad_0[0x18];
    s16 field_18;
    unsigned char pad_1A[0x2E];
    s32 field_48;
} RenderSetTextureFilterState;

extern RenderSetTextureFilterState render_state_current;

void render_set_texture_filter(s16 value) {
    render_state_current.field_18 = value;
    render_state_current.field_48 = -1;
}
