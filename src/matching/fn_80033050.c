typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn80033050Vec3 { float x; float y; float z; } Fn80033050Vec3;
typedef struct Fn80033050Color { u8 red; u8 green; u8 blue; u8 alpha; } Fn80033050Color;
typedef struct Fn80033050Input {
    u8 pad_00[4];
    Fn80033050Vec3 positions[4];
    s16 index_34;
    u8 pad_36[6];
    Fn80033050Color colors[4];
    s16 texcoords[8];
    void *resource;
} Fn80033050Input;
typedef struct Fn80033050Record {
    float x; float y; float z; float u; float v; u32 color;
} Fn80033050Record;
extern int battle_quad_strip_order[4];
extern int render_submit_flags;
extern const float lbl_80348578;
extern void effect_draw_textured_strip(void *resource, s16 index, Fn80033050Record *records,
                        int count, int flag, int flags);

/* Converts a quad draw record into four position/uv/colour vertices in strip
   order (battle_quad_strip_order = {0, 3, 1, 2}) and submits them with effect_draw_textured_strip. */
void battle_draw_quad_record(Fn80033050Input *input) {
    Fn80033050Record records[4];
    int indices[4];
    int i;
    Fn80033050Record *record = records;
    int *table;

    table = battle_quad_strip_order;
    indices[0] = table[0];
    indices[1] = table[1];
    indices[2] = table[2];
    indices[3] = table[3];

    for (i = 0; i < 4; i++, record++) {
        int index = indices[i];
        int texcoord_index = index * 2;
        record->x = input->positions[index].x;
        record->y = input->positions[index].y;
        record->z = input->positions[index].z;
        /* lbl_80348578 = 1/255: s16 texcoords to float uv. */
        record->u = lbl_80348578 * (float)input->texcoords[texcoord_index];
        record->v = lbl_80348578 * (float)input->texcoords[texcoord_index + 1];
        record->color = ((u32)input->colors[index].red << 24) |
                           ((u32)input->colors[index].green << 16) |
                           ((u32)input->colors[index].blue << 8) |
                           input->colors[index].alpha;
    }
    effect_draw_textured_strip(input->resource, input->index_34, records, 4, 1,
                render_submit_flags);
}
