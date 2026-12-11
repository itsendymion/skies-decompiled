typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandRunRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleCommandRunRecord;

typedef struct BattleCommandRunWork {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
} BattleCommandRunWork;

typedef struct BattleCommandRunObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleCommandRunWork* work_24;
} BattleCommandRunObject;

typedef struct BattleCommandRunSlot {
    char pad_00[8];
    u8 state_08;
    char pad_09[7];
} BattleCommandRunSlot;

extern BattleCommandRunRecord* battle_members[];
extern s16 battle_slot_characters[];
extern BattleCommandRunSlot battle_slots[];
extern BattleCommandRunObject* battle_piece_tasks[];

extern void battle_slot_state_change(s16 index, int mode);
extern int battle_slot_random_progress_test(s16 index);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern int battle_slot_is_able(signed char index);
extern void battle_piece_task_idle_forward(void);

void battle_command_run(BattleCommandRunObject* object)
{
    s16 index;
    BattleCommandRunWork* work;
    BattleCommandRunRecord* record;

    work = object->work_24;
    index = work->index_00;

    switch (object->state_19) {
    case 0:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            object->state_19 = 10;
        }
        break;

    case 10:
        battle_slot_state_change(index, 10);
        if (battle_slot_random_progress_test(index) != 0) {
            object->state_19 = 1;
            battle_slots[index].state_08 = 1;
        } else {
            object->state_19 = 2;
            battle_slots[index].state_08 = 0;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 10) != 0) {
            record = battle_members[index];
            record->flags_1C |= 0x2000;
            battle_slot_characters[index] = -3;
            work->flags_04 |= 0x10;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 10) != 0) {
            int i;

            for (i = 0; i <= 3; i++) {
                if (battle_slot_is_able((signed char)i) != 0) {
                    battle_members[i]->flags_1C |= 1;
                }
            }
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 3;
        }
        break;

    case 3:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;
    }
}
