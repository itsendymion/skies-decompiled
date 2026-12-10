typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8006EF48Member {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0xEC];
    s16 bonus_10C;
} Fn8006EF48Member;

typedef struct Fn8006EF48Stats {
    u8 pad_00[6];
    s16 value_06;
    u8 pad_08[0x70];
} Fn8006EF48Stats;

typedef struct Fn8006EF48Totals {
    u8 pad_00[6];
    s16 limit_06;
    s16 current_08;
    s16 display_0A;
} Fn8006EF48Totals;

extern Fn8006EF48Member *battle_members[];
extern s16 battle_slot_characters[];
extern Fn8006EF48Stats party_derived_stats[];
extern Fn8006EF48Totals *party_spirit;

extern int battle_slot_is_able(s8 index);

void battle_spirit_recover_end_of_round(void)
{
    s32 total;
    s32 index;
    Fn8006EF48Member *member;

    for (index = 0, total = 0; index <= 3; index++) {
        if (battle_slot_is_able((s8)index) != 0) {
            member = battle_members[index];
            if ((member->flags_1C & 0x3100) == 0) {
                total += party_derived_stats[battle_slot_characters[index]].value_06;
                total += member->bonus_10C;
            }
        }
    }
    party_spirit->current_08 += total;
    party_spirit->display_0A += total;
    if (party_spirit->current_08 > party_spirit->limit_06) {
        party_spirit->current_08 = party_spirit->limit_06;
    }
    party_spirit->display_0A = party_spirit->current_08;
}
