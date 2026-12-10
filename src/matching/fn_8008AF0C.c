typedef unsigned int u32;

typedef struct Fn8008AF0CRecord {
    char pad[0x10];
    u32 flags;
} Fn8008AF0CRecord;

extern Fn8008AF0CRecord* battle_members[];

/* AI condition (ai_tests[43]): bit 10 (0x400) of the acting slot's
 * +0x10 word, without clearing it.
 */
int battle_ai_pending_bit10(int index) {
    return (battle_members[index]->flags >> 10) & 1;
}
