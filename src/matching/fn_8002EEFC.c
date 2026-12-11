typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleObjectCollectRespondersInner {
    u8 kind_00;
    u8 pad_01[3];
    u8 target_04;
} BattleObjectCollectRespondersInner;

typedef struct BattleObjectCollectRespondersState {
    u8 pad_00[0x4C];
    BattleObjectCollectRespondersInner *inner_4C;
} BattleObjectCollectRespondersState;

typedef struct BattleObjectCollectRespondersObject {
    u8 pad_00[0x24];
    BattleObjectCollectRespondersState *state_24;
} BattleObjectCollectRespondersObject;

typedef struct BattleObjectCollectRespondersPair {
    u32 flags_00;
    s32 kind_04;
} BattleObjectCollectRespondersPair;

extern BattleObjectCollectRespondersObject *battle_character_tasks[12];

extern void battle_actor_effective_mode(BattleObjectCollectRespondersObject *object, s16 *type, s16 *subtype);
extern s32 battle_characters_on_opposite_sides(u8 kind, BattleObjectCollectRespondersObject *object);
extern void *battle_character_resolve_partner(BattleObjectCollectRespondersObject *object);
extern void battle_actor_collect_flags(void *record, u32 *flags);
extern s32 battle_actor_state_not_10_17_1d(BattleObjectCollectRespondersObject *object);

s32 battle_object_collect_responders(BattleObjectCollectRespondersObject *object, u32 *flags_out)
{
    s16 type;
    s16 value;
    u32 flags;
    BattleObjectCollectRespondersPair pairs[14];
    BattleObjectCollectRespondersPair *base;
    BattleObjectCollectRespondersInner *inner;
    s16 i;
    s16 count;
    u32 combined;
    s8 mode;
    s32 matched;
    BattleObjectCollectRespondersInner *other;
    s32 result;

    count = 0;
    combined = 0;
    inner = object->state_24->inner_4C;
    battle_actor_effective_mode(object, &type, &value);
    switch (value) {
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    case 9:
    case 13:
    case 14:
    case 15:
    case 16:
        mode = 0;
        break;
    default:
        mode = 1;
        break;
    }
    base = pairs;
    for (i = 0; i < 12; i++) {
        flags = 0;
        if (battle_character_tasks[i] != 0) {
            other = battle_character_tasks[i]->state_24->inner_4C;
            switch (mode) {
            case 0:
                if (battle_characters_on_opposite_sides(other->kind_00, object) == 0) {
                    matched = 1;
                } else {
                    matched = 0;
                }
                break;
            case 1:
                if (battle_characters_on_opposite_sides(other->kind_00, object) != 0) {
                    matched = 1;
                } else {
                    matched = 0;
                }
                break;
            }
            if (matched) {
                inner->target_04 = other->kind_00;
                battle_actor_collect_flags(battle_character_resolve_partner(object), &flags);
                base[count].flags_00 = flags;
                combined |= flags;
                base[count].kind_04 = (s8)other->kind_00;
                count++;
            }
        }
    }
    *flags_out = combined;
    if (battle_actor_state_not_10_17_1d(object) == 0) {
        *flags_out &= ~0x20000000;
    }
    result = 0;
    if (*flags_out & 0x20000000) {
        result = 1;
        for (i = 0; i < count; base++, i++) {
            if (base->flags_00 & 0x20000000) {
                inner->target_04 = (u8)base->kind_04;
            }
        }
    }
    return result;
}
