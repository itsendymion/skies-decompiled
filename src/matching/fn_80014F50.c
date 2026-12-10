typedef signed char s8;
typedef unsigned char u8;

typedef struct Slot80014F50 {
    char pad_00[8];
    u8 active_08;
    char pad_09[7];
} Slot80014F50;

typedef struct Index80014F50 {
    s8 slot_00;
} Index80014F50;

typedef struct State80014F50 {
    char pad_00[0x4C];
    Index80014F50 *index_4C;
} State80014F50;

typedef struct Object80014F50 {
    char pad_00[0x24];
    State80014F50 *state_24;
} Object80014F50;

extern Slot80014F50 battle_slots[];

int battle_object_slot_active(Object80014F50 *object) {
    switch (battle_slots[object->state_24->index_4C->slot_00].active_08) {
    case 0:
        return 0;
    default:
        return 1;
    }
}
