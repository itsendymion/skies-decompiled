typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RenderTextureInvalidateEntryItem {
    u8 pad_00[0x0C];
    u8 *data_0C;
} RenderTextureInvalidateEntryItem;

typedef struct RenderTextureInvalidateEntryEntry {
    u8 pad_00[8];
    RenderTextureInvalidateEntryItem *item_08;
} RenderTextureInvalidateEntryEntry;

typedef struct RenderTextureInvalidateEntryList {
    RenderTextureInvalidateEntryEntry *entries_00;
    u32 count_04;
} RenderTextureInvalidateEntryList;

typedef struct RenderTextureInvalidateEntryState {
    u8 pad_00[0x44];
    RenderTextureInvalidateEntryList *list_44;
    s32 current_48;
    s32 previous_4C;
} RenderTextureInvalidateEntryState;

typedef struct RenderTextureInvalidateEntryRecord {
    u8 pad_00[0x20];
    u8 *target_20;
} RenderTextureInvalidateEntryRecord;

extern RenderTextureInvalidateEntryState render_state_current;
extern RenderTextureInvalidateEntryRecord texture_cache_regions[8];

extern void fn_80250744(RenderTextureInvalidateEntryRecord *record);

s32 render_texture_invalidate_entry(u32 index)
{
    RenderTextureInvalidateEntryList *list;
    u8 *target;
    s32 k;

    list = render_state_current.list_44;
    if (list->count_04 <= index) {
        return -1;
    }
    target = list->entries_00[index].item_08->data_0C + 0x24;
    for (k = 0; k < 8; k++) {
        if (texture_cache_regions[k].target_20 == target) {
            break;
        }
    }
    for (k = 0; k < 8; k++) {
        fn_80250744(&texture_cache_regions[k]);
    }
    render_state_current.current_48 = -1;
    render_state_current.previous_4C = -1;
    return 0;
}
