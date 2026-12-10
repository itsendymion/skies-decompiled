typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80035518Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80035518Vec3;

typedef struct Fn80035518Source {
    Fn80035518Vec3 *positions_00;
    u32 *colors_04;
    s16 *texcoords_08;
} Fn80035518Source;

typedef struct Fn80035518Record {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Fn80035518Record;

typedef struct Fn80035518Point {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Fn80035518Point;

extern const f32 lbl_80348578;
extern s32 render_submit_flags;

extern void effect_draw_coloured_strip(Fn80035518Point *points, s32 count, s32 flag, s32 flags);
extern void effect_draw_textured_strip(void *resource, s16 index, Fn80035518Record *records, s32 count, s32 flag,
                        s32 flags);

static inline void set_record(Fn80035518Record *record, Fn80035518Source *source, s32 slot)
{
    s32 texcoord = slot * 2;

    record->x = source->positions_00[slot].x;
    record->y = source->positions_00[slot].y;
    record->z = source->positions_00[slot].z;
    record->u = lbl_80348578 * (f32)source->texcoords_08[texcoord];
    record->v = lbl_80348578 * (f32)source->texcoords_08[texcoord + 1];
    record->color = source->colors_04[slot];
}

void battle_draw_source_quad(void *resource, s16 index, Fn80035518Source *source, s32 textured)
{
    s32 indices[4] = { 0, 3, 1, 2 };
    Fn80035518Point points[4];
    Fn80035518Record records[4];
    s32 i;

    if (textured != 0) {
        Fn80035518Record *record = records;

        for (i = 0; i < 4; i++) {
            set_record(record, source, indices[i]);
            record++;
        }
        effect_draw_textured_strip(resource, index, records, 4, 1, render_submit_flags);
    } else {
        for (i = 0; i < 4; i++) {
            Fn80035518Point *point = &points[i];
            s32 slot = indices[i];

            point->x = source->positions_00[slot].x;
            point->y = source->positions_00[slot].y;
            point->z = source->positions_00[slot].z;
            point->color = source->colors_04[slot];
        }
        effect_draw_coloured_strip(points, 4, 1, render_submit_flags);
    }
}
