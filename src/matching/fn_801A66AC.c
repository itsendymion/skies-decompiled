typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayDrawBlinkingCursorVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} SaveDisplayDrawBlinkingCursorVertex;

typedef struct SaveDisplayDrawBlinkingCursorTriangle {
    SaveDisplayDrawBlinkingCursorVertex vertices[3];
} SaveDisplayDrawBlinkingCursorTriangle;

typedef struct SaveDisplayDrawBlinkingCursorInner {
    u8 pad_00[0x44];
    u32 ticks_44;
} SaveDisplayDrawBlinkingCursorInner;

typedef struct SaveDisplayDrawBlinkingCursorPosition {
    f32 field_00;
    f32 x_04;
    f32 y_08;
} SaveDisplayDrawBlinkingCursorPosition;

typedef struct SaveDisplayDrawBlinkingCursorObject {
    u8 pad_00[0x24];
    SaveDisplayDrawBlinkingCursorInner *inner_24;
    SaveDisplayDrawBlinkingCursorPosition *position_28;
} SaveDisplayDrawBlinkingCursorObject;

extern const SaveDisplayDrawBlinkingCursorTriangle save_cursor_triangle;
extern const f32 lbl_8034B7A0;
extern const f32 lbl_8034B710;
extern const f32 lbl_8034B7A4;
extern const f32 lbl_8034B7A8;
extern const f32 lbl_8034B7AC;

extern f32 screen_depth_map_range(f32 depth);
extern void primitive_coloured_strip_2d(SaveDisplayDrawBlinkingCursorVertex *vertices, u32 count, u32 mode);

void save_display_draw_blinking_cursor(SaveDisplayDrawBlinkingCursorObject *object)
{
    SaveDisplayDrawBlinkingCursorTriangle triangle = save_cursor_triangle;

    if (object != 0) {
        if ((++object->inner_24->ticks_44 & 8) == 0) {
            u32 i;
            SaveDisplayDrawBlinkingCursorVertex *vertex;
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
