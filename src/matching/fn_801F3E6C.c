typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x12];
    s16 value12;
    s16 value14;
    s16 value16;
    char pad18[0x80];
} PartyAddMemberWithDefaultsEntry;

typedef struct {
    char pad0[0x10];
    s16 value10;
    s16 value12;
    s16 value14;
    char pad16[0x46];
} PartyAddMemberWithDefaultsRecord;

extern u32 event_flag_bits[];
extern u8 game_progress[];
extern u8 character_records[];

extern void inventory_add_category0(s16 value);
extern void inventory_add_category1(s16 value);
extern void inventory_add_category2(s16 value);
extern void inventory_take_category0(s16 value);
extern void inventory_take_category1(s16 value);
extern void inventory_take_category2(s16 value);
extern s32 party_insert_member(s32 value);

s32 party_add_member_with_defaults(s32 value) {
    u32 *bitset;
    u32 bit;
    u32 mask;
    PartyAddMemberWithDefaultsRecord *record;
    PartyAddMemberWithDefaultsEntry *entry;

    bitset = event_flag_bits;

    bit = (u32)(value + 0x408);
    mask = 1U << (bit & 0x1F);
    bitset[bit >> 5] |= mask;

    bit = (u32)(value + 0x402);
    mask = 1U << (bit & 0x1F);
    bitset[bit >> 5] |= mask;

    record = (PartyAddMemberWithDefaultsRecord *)(game_progress + value * 0x5C);
    entry = (PartyAddMemberWithDefaultsEntry *)(character_records + value * 0x98);

    inventory_add_category0(entry->value12);
    record->value10 = entry->value12;
    inventory_add_category1(entry->value14);
    record->value12 = entry->value14;
    inventory_add_category2(entry->value16);
    record->value14 = entry->value16;

    if (party_insert_member(value) != 0) {
        if (value == 2) {
            game_progress[0xB50] |= 4;
        }
        return 1;
    }

    inventory_take_category0(entry->value12);
    inventory_take_category1(entry->value14);
    inventory_take_category2(entry->value16);
    return 0;
}
