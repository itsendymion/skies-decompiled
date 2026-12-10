typedef int s32;

extern s32 growth_tables_load(void);
extern void sprite_ring_allocate(void);

void chunk_draw_make_ring(void) {
    growth_tables_load();
    sprite_ring_allocate();
}
