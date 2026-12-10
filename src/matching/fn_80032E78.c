typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Color { u8 red; u8 green; u8 blue; u8 alpha; } Color;
typedef struct RenderState { u32 values[10]; } RenderState;
typedef struct EffectPacket {
    u32 header; Vec3f position; Vec3f direction;
    u32 field_1c; u32 field_20; u32 field_24;
    f32 lower; f32 upper; void *resource; s16 count;
    u16 state_36; u16 state_38; u16 state_3a;
    Color colors[4]; void *owner;
} EffectPacket;
typedef struct EffectSource {
    u32 field_00; u32 field_04; void *field_08; u32 field_0c;
    u32 field_10; u32 field_14; u32 field_18; Vec3f position;
    u32 field_28; u32 field_2c; void *field_30; f32 scale;
} EffectSource;

extern f32 lbl_80348574;
extern void *memset(void *destination, int value, u32 size);
extern void draw_context_init_default(RenderState *state);
extern int draw_context_push(RenderState *state);
extern int draw_context_pop(void *destination);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_camera_copy_eye(Vec3f *destination);
extern void battle_draw_camera_facing_quad(EffectPacket *packet, void *arg0, void *arg1,
                        void *arg2);

/* Pushes a render context, builds a white effect-quad packet from `source`
   (red channel shaded by `intensity`) and draws it with battle_draw_camera_facing_quad. */
void battle_effect_draw_quad(int variant, EffectSource *source, s16 count,
                 f32 intensity, void *arg0, void *arg1, void *arg2) {
    RenderState state;
    EffectPacket packet;
    int shade;

    draw_context_init_default(&state);
    if (variant != 0) {
        /* Variant size words, as in battle_two_pass_fill_sizes. */
        state.values[7] = 8;
        state.values[8] = 10;
    }
    if (draw_context_push(&state) != 0) {
        memset(&packet, 0, sizeof(packet));
        packet.lower = source->scale;
        packet.upper = source->scale;
        packet.owner = source->field_08;
        if (count < 0) count = 0;
        packet.count = count;
        /* battle_draw_camera_facing_quad reads this packet word (+0x30) as the s32 roll. */
        packet.resource = source->field_30;
        battle_vector_copy(&source->position, &packet.position);
        battle_camera_copy_eye(&packet.direction);
        /* 255.0f; 0xFF + shade, truncated to u8, is the red channel. */
        shade = (s16)(lbl_80348574 * intensity);
        shade += 0xff;
        packet.colors[0].red = (u8)shade;
        packet.colors[0].green = 0xff;
        packet.colors[0].blue = 0xff;
        packet.colors[0].alpha = 0xff;
        packet.colors[1].red = (u8)shade;
        packet.colors[1].green = 0xff;
        packet.colors[1].blue = 0xff;
        packet.colors[1].alpha = 0xff;
        packet.colors[2].red = (u8)shade;
        packet.colors[2].green = 0xff;
        packet.colors[2].blue = 0xff;
        packet.colors[2].alpha = 0xff;
        packet.colors[3].red = (u8)shade;
        packet.colors[3].green = 0xff;
        packet.colors[3].blue = 0xff;
        packet.colors[3].alpha = 0xff;
        /* arg1: uv/roll index, arg0: transform or 0, arg2: depth mode. */
        battle_draw_camera_facing_quad(&packet, arg1, arg0, arg2);
        draw_context_pop(0);
    }
}
