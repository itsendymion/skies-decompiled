/* Shadow-volume draw: parse the vertex chunk list (counting vertices, remembering the
   position payload of chunk 0x22 and the last vertex format), then draw the s16 polygon
   list twice (subtractive blend / cull front, then additive blend / cull back) submitting
   every 0x38 record as GX_COLOR0A0-lit triangles, and finally restore cull mode 0. */
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef struct EffectStream {
    u32 *commands_00;
    s16 *entries_04;
    u8 pad_08[0x0C];
    f32 level_14;
} EffectStream;

extern GXColor shadow_volume_material_colour;
extern u32 chunk_draw_flags;
extern u32 frame_loaded_vertex_count;
extern u32 frame_cpu_vertex_count;
extern u32 shadow_model_vertex_format;
extern const void *shadow_model_positions;

extern s32 cull_test_bounding_sphere(EffectStream *stream);
extern void fn_80251A58(u32 type, u32 src, u32 dst, u32 op);
extern void fn_8024E6DC(s32 mode);
extern void view_load_projection_lit(void);
extern void display_list_note_drawn(s32 value);
extern void fn_8024DD6C(u32 value);
extern void material_set_unlit_channels(s32 code, u32 kind, s32 mode);
extern void tev_setup_untextured(s32 flag);
extern void fn_8024F9A8(int channel, GXColor color);
extern void shadow_volume_submit_triangles(s16 *vertices, const void *base, u32 count);

/* Vertex chunk walk: each chunk is a word of type (low byte), flags and size in words
   (high halfword) followed by a word of index offset / vertex count. The chunk head is
   the low halfword of the first word; its low byte is the chunk type. */
static inline void ParseCommands(u32 *list)
{
    u32 header;
    u32 *cursor;
    u32 arg;
    u32 count;
    u32 words;
    u32 format;
    s16 head;

    cursor = list;
    while (((header = *cursor) & 0xFF) != 0xFF) {
        words = header >> 16;
        arg = cursor[1];
        cursor += 2;
        count = arg >> 16;
        frame_loaded_vertex_count += count;
        format = header & 0x7FFF;
        frame_cpu_vertex_count += count;
        head = header;
        switch (head & 0xFF) {
        case 0x22:
            shadow_model_positions = cursor;
            break;
        }
        cursor += words - 1;
    }
    shadow_model_vertex_format = format;
}

/* Draw record header: the second halfword is the unsigned record length. */
static inline u32 RecordLength(const s16 *record)
{
    return ((const u16 *)record)[1];
}

static inline void DrawList(s16 *walker, u32 format, const void *positions)
{
    s16 count;
    s32 code;
    s16 skip;
    s16 word;
    u32 length;

    while ((word = *walker) != 0xFF) {
        code = word & 0xFF;
        if (code < 0x10) {
            walker += 2;
        } else if ((s16)code < 0x38) {
            skip = walker[1];
            walker += 2;
            walker += skip;
        } else {
            count = walker[2];
            length = RecordLength(walker);
            walker += 3;
            display_list_note_drawn(1);
            if ((s16)code == 0x38) {
                fn_8024DD6C(0);
                material_set_unlit_channels(code, format, 0);
                tev_setup_untextured(0);
                fn_8024F9A8(4, shadow_volume_material_colour);
                shadow_volume_submit_triangles(walker, positions, count);
            }
            walker += length - 1;
        }
    }
}

s32 shadow_volume_draw_model(EffectStream *stream)
{
    u32 *list;
    s16 *entries;

    shadow_volume_material_colour.r = 0x33;
    shadow_volume_material_colour.g = 0;
    shadow_volume_material_colour.b = 0;
    shadow_volume_material_colour.a = 0xFF;

    if ((chunk_draw_flags & 0x100) && stream->level_14 > 0.0f) {
        if (cull_test_bounding_sphere(stream) != 0) {
            return -1;
        }
    }

    list = stream->commands_00;
    if (list != 0) {
        ParseCommands(list);
    }

    fn_80251A58(3, 1, 1, 0);
    fn_8024E6DC(1);
    entries = stream->entries_04;
    if (entries != 0) {
        view_load_projection_lit();
        DrawList(entries, shadow_model_vertex_format, shadow_model_positions);
    }

    fn_80251A58(1, 1, 1, 0);
    fn_8024E6DC(2);
    entries = stream->entries_04;
    if (entries != 0) {
        view_load_projection_lit();
        DrawList(entries, shadow_model_vertex_format, shadow_model_positions);
    }

    fn_8024E6DC(0);
    return 0;
}
