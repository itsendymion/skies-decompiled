typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct PartyMember {
    u8 pad_00[0x16];
    s16 level_16;
    u8 pad_18[0x0C];
    s32 exp_24;
    u8 pad_28[0x04];
    u8 learned_2C[8];
    u8 pad_34[0x10];
    s32 values_44[6];
} PartyMember;

extern PartyMember game_progress[];
extern u8 *growth_tables;

extern s32 party_member_set_experience(s32 member, s32 exp);
extern void party_member_set_magic_experience(s32 member, s32 index, s32 value);

/* Same-TU copy of party_member_learn_super_moves, which retail auto-inlines here. */
static inline void relearn(s32 selector)
{
    s8 index;
    PartyMember *record;
    s8 *state;

    state = (s8 *)(growth_tables + 0xB40);
    record = &game_progress[selector];
    index = 0x24;
    do {
        s8 state_selector = state[0];
        s8 threshold = state[1];
        state += 2;

        if (state_selector == selector && threshold <= record->level_16) {
            record->learned_2C[index / 8] |= 1 << (index % 8);
        }
        index++;
    } while (index < 0x3C);
}

static inline s32 get_exp(PartyMember *member)
{
    return member->exp_24;
}

static inline s32 get_value(PartyMember *member, s32 index)
{
    return member->values_44[index];
}

void party_member_rebuild_growth(s32 slot)
{
    s32 exp;
    s32 value;
    s32 i;
    PartyMember *member;

    member = &game_progress[slot];
    exp = get_exp(member);
    member->exp_24 = 0;
    party_member_set_experience(slot, 0);
    party_member_set_experience(slot, exp);
    for (i = 0; i < 6; i++) {
        value = get_value(member, i);
        game_progress[slot].values_44[i] = 0;
        party_member_set_magic_experience(slot, i, 0);
        party_member_set_magic_experience(slot, i, value);
    }
    relearn(slot);
}
