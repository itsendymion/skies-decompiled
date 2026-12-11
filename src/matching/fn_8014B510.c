typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipSmokeBillboardEntry {
    u8 pad_000[4];
    u32 count_004;
} ShipSmokeBillboardEntry;

typedef struct ShipSmokeBillboardInput {
    f32 x_000;
    f32 y_004;
    s16 index_008;
    u8 pad_00a[2];
    s32 color_scale_00c;
    s32 color_type_010;
    u8 color_014[4];
    u8 pad_018[4];
    ShipSmokeBillboardEntry *entry_01c;
} ShipSmokeBillboardInput;

typedef union ShipSmokeBillboardColor {
    u8 bytes[4];
    u32 word;
} ShipSmokeBillboardColor;

typedef struct ShipSmokeBillboardVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 color;
} ShipSmokeBillboardVertex;

extern const f32 lbl_8034A6E0;
extern const f32 lbl_8034A6E4;
extern const f32 lbl_8034A6EC;
extern const f32 lbl_8034A70C;
extern const f32 lbl_8034A73C;

extern s32 render_texture_bind_current_list(s32 index);
extern void primitive_textured_strip_3d(void *matrix, s32 count, s32 matrix_id);

void ship_smoke_billboard(ShipSmokeBillboardInput *input) {
    f32 x;
    f32 y;
    u8 first_color;
    ShipSmokeBillboardColor color;
    ShipSmokeBillboardVertex matrix[4];

    x = lbl_8034A73C * input->x_000;
    y = lbl_8034A73C * input->y_004;
    first_color = input->color_014[0];
    color.bytes[0] = first_color;
    if (input->color_type_010 != 0) {
        color.bytes[1] = input->color_014[1];
        color.bytes[2] = input->color_014[2];
        color.bytes[3] = input->color_014[3];
    } else {
        color.bytes[3] = 0xff;
        color.bytes[2] = 0xff;
        color.bytes[1] = 0xff;
    }

    if (input->color_scale_00c != 0) {
        f32 scale = lbl_8034A70C * (f32)first_color;
        color.bytes[1] = (u8)((f32)color.bytes[1] * scale);
        color.bytes[2] = (u8)((f32)color.bytes[2] * scale);
        color.bytes[3] = (u8)((f32)color.bytes[3] * scale);
    }

    if (input->entry_01c != 0) {
        s16 index = input->index_008;
        if (input->entry_01c->count_004 <= index) {
            index = input->entry_01c->count_004 - 1;
        }
        render_texture_bind_current_list(index);

        {
            f32 tex_coord = lbl_8034A6EC;
            f32 base_coord = lbl_8034A6E4;
            matrix[3].x = x;
            matrix[2].x = x;
            x *= lbl_8034A6E0;
            matrix[2].y = y;
            matrix[0].y = y;
            y *= lbl_8034A6E0;
            matrix[2].t = base_coord;
            matrix[0].t = base_coord;
            matrix[1].s = base_coord;
            matrix[0].s = base_coord;
            matrix[3].t = tex_coord;
            matrix[1].t = tex_coord;
            matrix[3].s = tex_coord;
            matrix[2].s = tex_coord;
            matrix[1].z = base_coord;
            matrix[3].z = base_coord;
            matrix[2].z = base_coord;
            matrix[0].z = base_coord;
            matrix[1].x = x;
            matrix[0].x = x;
            matrix[1].y = y;
            matrix[3].y = y;
            matrix[3].color = color.word;
            matrix[2].color = color.word;
            matrix[1].color = color.word;
            matrix[0].color = color.word;
        }
        primitive_textured_strip_3d(matrix, 4, 1);
    }
}
