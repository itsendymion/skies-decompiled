typedef signed char s8;
typedef signed short s16;

typedef struct BattleSoundIdForActorActionValue {
    char pad_00[0x0C];
    s8 value_0C;
} BattleSoundIdForActorActionValue;

typedef struct BattleSoundIdForActorActionEntry {
    char pad_00[2];
    s16 state_02;
    char pad_04[2];
    s16 state_06;
} BattleSoundIdForActorActionEntry;

typedef struct BattleSoundIdForActorActionInner {
    char pad_00[0x10];
    BattleSoundIdForActorActionValue *value_10;
    char pad_14[0x38];
    BattleSoundIdForActorActionEntry *entry_4C;
} BattleSoundIdForActorActionInner;

typedef struct BattleSoundIdForActorActionContext {
    char pad_00[0x24];
    BattleSoundIdForActorActionInner *inner_24;
} BattleSoundIdForActorActionContext;

extern int battle_name_classify_six_pairs(void *value);
extern int game_rand(void);

s16 battle_sound_id_for_actor_action(BattleSoundIdForActorActionContext *context) {
    BattleSoundIdForActorActionInner *inner = context->inner_24;
    BattleSoundIdForActorActionEntry *entry = inner->entry_4C;
    s16 result;

    switch ((s8)battle_name_classify_six_pairs(&inner->value_10->value_0C)) {
    case -1:
        switch (entry->state_02) {
        case 132:
        case 151:
            return 5700;
        case 140:
        case 152:
            return 5701;
        default:
            return -1;
        }
    case 0:
        result = 153;
        break;
    case 1:
        result = 253;
        break;
    case 2:
        result = 353;
        break;
    case 3:
        result = 453;
        break;
    case 4:
        result = 553;
        break;
    case 5:
        result = 653;
        break;
    }

    switch (entry->state_06) {
    case 28:
        result += 4;
        break;
    case 27:
        break;
    default:
        result = result + 1 + game_rand() % 3;
        break;
    }

    return result;
}
