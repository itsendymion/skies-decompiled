typedef unsigned int u32;

typedef struct Fn8008AD6CRecord {
    char pad[0x10];
    u32 flags;
} Fn8008AD6CRecord;

extern Fn8008AD6CRecord* battle_members[];

/* AI condition (ai_tests[53]): test-and-clear pending bit 0x2000
 * in the acting slot's +0x10 word; returns 1 if it was set.
 */
int battle_ai_take_pending_2000(int index) {
    Fn8008AD6CRecord* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x2000) {
        record->flags = flags & ~0x2000u;
        return 1;
    }

    return 0;
}
