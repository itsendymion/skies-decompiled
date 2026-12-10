typedef signed char s8;
typedef signed short s16;

typedef struct Fn8003FE54Payload {
    char pad_00[0x24];
    s16 value_24;
    s16 value_26;
    s16 value_28;
} Fn8003FE54Payload;

typedef struct Fn8003FE54Record {
    char pad_00[0x0C];
    Fn8003FE54Payload *payload;
} Fn8003FE54Record;

typedef struct Fn8003FE54Data {
    char pad_00[0x30];
    Fn8003FE54Record *records;
} Fn8003FE54Data;

typedef struct Fn8003FE54Middle {
    char pad_00[0x10];
    Fn8003FE54Data *data_10;
} Fn8003FE54Middle;

typedef struct Fn8003FE54Object {
    char pad_00[0x24];
    Fn8003FE54Middle *middle_24;
} Fn8003FE54Object;

extern int battle_match_table_find(Fn8003FE54Record *, int, int, s16, s16, s8,
                       Fn8003FE54Record **);
extern s16 battle_action_sound_ids[];

int battle_sound_id_from_command_table(Fn8003FE54Object *object, int mode) {
    Fn8003FE54Record *record;
    Fn8003FE54Payload *payload;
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
