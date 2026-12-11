typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActionLookupAmountDoubledState {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} BattleActionLookupAmountDoubledState;

typedef struct BattleActionLookupAmountDoubledObject {
    unsigned char pad_00[0x24];
    BattleActionLookupAmountDoubledState *state;
} BattleActionLookupAmountDoubledObject;

typedef struct BattleActionLookupAmountDoubledSource {
    unsigned char pad_00[0x1C];
    u32 flags;
} BattleActionLookupAmountDoubledSource;

extern BattleActionLookupAmountDoubledObject *battle_piece_tasks[];
extern BattleActionLookupAmountDoubledSource *battle_members[];

extern int battle_party_slot_record_value_1c(s16 value);

void battle_action_lookup_amount_doubled(s16 lookup, s16 index, int unused2, s8 value)
{
    u32 flags;

    battle_piece_tasks[index]->state->position = 0;
    flags = battle_members[index]->flags;

    if ((flags & 0x6100) || (flags & 0x1000)) {
        battle_piece_tasks[index]->state->value = -1;
    } else {
        battle_piece_tasks[index]->state->position =
            (s16)battle_party_slot_record_value_1c(lookup) << 1;
        battle_piece_tasks[index]->state->value = value;
    }
    (void)unused2;
}
