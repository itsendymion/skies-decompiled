typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80068640Slot {
    u8 pad_00[6];
    s16 resource_06;
    u8 pad_08[0x18];
} Fn80068640Slot;

typedef struct Fn80068640Status {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} Fn80068640Status;

typedef struct Fn80068640Data {
    u8 pad_00[0x1C];
    s32 flags_1C;
} Fn80068640Data;

typedef struct Fn80068640Resource {
    u8 pad_00[0x19];
    s8 level_19;
    u8 pad_1A[0x16];
} Fn80068640Resource;

typedef struct Fn80068640Party {
    u8 pad_00[8];
    s16 level_08;
} Fn80068640Party;

extern Fn80068640Status battle_slots[];
extern Fn80068640Data *battle_members[];
extern Fn80068640Slot battle_command_records[];
extern Fn80068640Resource magic_records[];
extern Fn80068640Party *party_spirit;

s32 battle_action_validate_target(s16 source, s16 target) {
    Fn80068640Data *source_data = battle_members[source];
    Fn80068640Data *target_data = battle_members[target];

    battle_slots[target].state_08 = 1;
    if (source_data->flags_1C & 0x200) {
        battle_slots[target].state_08 = 0;
        battle_slots[source].state_08 = 0;
        return 0;
    }
    if (source <= 3) {
        Fn80068640Resource *resource = &magic_records[battle_command_records[source].resource_06];

        if (resource->level_19 > party_spirit->level_08) {
            battle_slots[target].state_08 = 6;
            battle_slots[source].state_08 = 6;
            return 0;
        }
    }
    if (target_data->flags_1C & 8) {
        battle_slots[target].state_08 = 4;
        return 0;
    }
    if (source <= 3) {
        if (target <= 3) {
            return 1;
        }
    } else if (target >= 4) {
        return 1;
    }
    if (target_data->flags_1C & 0x10) {
        battle_slots[target].state_08 = 2;
        return 0;
    }
    if (target_data->flags_1C & 8) {
        battle_slots[target].state_08 = 3;
    }
    return 1;
}
