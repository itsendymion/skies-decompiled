typedef signed short s16;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePieceTaskModeGateData {
    s16 index;
    char pad_02[2];
    u32 flags;
    char pad_08[0x44];
    int value_4C;
    s8 state_50;
} BattlePieceTaskModeGateData;

typedef struct BattlePieceTaskModeGateObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattlePieceTaskModeGateData* data;
} BattlePieceTaskModeGateObject;

typedef struct BattlePieceTaskModeGateSlot {
    char pad_00[9];
    u8 active;
    char pad_0A[6];
} BattlePieceTaskModeGateSlot;

extern BattlePieceTaskModeGateSlot battle_slots[];
extern int current_battle_phase;

extern int battle_resources_ready(void);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(BattlePieceTaskModeGateObject* object);
extern void battle_slot_pick_idle_state(s16 index, int mode);

void battle_piece_task_mode_gate(BattlePieceTaskModeGateObject* object) {
    BattlePieceTaskModeGateData* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        if (data->state_50 == 4) {
            object->state = 1;
        }
        if (data->state_50 == 5) {
            object->state = 1;
        }
        battle_slots[index].active = 1;
        break;

    case 1:
        if (current_battle_phase != 4 && battle_resources_ready() == 1) {
            data->flags = __rlwinm(data->flags, 0, 27, 25);
            battle_slot_pick_idle_state(index, data->value_4C);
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
