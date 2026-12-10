typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8010A278Ref {
    u32 first_00;
    u32 second_04;
} Fn8010A278Ref;

typedef struct Fn8010A278Source {
    u32 first_00;
    s32 owner_04;
} Fn8010A278Source;

typedef struct Fn8010A278Entry {
    u32 handle_00;
    u32 id_04;
    u8 pad_08[8];
    Fn8010A278Source *source_10;
    u8 pad_14[4];
    Fn8010A278Ref *target_18;
    u8 pad_1C[8];
    char name_24[0x14];
    u32 field_38;
    u8 pad_3C[0x2C];
} Fn8010A278Entry;

typedef struct Fn8010A278Table {
    s32 count_00;
    Fn8010A278Entry *entries_04;
} Fn8010A278Table;

typedef struct Fn8010A278Item {
    u32 parent_00;
    Fn8010A278Entry *entry_04;
    u32 object_08;
} Fn8010A278Item;

extern u32 task_layer5;
extern u32 window_task_layer;
extern u32 task_layer3;

extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *resource);
extern void field_index_store(Fn8010A278Entry *entry);
extern u32 route_script_spawn_new(u32 kind, u32 parent, Fn8010A278Table *table);
extern s32 fn_8025EF48(const char *left, const char *right, u32 count);

static inline Fn8010A278Item *fn_8010A278_find(Fn8010A278Item *item, s32 count, u32 key)
{
    while (count-- > 0) {
        if (key == (u16)item->entry_04->id_04) {
            return item;
        }
        item++;
    }
    return 0;
}

void field_data_spawn_objects(Fn8010A278Table *table)
{
    Fn8010A278Item *list;
    Fn8010A278Item *item;
    Fn8010A278Entry *entry;
    s32 count;
    s32 i;
    s32 resolved;
    s32 matched;
    s32 n;
    Fn8010A278Item *match;
    Fn8010A278Ref *target;
    Fn8010A278Source *source;
    s32 handled;

    count = table->count_00;
    list = arena_allocate_tracked(count * 12);
    if (list == 0) {
        return;
    }
    entry = table->entries_04;
    item = list;
    matched = 0;
    resolved = 0;
    for (i = 0; i < count; entry++, i++) {
        entry->field_38 = 0;
        entry->id_04 = (u16)entry->id_04;
        field_index_store(entry);
        target = entry->target_18;
        handled = 0;
        source = entry->source_10;
        if (target->first_00 != 0 && source->first_00 != 0 && target->second_04 != 0) {
            item->parent_00 = 0;
            item->entry_04 = entry;
            if (source->owner_04 == -1 || source->owner_04 == entry->id_04) {
                item->object_08 = route_script_spawn_new(task_layer3, i, table);
                resolved++;
            } else {
                item->object_08 = 0;
            }
            handled = 1;
            item++;
            matched++;
        }
        if (handled == 0) {
            if (fn_8025EF48(entry->name_24, "sb_", 3) == 0) {
                if (fn_8025EF48(entry->name_24, "sb_ship", 7) == 0 || fn_8025EF48(entry->name_24, "sb_enemy", 8) == 0) {
                    route_script_spawn_new(window_task_layer, i, table);
                } else if (fn_8025EF48(entry->name_24, "sb_geff", 7) == 0) {
                    route_script_spawn_new(task_layer3, i, table);
                } else {
                    route_script_spawn_new(task_layer3, i, table);
                }
            } else if (entry->id_04 >= 0xC3B4 && entry->id_04 <= 0xC737) {
                route_script_spawn_new(task_layer5, i, table);
            } else {
                route_script_spawn_new(window_task_layer, i, table);
            }
        }
    }
    if (matched != resolved) {
        do {
        for (item = list, n = matched; n > 0; item++, n--) {
            entry = item->entry_04;
            source = entry->source_10;
            if (item->object_08 == 0) {
                match = fn_8010A278_find(list, matched, (u16)source->owner_04);
                if (match != 0) {
                    if (match->object_08 != 0) {
                        item->parent_00 = match->object_08;
                        item->object_08 = route_script_spawn_new(match->object_08, entry->handle_00, table);
                        resolved++;
                    }
                } else {
                    item->object_08 = route_script_spawn_new(task_layer3, entry->handle_00, table);
                    resolved++;
                }
            }
        }
        } while (resolved != matched);
    }
    arena_free_list0_clone(list);
}
