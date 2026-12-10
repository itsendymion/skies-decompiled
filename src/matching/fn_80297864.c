typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80297864Item {
    u8 pad_00[0x0C];
    u8 *data_0C;
} Fn80297864Item;

typedef struct Fn80297864Entry {
    u8 pad_00[8];
    Fn80297864Item *item_08;
} Fn80297864Entry;

typedef struct Fn80297864List {
    Fn80297864Entry *entries_00;
} Fn80297864List;

typedef struct Fn80297864State {
    u8 pad_00[0x44];
    Fn80297864List *list_44;
} Fn80297864State;

extern Fn80297864State render_state_current;
extern s32 texture_cache_error[];

extern void render_texture_clear_error(Fn80297864Entry *entry);
extern s32 render_texture_copy_out(void *arg, u8 *data);

s32 render_texture_copy_image_out(s32 index, void *arg)
{
    Fn80297864Entry *entry;
    Fn80297864Item *item;
    s32 result;

    entry = &render_state_current.list_44->entries_00[index];
    item = entry->item_08;
    render_texture_clear_error(entry);
    result = render_texture_copy_out(arg, item->data_0C + 4) ? -1 : 1;
    if (result < 0) {
        texture_cache_error[0] = index;
    }
    return result;
}
