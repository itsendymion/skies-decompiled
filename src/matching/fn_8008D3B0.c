typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8008D3B0Record {
    char pad_00[0xAE];
    s16 flags_AE;
} Fn8008D3B0Record;

typedef struct Fn8008D3B0Data {
    s16 index;
    char pad_02[6];
    Fn8008D3B0Record* record;
    char pad_0C[0x44];
    s8 state_50;
} Fn8008D3B0Data;

typedef struct Fn8008D3B0Object {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    Fn8008D3B0Data* data;
} Fn8008D3B0Object;

typedef struct Fn8008D3B0Slot {
    char pad_00[4];
    s8 field_04;
    char pad_05[0xB];
} Fn8008D3B0Slot;

typedef struct Fn8008D3B0CallbackObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} Fn8008D3B0CallbackObject;

extern s8 acting_battle_slot;
extern Fn8008D3B0Slot battle_slots[];
extern Fn8008D3B0CallbackObject* battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_task_interaction(void);

void battle_slot_task_wait_then_interaction(Fn8008D3B0Object* object) {
    s16 index;
    int selector;
    Fn8008D3B0Data* data;
    Fn8008D3B0Record* record;

    data = object->data;
    record = data->record;
    index = data->index;
    selector = acting_battle_slot;

    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) == 0) {
            break;
        }

        if ((record->flags_AE & 0x400) != 0) {
            battle_slots[index].field_04 = selector;
            battle_slot_pick_idle_state(index, 2);
        } else {
            battle_slot_pick_idle_state(index, 0);
        }

        data->state_50 = 0;
        object->state = 1;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_tasks[index]->callback = battle_slot_task_interaction;
            battle_piece_tasks[index]->state = 0;
        }
        break;
    }
}
