typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8008BE94Record {
    char pad_00[0x1C];
    u32 flags;
} Fn8008BE94Record;

typedef struct Fn8008BE94Data {
    s16 index;
    s16 value_02;
    u32 flags;
    char pad_08[0x44];
    int value_4C;
    u8 state_50;
} Fn8008BE94Data;

typedef struct Fn8008BE94Object {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    Fn8008BE94Data* data;
} Fn8008BE94Object;

typedef struct Fn8008BE94Slot {
    char pad_00[8];
    u8 field_08;
    u8 field_09;
    char pad_0A[6];
} Fn8008BE94Slot;

extern Fn8008BE94Slot battle_slots[];
extern Fn8008BE94Record* battle_members[];
extern s16 battle_slot_characters[];
extern int current_battle_phase;
extern s16 battle_turn_wait_bits;

extern int battle_resources_ready(void);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(Fn8008BE94Object* object);
extern void battle_slot_state_change(s16 index, int value);
extern void battle_slot_pick_idle_state(s16 index, int mode);

/* Slot task: enters slot state 0x13 and marks the slot in battle_turn_wait_bits,
   waits for global readiness, then releases the slot via battle_piece_task_interrupt. */
void battle_slot_task_state13_then_release(Fn8008BE94Object* object) {
    Fn8008BE94Data* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        data->state_50 = 3;
        battle_slots[index].field_08 = 1;

        /* Same activity test as battle_slot_is_able. */
        if ((battle_members[index]->flags & 0x2100) == 0) {
            battle_slot_state_change(index, 0x13);
            battle_turn_wait_bits |= 1 << index;
            battle_slots[index].field_09 = 1;
            object->state = 1;
        }
        break;

    case 1:
        if (current_battle_phase != 4 && battle_resources_ready() == 1) {
            battle_slot_characters[index] = data->value_02;
            /* Clears flag 0x20. */
            data->flags = __rlwinm(data->flags, 0, 27, 25);
            battle_slot_pick_idle_state(index, 0);
            object->state = 10;
        }
        break;

    case 10:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_task_interrupt(object);
        }
        break;
    }
}
