typedef signed char s8;
typedef signed short s16;

typedef struct BattleSoundIdFromCommandTablePayload {
    char pad_00[0x24];
    s16 value_24;
    s16 value_26;
    s16 value_28;
} BattleSoundIdFromCommandTablePayload;

typedef struct BattleSoundIdFromCommandTableRecord {
    char pad_00[0x0C];
    BattleSoundIdFromCommandTablePayload *payload;
} BattleSoundIdFromCommandTableRecord;

typedef struct BattleSoundIdFromCommandTableData {
    char pad_00[0x30];
    BattleSoundIdFromCommandTableRecord *records;
} BattleSoundIdFromCommandTableData;

typedef struct BattleSoundIdFromCommandTableMiddle {
    char pad_00[0x10];
    BattleSoundIdFromCommandTableData *data_10;
} BattleSoundIdFromCommandTableMiddle;

typedef struct BattleSoundIdFromCommandTableObject {
    char pad_00[0x24];
    BattleSoundIdFromCommandTableMiddle *middle_24;
} BattleSoundIdFromCommandTableObject;

extern int battle_match_table_find(BattleSoundIdFromCommandTableRecord *, int, int, s16, s16, s8,
                       BattleSoundIdFromCommandTableRecord **);
extern s16 battle_action_sound_ids[];

int battle_sound_id_from_command_table(BattleSoundIdFromCommandTableObject *object, int mode) {
    BattleSoundIdFromCommandTableRecord *record;
    BattleSoundIdFromCommandTablePayload *payload;
    s8 mode8 = (s8)mode;
    s16 index;

    switch (mode8) {
    default:
    case 0:
        index = 0x21;
        break;
    case 1:
        index = 0x27;
        break;
    case 2:
        index = 0x39;
        break;
    case 3:
        index = 0x28;
        break;
    case 4:
        index = 0x19;
        break;
    }

    if ((s8)mode != 2 &&
        battle_match_table_find(object->middle_24->data_10->records,
                    0, 0, 0x36, 3, 1, &record) != 0) {
        payload = record->payload;
        switch (mode8) {
        default:
        case 0:
        case 2:
            index = payload->value_24;
            break;
        case 1:
            index = payload->value_28;
            break;
        case 3:
            index = payload->value_24 + 1;
            break;
        case 4:
            index = payload->value_26;
            break;
        }
    }

    return battle_action_sound_ids[index];
}
