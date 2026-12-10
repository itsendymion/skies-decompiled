typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801C4308Context {
    u32 a;
    u32 b;
    u32 flags;
    u8 unknown[0x10];
    u32 mode;
    u32 operation;
    u32 other;
} Fn801C4308Context;

typedef struct Fn801C4308Item {
    u16 table_00;
    u16 index_02;
    f32 x_04;
    f32 y_08;
    f32 z_0C;
    u16 slot_10;
    u16 kind_12;
} Fn801C4308Item;

typedef struct Fn801C4308Origin {
    f32 x;
    f32 y;
} Fn801C4308Origin;

typedef struct Fn801C4308Root {
    u8 pad_00[0x14];
    void *tables_14[1];
} Fn801C4308Root;

extern Fn801C4308Root lbl_803082D0;

extern void draw_context_init_default(Fn801C4308Context *context);
extern void draw_context_push(Fn801C4308Context *context);
extern void draw_context_pop(int mode);
extern void draw_context_reapply_full(void);
extern u32 sprite_file_find_group(void *table, int index);
/* menu_sprites_draw_models_at is not yet sourced; its parameter list is read off this call site
 * (r3 text handle, r4 entry, r5 kind, f1..f5 position and scales). */
extern s32 menu_sprites_draw_models_at(u32 text, void *entry, u16 kind, f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y);

s32 menu_sprites_draw_run(void **entries, Fn801C4308Item *items, s32 count, Fn801C4308Origin *origin, f32 z, f32 scale_x, f32 scale_y)
{
    Fn801C4308Context context;
    u32 i;
    s32 total;
    u32 text;
    f32 depth;
    void *entry;
    u16 kind;

    total = 0;
    draw_context_init_default(&context);
    draw_context_push(&context);
    items += count;
    for (i = 0; i < (u32)count; i++) {
        items--;
        text = sprite_file_find_group(lbl_803082D0.tables_14[items->table_00], items->index_02);
        depth = items->z_0C + z;
        kind = items->kind_12;
        entry = entries[items->slot_10];
        total += menu_sprites_draw_models_at(text, entry, kind, origin->x + items->x_04, origin->y + items->y_08, depth, scale_x, scale_y);
    }
    draw_context_pop(0);
    draw_context_reapply_full();
    return total;
}
