typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResourceReleasePayloadsEntry {
    s16 id_00;
    s16 type_02;
    u8 pad_04[0x08];
    void *payload_0C;
} BattleResourceReleasePayloadsEntry;

extern void arena_free_list0_clone(void *payload);

/* Releases the payload of every record in a negative-id terminated table,
 * except records of type 1, and clears the released pointers. */
void battle_resource_release_payloads(BattleResourceReleasePayloadsEntry *entries)
{
    BattleResourceReleasePayloadsEntry *entry;
    s16 id;
    s16 type;

    if (entries == 0) {
        return;
    }
    /* Retail enters the walk through an out-of-line `mr r30, r3; b` block
     * placed after the loop (0x8003596C), as in battle_resource_register_id/fn_8006B774. */
    goto start;

walk:
    for (;;) {
        id = entry->id_00;
        type = entry->type_02;
        if (id < 0) {
            break;
        }
        if (type != 1) {
            arena_free_list0_clone(entry->payload_0C);
            entry->payload_0C = 0;
        }
        entry++;
    }
    return;

start:
    entry = entries;
    goto walk;
}
