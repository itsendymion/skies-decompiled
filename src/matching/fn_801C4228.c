typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct Vec2f801C4228 {
    f32 x;
    f32 y;
} Vec2f801C4228;

typedef struct Fn801C4228Entry {
    u16 kind_00;
    u16 mode_02;
    f32 x_04;
    f32 y_08;
    f32 z_0C;
    u16 slot_10;
    u16 flags_12;
} Fn801C4228Entry;

typedef struct Fn801C4228Table {
    char pad_00[0x14];
    void *handles_14[1];
} Fn801C4228Table;

extern Fn801C4228Table lbl_803082D0;

extern void *sprite_file_find_group(void *handle, s32 mode);
extern s32 menu_sprites_draw_list_state(void *list, void *resource, u16 flags, f32 x, f32 y, f32 z, f32 rgb, f32 alpha);

void menu_sprites_draw_placed_list(void **owners, Fn801C4228Entry *entries, s32 unused, f32 dx, f32 dy, f32 dz, Vec2f801C4228 *offset, u16 index)
{
    Fn801C4228Entry *entry = &entries[index];
    void *handle;

    handle = sprite_file_find_group(lbl_803082D0.handles_14[entry->kind_00], entry->mode_02);
    menu_sprites_draw_list_state(handle, owners[entry->slot_10], (u16)entry->flags_12, offset->x + entry->x_04,
                offset->y + entry->y_08, entry->z_0C + dx, dy, dz);
}
