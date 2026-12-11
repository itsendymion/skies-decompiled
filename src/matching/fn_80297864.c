typedef signed int s32;
typedef unsigned char u8;

typedef struct RenderTextureCopyImageOutItem {
    u8 pad_00[0x0C];
    u8 *data_0C;
} RenderTextureCopyImageOutItem;

typedef struct RenderTextureCopyImageOutEntry {
    u8 pad_00[8];
    RenderTextureCopyImageOutItem *item_08;
} RenderTextureCopyImageOutEntry;

typedef struct RenderTextureCopyImageOutList {
    RenderTextureCopyImageOutEntry *entries_00;
} RenderTextureCopyImageOutList;

typedef struct RenderTextureCopyImageOutState {
    u8 pad_00[0x44];
    RenderTextureCopyImageOutList *list_44;
} RenderTextureCopyImageOutState;

extern RenderTextureCopyImageOutState render_state_current;
extern s32 texture_cache_error[];

extern void render_texture_clear_error(RenderTextureCopyImageOutEntry *entry);
extern s32 render_texture_copy_out(void *arg, u8 *data);

s32 render_texture_copy_image_out(s32 index, void *arg)
{
    RenderTextureCopyImageOutEntry *entry;
    RenderTextureCopyImageOutItem *item;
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
