typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattlePieceTaskPickMoveCellEntry {
    s8 index;
    u8 pad_01[3];
    s32 value;
    u8 pad_08[4];
} BattlePieceTaskPickMoveCellEntry;

typedef struct BattlePieceTaskPickMoveCellPayload {
    s16 index_00;
} BattlePieceTaskPickMoveCellPayload;

typedef struct BattlePieceTaskPickMoveCellTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    BattlePieceTaskPickMoveCellPayload *payload_24;
} BattlePieceTaskPickMoveCellTask;

typedef struct BattlePieceTaskPickMoveCellObject {
    void (*callback_00)(void);
    u8 pad_04[0x15];
    s8 state_19;
} BattlePieceTaskPickMoveCellObject;

typedef struct BattlePieceTaskPickMoveCellSlot {
    u8 pad_00[0xD];
    s8 value_0D;
    u8 pad_0E[2];
} BattlePieceTaskPickMoveCellSlot;

typedef struct BattlePieceTaskPickMoveCellTable {
    BattlePieceTaskPickMoveCellEntry entries[12];
} BattlePieceTaskPickMoveCellTable;

extern BattlePieceTaskPickMoveCellTable battle_ai_candidates;
extern BattlePieceTaskPickMoveCellObject *battle_piece_tasks[];
extern BattlePieceTaskPickMoveCellSlot battle_slots[];
extern s8 acting_battle_slot;

extern void battle_board_collect_candidates(s32 index, BattlePieceTaskPickMoveCellEntry *entries, s32 flags);
extern s32 battle_target_is_selectable(s32 value);
extern s32 battle_piece_validate_candidate(s32 index, s32 value);
extern s32 battle_piece_place_queued(s16 index, BattlePieceTaskPickMoveCellPayload *payload, BattlePieceTaskPickMoveCellTask *task);
extern void battle_slot_pick_idle_state(s16 index, s32 mode);
extern s32 battle_slot_readiness_filter(s32 index, s32 mode);
extern void battle_piece_trace_path(BattlePieceTaskPickMoveCellPayload *payload, s16 index);
extern s32 battle_piece_task_interrupt(BattlePieceTaskPickMoveCellTask *task);
extern void battle_piece_task_wait_and_rebuild(void);

static inline BattlePieceTaskPickMoveCellEntry *fn_8008C21C_prepare_candidates(s16 index)
{
    BattlePieceTaskPickMoveCellEntry *entries;
    s32 count;

    entries = battle_ai_candidates.entries;
    for (count = 0; count < 12; count++) {
        entries[count].value = 127;
        entries[count].index = -1;
    }
    battle_board_collect_candidates(index, entries, index < 4 ? 2 : 1);
    return entries;
}

void battle_piece_task_pick_move_cell(BattlePieceTaskPickMoveCellTask *task)
{
    s16 index;
    BattlePieceTaskPickMoveCellPayload *payload;
    s32 id;
    BattlePieceTaskPickMoveCellEntry *entries;
    s32 i;
    s32 value;

    payload = task->payload_24;
    index = payload->index_00;
    switch (task->state_19) {
    case 0:
        entries = fn_8008C21C_prepare_candidates(index);
        i = 0;
        value = entries[0].index;
        do {
            if (acting_battle_slot != value && battle_target_is_selectable(value) == 0 && battle_piece_validate_candidate(index, value) != 0) {
                task->state_19 = 1;
                battle_slots[index].value_0D = value;
                return;
            }
            i++;
            value = entries[i].index;
        } while (value != -1);
        i = 0;
        id = entries[0].index;
        do {
            if (battle_piece_validate_candidate(index, id) != 0) {
                task->state_19 = 1;
                battle_slots[index].value_0D = id;
                return;
            }
            i++;
            id = entries[i].index;
        } while (id != -1);
        battle_piece_tasks[index]->callback_00 = battle_piece_task_wait_and_rebuild;
        battle_piece_tasks[index]->state_19 = 0;
        break;
    case 1:
        if (battle_piece_place_queued(index, payload, task) == 0) {
            battle_slot_pick_idle_state(index, 0);
            task->state_19 = 10;
        }
        break;
    case 2:
        if (battle_slot_readiness_filter(index, 4) != 0) {
            battle_piece_trace_path(payload, index);
            task->state_19 = 1;
            if (battle_piece_task_interrupt(task) == 0) {
                if (battle_piece_place_queued(index, payload, task) == 0) {
                    battle_slot_pick_idle_state(index, 0);
                    task->state_19 = 10;
                }
            } else {
                battle_slot_pick_idle_state(index, 2);
            }
        }
        break;
    case 10:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_task_interrupt(task);
        }
        break;
    }
}
