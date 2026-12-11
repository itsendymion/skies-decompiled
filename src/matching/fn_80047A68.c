typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleFragmentsDrawEntry {
    f32 *positions_00;
    u32 *colors_04;
    s16 *texcoords_08;
    u32 count_0C;
    s32 index_10;
    u8 pad_14[4];
    f32 x_18;
    f32 y_1C;
    f32 z_20;
    u8 pad_24[0x0C];
    f32 rotate_x_30;
    f32 rotate_y_34;
    f32 rotate_z_38;
} BattleFragmentsDrawEntry;

typedef struct BattleFragmentsDrawContainer {
    u32 count_00;
    BattleFragmentsDrawEntry *entries_04;
} BattleFragmentsDrawContainer;

typedef struct BattleFragmentsDrawVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleFragmentsDrawVertex;

typedef struct BattleFragmentsDrawTexturedVertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} BattleFragmentsDrawTexturedVertex;

extern const f32 lbl_8034869C;
extern const f32 lbl_803486A4;
extern const f32 lbl_803486C4;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void *arena_allocate_tracked(s32 size);
extern void effect_draw_textured_strip(void *resource, s32 index, BattleFragmentsDrawTexturedVertex *records, s32 count,
                        s32 mode, s32 flags);
extern void effect_draw_coloured_strip(BattleFragmentsDrawVertex *records, s32 count, s32 mode, s32 flags);
extern void arena_free_list0_clone(void *resource);
extern void render_matrix_pop(void);

void battle_fragments_draw(f32 alpha, BattleFragmentsDrawContainer *container)
{
    BattleFragmentsDrawEntry *entry;
    void *buffer;
    f32 scaled;
    u32 i;
    s8 k;
    u8 value;
    u32 j;
    f32 *positions;
    u32 *colors;
    s16 *texcoords;
    BattleFragmentsDrawTexturedVertex *textured;
    BattleFragmentsDrawVertex *vertex;

    if (container->entries_04 == 0) {
        return;
    }
    entry = container->entries_04;
    scaled = lbl_803486A4 * (lbl_8034869C + alpha);
    for (i = 0; i < container->count_00; entry++, i++) {
        if (entry->count_0C == 0) {
            continue;
        }
        value = (u8)scaled;
        for (k = 0; (u32)k < entry->count_0C; k++) {
            ((u8 *)entry->colors_04)[k * 4] = value;
        }
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, entry->x_18, entry->y_1C, entry->z_20);
        render_matrix_rotate_zyx(0, (s32)entry->rotate_x_30, (s32)entry->rotate_y_34, (s32)entry->rotate_z_38);
        if (entry->texcoords_08 != 0) {
            buffer = arena_allocate_tracked(entry->count_0C * 0x18);
            positions = entry->positions_00;
            colors = entry->colors_04;
            texcoords = entry->texcoords_08;
            textured = buffer;
            for (j = 0; j < entry->count_0C; j++) {
                textured->x = positions[0];
                textured->y = positions[1];
                textured->z = positions[2];
                positions += 3;
                textured->u = lbl_803486C4 * (f32)texcoords[0];
                textured->v = lbl_803486C4 * (f32)texcoords[1];
                texcoords += 2;
                textured->color = *colors++;
                textured++;
            }
            effect_draw_textured_strip(0, entry->index_10, buffer, entry->count_0C, 1, 0);
            arena_free_list0_clone(buffer);
        } else {
            buffer = arena_allocate_tracked(entry->count_0C << 4);
            positions = entry->positions_00;
            colors = entry->colors_04;
            vertex = buffer;
            for (j = 0; j < entry->count_0C; j++) {
                vertex->x = positions[0];
                vertex->y = positions[1];
                vertex->z = positions[2];
                positions += 3;
                vertex->color = *colors++;
                vertex++;
            }
            effect_draw_coloured_strip(buffer, entry->count_0C, 1, 0);
            arena_free_list0_clone(buffer);
        }
        render_matrix_pop();
    }
}
