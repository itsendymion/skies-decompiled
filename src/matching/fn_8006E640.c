typedef signed short s16;
typedef unsigned char u8;

typedef struct ResourceBlock ResourceBlock;
typedef struct ResourceEntry ResourceEntry;

extern void battle_archive_load_entry_model(ResourceEntry *entry, int mode);

int battle_archive_load_next_few(ResourceBlock *block, ResourceEntry **cursor,
                s16 *entry_count, s16 remaining)
{
    ResourceEntry *entry;

    if (*entry_count == 0) {
        entry = (ResourceEntry *)((u8 *)block + 8);
    } else {
        entry = *cursor;
    }

    goto check_remaining;

process_entry:
    if (*(s16 *)((u8 *)block + 4) <= *entry_count) {
        return 0;
    }

    *(void **)((u8 *)entry + 4) =
        (void *)(*(unsigned int *)((u8 *)entry + 4) +
                 (unsigned int)block);
    battle_archive_load_entry_model(entry, 0);

    (*entry_count)++;
    remaining--;
    entry = (ResourceEntry *)((u8 *)entry + 0x10);

check_remaining:
    if (remaining != 0) {
        goto process_entry;
    }

    *cursor = entry;
    return 1;
}
