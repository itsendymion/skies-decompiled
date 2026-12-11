typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotTaskFleeRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleSlotTaskFleeRecord;

typedef struct BattleSlotTaskFleeWork {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
} BattleSlotTaskFleeWork;

typedef struct BattleSlotTaskFleeObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleSlotTaskFleeWork* work_24;
} BattleSlotTaskFleeObject;

typedef struct BattleSlotTaskFleeSlot {
    char pad_00[8];
    u8 state_08;
    char pad_09[7];
} BattleSlotTaskFleeSlot;

extern BattleSlotTaskFleeRecord* battle_members[];
extern s16 battle_slot_characters[];
extern BattleSlotTaskFleeSlot battle_slots[];
extern BattleSlotTaskFleeObject* battle_piece_tasks[];

extern void battle_slot_state_change(s16 index, int mode);
extern int battle_slot_random_progress_test(s16 index);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_task_idle_forward_twin(void);

void battle_slot_task_flee(BattleSlotTaskFleeObject* object)
{
    BattleSlotTaskFleeWork* work = object->work_24;
    s16 index = work->index_00;

    switch (object->state_19) {
    case 0:
        battle_slot_state_change(index, 0xA);
        if (battle_slot_random_progress_test(index) != 0) {
            object->state_19 = 1;
            battle_slots[index].state_08 = 1;
        } else {
            battle_slots[index].state_08 = 0;
            object->state_19 = 2;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0xA) != 0) {
            battle_slot_characters[index] = -3;
            battle_members[index]->flags_1C |= 0x2000;
            work->flags_04 |= 0x10;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 0xA) != 0) {
            object->state_19 = 3;
            battle_slot_pick_idle_state(index, 0);
            battle_members[index]->flags_1C |= 1;
        }
        break;

    case 3:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;
    }
}
