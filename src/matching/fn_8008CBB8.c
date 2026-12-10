typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8008CBB8Owner {
    char pad_00[0xAE];
    s16 flags_AE;
} Fn8008CBB8Owner;

typedef struct Fn8008CBB8Data {
    s16 index;
    char pad_02[0x06];
    Fn8008CBB8Owner *owner_08;
    char pad_0C[0x40];
    int value_4C;
    u8 state_50;
} Fn8008CBB8Data;

typedef struct Fn8008CBB8Object {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    Fn8008CBB8Data *data;
} Fn8008CBB8Object;

typedef struct Fn8008CBB8Slot {
    int value_00;
    char pad_04[9];
    u8 field_0D;
    char pad_0E[2];
} Fn8008CBB8Slot;

typedef struct Fn8008CBB8Node {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} Fn8008CBB8Node;

extern Fn8008CBB8Slot battle_slots[];
extern Fn8008CBB8Node *battle_piece_tasks[];

extern int battle_slot_readiness_filter(int index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int value);
extern int battle_board_pick_first_candidate(int index, int value);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_piece_task_mode_gate(void);

void battle_slot_task_after_state16(Fn8008CBB8Object* object) {
    s16 index;
    Fn8008CBB8Data* data;
    Fn8008CBB8Owner* owner;

    data = object->data;
    owner = data->owner_08;
    index = data->index;

    switch (object->state) {
    case 0:
        data->state_50 = 0;
        object->state = 1;
        /* fall through */
    case 1:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            if ((owner->flags_AE & 0x400) == 0) {
                battle_slot_pick_idle_state(index, 0);
                object->state = 2;
            } else {
                battle_slot_pick_idle_state(index, 2);
                object->state = 10;
                battle_slots[index].field_0D = battle_board_pick_first_candidate(index, (index < 4) + 1);
            }
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            data->value_4C = 0;
            battle_piece_tasks[index]->callback = battle_piece_task_mode_gate;
            battle_piece_tasks[index]->state = 0;
            data->state_50 = 3;
            battle_slot_update_low_value_flag(index);
        }
        break;

    case 10:
        if (battle_slot_readiness_filter(index, 2) != 0) {
            data->value_4C = 2;
            battle_slots[index].field_0D = battle_board_pick_first_candidate(index, (index < 4) + 1);
            data->state_50 = 3;
            battle_piece_tasks[index]->callback = battle_piece_task_mode_gate;
            battle_piece_tasks[index]->state = 0;
            battle_slot_update_low_value_flag(index);
        }
        break;
    }
}
