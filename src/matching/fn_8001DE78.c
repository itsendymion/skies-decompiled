typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct MatchResource {
    char pad_00[0x10];
    s16 value_10;
    s16 value_12;
} MatchResource;

typedef struct MatchEntry {
    s16 first_00;
    s16 second_02;
    char pad_04[8];
    MatchResource *resource_0C;
} MatchEntry;

typedef struct MatchValue {
    char pad_00[0x138];
    s16 field_138;
} MatchValue;

typedef struct MatchState {
    char pad_00[0x4C];
    MatchValue *value_4C;
} MatchState;

typedef struct MatchObject {
    char pad_00[0x24];
    MatchState *state_24;
} MatchObject;

extern s32 battle_command_params_apply_to_actor(void *resource, void *value);

void battle_record_apply_entry_30007(MatchObject *object, s8 mode, MatchEntry *entries) {
    MatchEntry *entry;
    MatchValue *value;
    MatchResource *resource;

    value = object->state_24->value_4C;
    if (entries != 0) {
        entry = entries;
        while (1) {
            s32 first = entry->first_00;
            s32 second = entry->second_02;

            if ((s16)first < 0) {
                break;
            }

            if ((second << 16 | first) == 0x30007) {
                resource = entry->resource_0C;

                if (battle_command_params_apply_to_actor(resource, value) != 0) {
                    switch (mode) {
                    default:
                        return;
                    case 0:
                        value->field_138 = resource->value_10;
                        return;
                    case 1:
                        value->field_138 = resource->value_12;
                        return;
                    }
                }
            }

            entry++;
        }
    }
}
