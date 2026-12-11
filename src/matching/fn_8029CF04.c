typedef signed int s32;
typedef unsigned short u16;

typedef struct {
    unsigned char pad_0[0x1E];
    u16 field_1E;
    u16 field_20;
    unsigned char pad_22[0x26];
    s32 field_48;
} MaterialBindDefaultTextureUnk;

extern MaterialBindDefaultTextureUnk render_state_current;
extern unsigned char default_texture_header[];

extern void render_texture_init_gx_object(void *arg0, int arg1);

void material_bind_default_texture(void) {
    u16 old_1e = render_state_current.field_1E;
    u16 old_20 = render_state_current.field_20;

    render_state_current.field_1E = 2;
    render_state_current.field_20 = 2;
    render_texture_init_gx_object(default_texture_header, 1);
    render_state_current.field_1E = old_1e;
    render_state_current.field_20 = old_20;
    render_state_current.field_48 = -1;
}
