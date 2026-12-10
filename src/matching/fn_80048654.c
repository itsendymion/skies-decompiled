typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec { f32 x, y, z; } Vec;
typedef struct Pair { s16 x, y; } Pair;

/* 0x3C-byte output record (stride confirmed by the accepted caller battle_fragments_fill_from_strips). */
typedef struct Polygon {
    Vec *points;      /* 0x00: three vertices, relative to center */
    s32 *colors;      /* 0x04: three 0xFFFFFFFF words */
    Pair *pairs;      /* 0x08: three halfword pairs or NULL */
    s32 count;        /* 0x0C: always 3 */
    s32 flags;        /* 0x10 */
    u32 unknown14;
    Vec center;       /* 0x18 */
    u8 unknown24[0x18];
} Polygon;

extern void arena_allocate_filled(void *arg0, int arg1, int arg2);
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *object);
extern void debug_print_compiled_out(char *fmt, ...);
extern s32 battle_ninja_copy_first_chunk_vertex(void *source, Vec *out, s16 index);
extern void render_matrix_transform_point(s32 matrix, Vec *in, Vec *out);
extern const f32 lbl_803486A0; /* 0.0f */
extern const f32 lbl_803486D4; /* 3.0f */

void battle_fragments_from_strip_list(s16 *input, Polygon *out, int *total, s16 flags, void *source) {
    s16 j;
    s16 strips;
    int has_pairs;
    int kind;
    u8 extra;
    s16 *indices;
    Pair *pairs;
    Vec vertex;
    s16 count, i, k;
    int n;
    int header;

    header = input[2];
    strips = header & 0x3fff;
    extra = header >> 14;
    kind = input[0];
    input += 3;
    has_pairs = 0;
    while (strips != 0) {
        count = *input++;
        if (count < 0) count *= -1;
        arena_allocate_filled(&indices, (int)count * 2, 0);
        arena_allocate_filled(&pairs, (int)count * 4, 0);
        for (i = 0; i < count; i++) {
            indices[i] = *input++;
            switch ((u8)kind) {
            case 0x41: case 0x42: case 0x44: case 0x45: case 0x47: case 0x48:
                has_pairs = 1;
                pairs[i].x = *input++;
                pairs[i].y = *input++;
                break;
            default: has_pairs = 0; break;
            }
            switch ((u8)kind) {
            case 0x43: case 0x44: case 0x45: input += 3; break;
            case 0x46: case 0x47: case 0x48: input += 2; break;
            }
            if (i >= 2) input += extra;
        }
        for (j = 0; j < count - 2; j++) {
            out->flags = flags;
            out->count = 3;
            out->points = arena_allocate_tracked(0x24);
            if (!out->points) debug_print_compiled_out("Memory Allocate Error(bGetModelPolygonData)");
            for (k = j, n = 0; k < j + 3; k++, n++) {
                battle_ninja_copy_first_chunk_vertex(source, &vertex, indices[k]);
                render_matrix_transform_point(0, &vertex, &out->points[n]);
            }
            out->center.x = lbl_803486A0;
            out->center.y = lbl_803486A0;
            out->center.z = lbl_803486A0;
            for (n = 0; n < 3; n++) {
                out->center.x += out->points[n].x;
                out->center.y += out->points[n].y;
                out->center.z += out->points[n].z;
            }
            out->center.x /= lbl_803486D4;
            out->center.y /= lbl_803486D4;
            out->center.z /= lbl_803486D4;
            for (n = 0; n < 3; n++) {
                out->points[n].x -= out->center.x;
                out->points[n].y -= out->center.y;
                out->points[n].z -= out->center.z;
            }
            out->colors = arena_allocate_tracked(12);
            if (!out->colors) debug_print_compiled_out("Memory Allocate Error(bGetModelPolygonData)");
            out->colors[0] = -1;
            out->colors[1] = -1;
            out->colors[2] = -1;
            if (!has_pairs) out->pairs = 0;
            else {
                out->pairs = arena_allocate_tracked(12);
                if (!out->pairs) debug_print_compiled_out("Memory Allocate Error(bGetModelPolygonData)");
                for (k = j, n = 0; k < j + 3; k++, n++) out->pairs[n] = pairs[k];
            }
            out++;
            (*total)++;
        }
        arena_free_list0_clone(indices);
        arena_free_list0_clone(pairs);
        strips--;
    }
}
