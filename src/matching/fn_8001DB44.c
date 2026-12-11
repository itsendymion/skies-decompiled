typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterPartnerPropertyState {
    s8 selector;
    char pad_01[3];
    s8 query;
    char pad_05[1];
    s16 mode;
    char pad_08[0xE8];
    u32 flags_f0;
} BattleCharacterPartnerPropertyState;

typedef struct BattleCharacterPartnerPropertyInner {
    char pad_00[0x4C];
    BattleCharacterPartnerPropertyState *state;
} BattleCharacterPartnerPropertyInner;

typedef struct BattleCharacterPartnerPropertyObject {
    char pad_00[0x24];
    BattleCharacterPartnerPropertyInner *inner;
} BattleCharacterPartnerPropertyObject;

extern BattleCharacterPartnerPropertyObject *battle_character_tasks[14];

static inline BattleCharacterPartnerPropertyObject *find_object(s8 selector)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterPartnerPropertyObject *candidate = battle_character_tasks[index];

        if (candidate != 0 && candidate->inner->state->selector == selector) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

int battle_character_partner_property(BattleCharacterPartnerPropertyObject *object, s8 mode)
{
    BattleCharacterPartnerPropertyObject *selected;
    BattleCharacterPartnerPropertyState *state;
    s8 query = object->inner->state->query;

    selected = find_object(query);
    selected = selected != 0 ? selected : find_object(0);
    state = selected->inner->state;

    switch (mode) {
    case 0:
        if (state->mode == 11 || state->mode == 32) {
            return 1;
        }
        break;
    case 1:
        if ((state->flags_f0 & 0x400000) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
