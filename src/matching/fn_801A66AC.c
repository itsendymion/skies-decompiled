typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn801A66ACVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Fn801A66ACVertex;

typedef struct Fn801A66ACTriangle {
    Fn801A66ACVertex vertices[3];
} Fn801A66ACTriangle;

typedef struct Fn801A66ACInner {
    u8 pad_00[0x44];
    u32 ticks_44;
} Fn801A66ACInner;

typedef struct Fn801A66ACPosition {
    f32 field_00;
    f32 x_04;
    f32 y_08;
} Fn801A66ACPosition;

typedef struct Fn801A66ACObject {
    u8 pad_00[0x24];
    Fn801A66ACInner *inner_24;
    Fn801A66ACPosition *position_28;
} Fn801A66ACObject;

extern const Fn801A66ACTriangle lbl_802B68DC;
extern const f32 lbl_8034B7A0;
extern const f32 lbl_8034B710;
extern const f32 lbl_8034B7A4;
extern const f32 lbl_8034B7A8;
extern const f32 lbl_8034B7AC;

extern f32 screen_depth_map_range(f32 depth);
extern void primitive_coloured_strip_2d(Fn801A66ACVertex *vertices, u32 count, u32 mode);

void save_display_draw_blinking_cursor(Fn801A66ACObject *object)
{
    Fn801A66ACTriangle triangle = lbl_802B68DC;

    if (object != 0) {
        if ((++object->inner_24->ticks_44 & 8) == 0) {
            u32 i;
            Fn801A66ACVertex *vertex;
            f32 sum;

            vertex = triangle.vertices;
            for (i = 0; i < 3; i++, vertex++) {
                sum = lbl_8034B7A0 + (lbl_8034B710 + vertex->x);
                vertex->x = sum + object->position_28->x_04;
                sum = lbl_8034B7A4 + (lbl_8034B7A8 + vertex->y);
                vertex->y = sum + object->position_28->y_08;
                vertex->z = screen_depth_map_range(lbl_8034B7AC);
            }
            primitive_coloured_strip_2d(triangle.vertices, 3, 0);
        }
    }
}
