typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleSlotTaskWaitThenInteractionRecord {
    char pad_00[0xAE];
    s16 flags_AE;
} BattleSlotTaskWaitThenInteractionRecord;

typedef struct BattleSlotTaskWaitThenInteractionData {
    s16 index;
    char pad_02[6];
    BattleSlotTaskWaitThenInteractionRecord* record;
    char pad_0C[0x44];
    s8 state_50;
} BattleSlotTaskWaitThenInteractionData;

typedef struct BattleSlotTaskWaitThenInteractionObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattleSlotTaskWaitThenInteractionData* data;
} BattleSlotTaskWaitThenInteractionObject;

typedef struct BattleSlotTaskWaitThenInteractionSlot {
    char pad_00[4];
    s8 field_04;
    char pad_05[0xB];
} BattleSlotTaskWaitThenInteractionSlot;

typedef struct BattleSlotTaskWaitThenInteractionCallbackObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} BattleSlotTaskWaitThenInteractionCallbackObject;

extern s8 acting_battle_slot;
extern BattleSlotTaskWaitThenInteractionSlot battle_slots[];
extern BattleSlotTaskWaitThenInteractionCallbackObject* battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_task_interaction(void);

void battle_slot_task_wait_then_interaction(BattleSlotTaskWaitThenInteractionObject* object) {
    s16 index;
    int selector;
    BattleSlotTaskWaitThenInteractionData* data;
    BattleSlotTaskWaitThenInteractionRecord* record;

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
