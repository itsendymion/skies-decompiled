typedef unsigned int u32;

typedef struct Fn80078610Record {
    char pad_00[0x1C];
    u32 flags_1C;
} Fn80078610Record;

extern Fn80078610Record* battle_members[];

/* Returns 1 when battle slot `index` is in 0..11, has a record in
   battle_members and has neither flag 0x2000 nor 0x100 set in flags_1C. */
int battle_slot_is_able(signed char index) {
    Fn80078610Record* record;

    if (index >= 0 && index <= 0xB) {
        record = battle_members[index];
        if (record != 0 && (record->flags_1C & 0x2100) == 0) {
            return 1;
        }
    }

    return 0;
}
