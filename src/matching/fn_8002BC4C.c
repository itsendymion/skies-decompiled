typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;

typedef struct {
    char pad0[0x1e];
    u16 field_1e;
    u16 field_20;
} BattleMemberRetireDefeatedSub;

typedef struct {
    s16 field_00;
    s16 field_02;
    u8 field_04;
    u8 field_05;
    u8 field_06;
    char pad7[5];
    s16 field_0c;
    s16 field_0e;
    char pad10[4];
    int field_14;
    char pad18[4];
    u32 flags;
    char pad20[0xe6];
    u8 field_106;
    char pad107[1];
    s16 field_108;
    char pad10a[6];
    BattleMemberRetireDefeatedSub* sub;
} BattleMemberRetireDefeatedRecord;

typedef struct {
    char pad0[0xc];
    s16 field_0c;
    char pad0e[0x22];
    u32 field_30;
    u32 field_34;
} BattleMemberRetireDefeatedStats;

extern BattleMemberRetireDefeatedRecord* battle_members[];
extern BattleMemberRetireDefeatedStats* party_spirit;
extern u8 acting_battle_slot;

extern void battle_record_zero_modifiers(BattleMemberRetireDefeatedRecord* record);
extern void battle_enemy_roll_drop_row(s16 index);

/*
 * Handles a battle record whose value +0x14 has reached zero: resets its
 * status and modifiers, then updates the shared counters. Slots 4 and
 * above also accumulate the record data's +0x1E/+0x20 and roll a row via
 * battle_enemy_roll_drop_row.
 */
void battle_member_retire_defeated(s16 index) {
    BattleMemberRetireDefeatedRecord* record;
    BattleMemberRetireDefeatedSub* sub;
    BattleMemberRetireDefeatedStats* stats;
    s16 current_index;

    record = battle_members[index];
    if (record->field_14 <= 0) {
        /* Keep only flag bit 3, then set 0x100. */
        record->flags &= 0x8;
        record->flags |= 0x100;
        record->field_0e = 0;
        battle_record_zero_modifiers(record);
        record->field_00 = 0;
        record->field_02 = 0;
        record->field_04 = 0;
        record->field_05 = 0;
        record->field_06 = 0;
        record->field_0c = 1;

        /* Slots 4..11; slots 0..3 take the else branch. */
        if (index >= 4) {
            stats = party_spirit;
            sub = record->sub;
            if (stats->field_0c < 0x7fff) {
                stats->field_0c++;
            }
            stats = party_spirit;
            stats->field_30 += sub->field_1e;
            stats = party_spirit;
            stats->field_34 += sub->field_20;
            battle_enemy_roll_drop_row(index);
            current_index = (s8)acting_battle_slot;
            /* Credits the acting slot; a negative index is not rejected. */
            if (current_index <= 3) {
                record = battle_members[current_index];
                if (record->field_108 < 0x7fff) {
                    record->field_108++;
                }
            }
        /* Slots 0..3: saturating byte counter. */
        } else if (record->field_106 != 0xff) {
            record->field_106++;
        }
    }
}
