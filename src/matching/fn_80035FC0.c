typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleResourceLoadTableFileEntry {
    s16 id_00;
    s16 kind_02;
    u8 pad_04[4];
    s32 size_08;
    void *payload_0C;
} BattleResourceLoadTableFileEntry;

typedef struct BattleResourceLoadTableFileHeader {
    u8 pad_00[0x0C];
    s32 size_0C;
} BattleResourceLoadTableFileHeader;

extern void *file_open_forward(const char *path);
extern s32 file_load_into_buffer_waiting(void *owner, void *buffer, s32 size);
extern void stepped_loader_release_forward(void *owner);
extern void *arena_allocate_tracked(u32 size);
extern void arena_free_list0_clone(void *value);
extern s32 battle_command_allocate_payload(BattleResourceLoadTableFileEntry *entry);
extern s32 battle_command_allocate_payload_second(BattleResourceLoadTableFileEntry *entry);
extern BattleResourceLoadTableFileEntry *battle_resource_append_table(BattleResourceLoadTableFileEntry *old, BattleResourceLoadTableFileEntry *table);
extern void *memcpy(void *, const void *, u32);

static inline BattleResourceLoadTableFileEntry *fn_80035FC0_merge(BattleResourceLoadTableFileEntry *old, BattleResourceLoadTableFileEntry *table)
{
    BattleResourceLoadTableFileEntry *cursor;
    s16 count;
    s32 found;
    BattleResourceLoadTableFileEntry *merged;
    s16 i;
    BattleResourceLoadTableFileEntry *entry;
    BattleResourceLoadTableFileEntry *slot;
    s32 n;

    n = 0;
    for (entry = table; ; entry++, n++) {
        if (entry->id_00 < 0) {
            count = n + 1;
            break;
        }
    }
    merged = arena_allocate_tracked((count + 1) * 0x10);
    merged[0] = *old;
    if (old != 0) {
        for (entry = old; ; entry++) {
            s16 kind = entry->kind_02;

            if (entry->id_00 < 0) {
                break;
            }
            if (kind != 1) {
                arena_free_list0_clone(entry->payload_0C);
                entry->payload_0C = 0;
            }
        }
    }
    arena_free_list0_clone(old);
    cursor = table;
    old = merged;
    for (i = 0; i < count; i++) {
        old[1] = *cursor;
        slot = &merged[i + 1];
        found = battle_command_allocate_payload(slot);
        if (found == 0) {
            found = battle_command_allocate_payload_second(slot);
        }
        if (found != 0) {
            memcpy(old[1].payload_0C, (u8 *)table + (u32)cursor->payload_0C, old[1].size_08);
        }
        cursor++;
        old++;
    }
    return merged;
}

void battle_resource_load_table_file(const char *path, BattleResourceLoadTableFileEntry **out, u32 flags)
{
    BattleResourceLoadTableFileEntry *table;
    BattleResourceLoadTableFileEntry *old;
    void *file;
    BattleResourceLoadTableFileHeader header;

    old = *out;
    file = file_open_forward(path);
    file_load_into_buffer_waiting(file, &header, 0x10);
    table = arena_allocate_tracked(header.size_0C);
    file_load_into_buffer_waiting(file, table, header.size_0C);
    stepped_loader_release_forward(file);
    if (flags & 1) {
        *out = fn_80035FC0_merge(old, table);
    } else {
        *out = battle_resource_append_table(old, table);
    }
    arena_free_list0_clone(table);
}
