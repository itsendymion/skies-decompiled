typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80298ED0Item {
    u8 pad_00[0x0C];
    u8 *data_0C;
} Fn80298ED0Item;

typedef struct Fn80298ED0Entry {
    u8 pad_00[8];
    Fn80298ED0Item *item_08;
} Fn80298ED0Entry;

typedef struct Fn80298ED0List {
    Fn80298ED0Entry *entries_00;
    u32 count_04;
} Fn80298ED0List;

typedef struct Fn80298ED0State {
    u8 pad_00[0x44];
    Fn80298ED0List *list_44;
    s32 current_48;
    s32 previous_4C;
} Fn80298ED0State;

typedef struct Fn80298ED0Record {
    u8 pad_00[0x20];
    u8 *target_20;
} Fn80298ED0Record;

extern Fn80298ED0State render_state_current;
extern Fn80298ED0Record texture_cache_regions[8];

extern void fn_80250744(Fn80298ED0Record *record);

s32 render_texture_invalidate_entry(u32 index)
{
    Fn80298ED0List *list;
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
