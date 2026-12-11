typedef signed char s8;
typedef unsigned char u8;

typedef struct BattleObjectSlotActiveSlot {
    char pad_00[8];
    u8 active_08;
    char pad_09[7];
} BattleObjectSlotActiveSlot;

typedef struct BattleObjectSlotActiveIndex {
    s8 slot_00;
} BattleObjectSlotActiveIndex;

typedef struct BattleObjectSlotActiveState {
    char pad_00[0x4C];
    BattleObjectSlotActiveIndex *index_4C;
} BattleObjectSlotActiveState;

typedef struct BattleObjectSlotActiveObject {
    char pad_00[0x24];
    BattleObjectSlotActiveState *state_24;
} BattleObjectSlotActiveObject;

extern BattleObjectSlotActiveSlot battle_slots[];

int battle_object_slot_active(BattleObjectSlotActiveObject *object) {
    switch (battle_slots[object->state_24->index_4C->slot_00].active_08) {
    case 0:
        return 0;
    default:
        return 1;
    }
}
