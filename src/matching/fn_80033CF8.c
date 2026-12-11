typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawRecordQuadCarrier {
    f32 *vertices;
    u32 *colors;
    u16 *uv;
    int count;
} BattleDrawRecordQuadCarrier;

extern void *arena_allocate_counted_flagged_list0(u32 size, int kind);
extern void arena_free_list0_clone(void *allocation);
extern int render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_pop(void);
extern void battle_effect_state_update_colours(BattleDrawRecordQuadCarrier *carrier, u8 *source, f32 half_x, f32 half_z, u8 mode);
extern void battle_draw_source_quad(void *texture, int index, BattleDrawRecordQuadCarrier *carrier, int textured);

void battle_draw_record_quad(u8 *source)
{
    int textured = 0;
    BattleDrawRecordQuadCarrier *carrier;
    f32 half_x;
    f32 half_z;

    if (*(void **)(source + 0x4C) != 0) {
        textured = 1;
    }
    carrier = arena_allocate_counted_flagged_list0(sizeof(BattleDrawRecordQuadCarrier), 1);
    carrier->vertices = arena_allocate_counted_flagged_list0(48, 1);
    carrier->colors = arena_allocate_counted_flagged_list0(16, 1);
    carrier->uv = arena_allocate_counted_flagged_list0(16, 1);
    carrier->count = 4;
    half_x = *(f32 *)(source + 0x28) / 2.0f;
    half_z = *(f32 *)(source + 0x2C) / 2.0f;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    switch (*source) {
    case 2:
        battle_effect_state_update_colours(carrier, source, half_x, half_z, 2);
        battle_draw_source_quad(*(void **)(source + 0x4C), *(s16 *)(source + 0x34), carrier, textured);
    case 0:
        battle_effect_state_update_colours(carrier, source, half_x, half_z, 0);
        battle_draw_source_quad(*(void **)(source + 0x4C), *(s16 *)(source + 0x34), carrier, textured);
        break;
    case 1:
        battle_effect_state_update_colours(carrier, source, half_x, half_z, 1);
        battle_draw_source_quad(*(void **)(source + 0x4C), *(s16 *)(source + 0x34), carrier, textured);
        break;
    }
    render_matrix_pop();

    arena_free_list0_clone(carrier->vertices);
    arena_free_list0_clone(carrier->colors);
    arena_free_list0_clone(carrier->uv);
    arena_free_list0_clone(carrier);
}
