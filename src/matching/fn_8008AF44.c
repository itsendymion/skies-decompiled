typedef unsigned int u32;

typedef struct Fn8008AF44Record {
    char pad[0x10];
    u32 flags;
} Fn8008AF44Record;

extern Fn8008AF44Record* battle_members[];

/* AI condition (ai_tests[41]): test-and-clear pending bit 0x100
 * in the acting slot's +0x10 word; returns 1 if it was set.
 */
int battle_ai_take_pending_100_cond41(int index) {
    Fn8008AF44Record* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x100) {
        record->flags = flags & ~0x100u;
        return 1;
    }

    return 0;
}
