typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Entry {
    s16 id;
    s16 kind;
    u32 reserved;
    s32 size;
    union {
        void *pointer;
        u32 offset;
    } payload;
} Entry;

typedef struct Cache {
    u8 pad[0x100];
    void *pending;
    u32 reserved;
    Entry *entries[12];
    s32 keys[12];
} Cache;

extern Cache battle_state;
extern u8 battle_parse_save_command_name(char *name, s32 *key);
extern void *battle_record_table_find_named_payload(char *name);
extern void *arena_allocate_tracked(u32 size);
extern void arena_free_list0_clone(void *value);
extern s32 battle_command_allocate_payload(Entry *entry);
extern s32 battle_command_allocate_payload_second(Entry *entry);
extern void *memcpy(void *, const void *, u32);

void battle_resource_load_character_table(char *name, Entry **output)
{
    s32 key;
    Entry header;
    s16 i;
    Entry *entries;
    s16 count;
    Entry *src;
    Entry *dst;
    Entry *old;
    Entry *table;
    Entry *cursor;
    Entry *file;
    void *data;
    s32 copied;

    battle_parse_save_command_name(name, &key);
    for (i = 0; i < 12; ++i) {
        if (battle_state.keys[i] == key) {
            Entry *list = *output;
            Entry *cached = battle_state.entries[i];

            *cached = *list;
            if (list) {
                cursor = list;
                for (;;) {
                    s16 id = cursor->id;
                    s16 kind = cursor->kind;

                    if (id < 0) {
                        break;
                    }
                    if (kind != 1) {
                        arena_free_list0_clone(cursor->payload.pointer);
                        cursor->payload.pointer = 0;
                    }
                    ++cursor;
                }
            }
            arena_free_list0_clone(list);
            *output = cached;
            return;
        }
    }

    old = *output;
    if (battle_state.pending) {
        file = battle_state.pending;
        battle_state.pending = 0;
    } else {
        file = battle_record_table_find_named_payload(name);
    }
    data = file;
    memcpy(&header, file, 16);
    table = file + 1;

    {
        s16 scanned = 0;
        Entry *entry = table;

        for (;;) {
            if (entry->id < 0) {
                count = scanned + 1;
                break;
            }
            entry++;
            scanned++;
        }
    }

    entries = arena_allocate_tracked((count + 1) * 16);
    *entries = *old;
    if (old) {
        cursor = old;
        for (;;) {
            s16 id = cursor->id;
            s16 kind = cursor->kind;

            if (id < 0) {
                break;
            }
            if (kind != 1) {
                arena_free_list0_clone(cursor->payload.pointer);
                cursor->payload.pointer = 0;
            }
            ++cursor;
        }
    }
    arena_free_list0_clone(old);

    src = table;
    dst = entries;
    for (i = 0; i < count; i++) {
        dst[1] = *src;
        copied = battle_command_allocate_payload(&entries[i + 1]);
        if (copied == 0) {
            copied = battle_command_allocate_payload_second(&entries[i + 1]);
        }
        if (copied != 0) {
            memcpy(dst[1].payload.pointer, (u8 *)table + src->payload.offset, dst[1].size);
        }
        src++;
        dst++;
    }
    *output = entries;
    arena_free_list0_clone(data);
}
