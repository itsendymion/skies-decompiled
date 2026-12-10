typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef union ColorWord {
    u32 word;
    u8 channels[4];
} ColorWord;

typedef struct RendererColorState {
    ColorWord color;
    u8 unknown_04[4]; /* Remaining bytes of the retail eight-byte symbol. */
} RendererColorState;

extern RendererColorState material_colour;

extern void primitive_apply_pipeline_preset(s32 mode, s32 value);
extern void fn_8024F9A8(s32 count, u32 *words);
extern void fn_8024E680(s32 a, s32 b, s32 c);
extern void render_texture_bind_current_list(s32 target);

void primitive_begin_textured_points(s32 target_index, u32 packed_color, s32 state_value)
{
    s32 target = target_index;
    u32 color = packed_color;
    s32 value = state_value;

    u32 word;
    u32 original_color = color;

    material_colour.color.channels[3] = color >>= 24;
    material_colour.color.channels[0] = original_color >> 16;
    material_colour.color.channels[1] = original_color >> 8;
    material_colour.color.channels[2] = original_color;
    primitive_apply_pipeline_preset(2, value);
    word = material_colour.color.word;
    fn_8024F9A8(4, &word);
    fn_8024E680(0, 0, 1);
    render_texture_bind_current_list(target);
}
