typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct MatchResource {
    char pad_00[0x10];
    s16 value_10;
} MatchResource;

typedef struct MatchEntry {
    s16 first_00;
    s16 second_02;
    char pad_04[8];
    MatchResource *resource_0C;
} MatchEntry;

typedef struct MatchState {
    char pad_00[0x4C];
    void *value_4C;
} MatchState;

typedef struct MatchObject {
    char pad_00[0x24];
    MatchState *state_24;
} MatchObject;

extern s32 battle_command_params_apply_to_actor(void *resource, void *value);

s32 battle_record_find_entry_30032(MatchObject *object, MatchEntry *entries) {
    MatchEntry *entry;
    void *value;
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

            if (((u32)second << 16 | (u32)first) == 0x30032) {
                resource = entry->resource_0C;

                if (battle_command_params_apply_to_actor(resource, value) != 0) {
                    return resource->value_10;
                }
            }

            entry++;
        }
    }

    return 0;
}
