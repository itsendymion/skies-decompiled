typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct MenuSpritesDrawPlacedListVec2f {
    f32 x;
    f32 y;
} MenuSpritesDrawPlacedListVec2f;

typedef struct MenuSpritesDrawPlacedListEntry {
    u16 kind_00;
    u16 mode_02;
    f32 x_04;
    f32 y_08;
    f32 z_0C;
    u16 slot_10;
    u16 flags_12;
} MenuSpritesDrawPlacedListEntry;

typedef struct MenuSpritesDrawPlacedListTable {
    char pad_00[0x14];
    void *handles_14[1];
} MenuSpritesDrawPlacedListTable;

extern MenuSpritesDrawPlacedListTable menu_resource_root;

extern void *sprite_file_find_group(void *handle, s32 mode);
extern s32 menu_sprites_draw_list_state(void *list, void *resource, u16 flags, f32 x, f32 y, f32 z, f32 rgb, f32 alpha);

void menu_sprites_draw_placed_list(void **owners, MenuSpritesDrawPlacedListEntry *entries, s32 unused, f32 dx, f32 dy, f32 dz, MenuSpritesDrawPlacedListVec2f *offset, u16 index)
{
    MenuSpritesDrawPlacedListEntry *entry = &entries[index];
    void *handle;

    handle = sprite_file_find_group(menu_resource_root.handles_14[entry->kind_00], entry->mode_02);
    menu_sprites_draw_list_state(handle, owners[entry->slot_10], (u16)entry->flags_12, offset->x + entry->x_04,
                offset->y + entry->y_08, entry->z_0C + dx, dy, dz);
}
