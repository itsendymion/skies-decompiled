typedef signed char s8;
/* Retail callback routing recovered with natural GC/1.3 lowering. */
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotCallbackRoutingRecord {
    char pad_00[0x1C];
    u32 flags_1C;
    char pad_20[0x8E];
    s16 flags_AE;
} BattleSlotCallbackRoutingRecord;

typedef struct BattleSlotCallbackRoutingData {
    s16 index;
    char pad_02[6];
    BattleSlotCallbackRoutingRecord *record;
} BattleSlotCallbackRoutingData;

typedef struct BattleSlotCallbackRoutingObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleSlotCallbackRoutingData *data_24;
} BattleSlotCallbackRoutingObject;

typedef struct BattleSlotCallbackRoutingCallback {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
} BattleSlotCallbackRoutingCallback;

extern BattleSlotCallbackRoutingCallback *battle_piece_tasks[];
extern BattleSlotCallbackRoutingRecord *battle_members[];
extern s32 battle_initiative;

extern int battle_slot_readiness_filter(s16 index, int mode);
extern int battle_target_validity_for_actor(s16 index);
extern void battle_slot_task_wait_then_interaction(void);
extern void battle_slot_task_after_state16(void);
extern void battle_piece_task_reapply_then_release(void);
extern void battle_slot_task_two_mode_operation(void);
extern void battle_piece_task_reset_then_reapply(void);
extern void battle_slot_candidate_step(void);
extern void battle_slot_task_two_state_step(void);
extern void battle_piece_task_two_stage(void);
extern void battle_piece_task_pick_move_cell(void);

void battle_slot_callback_routing(BattleSlotCallbackRoutingObject *object) {
    s16 index;
    BattleSlotCallbackRoutingData *data;
    BattleSlotCallbackRoutingRecord *record;
    int selector;
    s16 flags;

    data = object->data_24;
    record = data->record;
    index = data->index;
    switch (object->state_19) {
    case 0:
        break;
    default:
        return;
    }

    if (battle_slot_readiness_filter(index, 0x16) == 0) {
        return;
    }

    selector = battle_target_validity_for_actor(index);
    if (selector != 0) {
        switch (selector) {
        case 1:
            battle_piece_tasks[index]->callback = battle_slot_task_wait_then_interaction;
            battle_piece_tasks[index]->state_19 = 0;
            goto fn_done;
        case 2:
            battle_piece_tasks[index]->callback = battle_slot_task_after_state16;
            battle_piece_tasks[index]->state_19 = 0;
            goto fn_done;
        case 3:
            battle_piece_tasks[index]->callback = battle_piece_task_reapply_then_release;
            battle_piece_tasks[index]->state_19 = 0;
            goto fn_done;
        case 4:
            battle_piece_tasks[index]->callback = battle_slot_task_two_mode_operation;
            battle_piece_tasks[index]->state_19 = 0;
            goto fn_done;
        case 5:
            battle_piece_tasks[index]->callback = battle_piece_task_reset_then_reapply;
            battle_piece_tasks[index]->state_19 = 0;
            goto fn_done;
        default:
            goto fn_done;
        }
    }

    if ((record->flags_1C & 0x800) != 0) {
        battle_piece_tasks[index]->callback = battle_slot_candidate_step;
        battle_piece_tasks[index]->state_19 = 0;
        return;
    }

    if ((record->flags_1C & 0x6500) != 0) {
        battle_piece_tasks[index]->callback = battle_piece_task_reset_then_reapply;
        battle_piece_tasks[index]->state_19 = 0;
        return;
    }

    if (battle_initiative == 0 && index < 4) {
        battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
        battle_piece_tasks[index]->state_19 = 0;
        return;
    }

    if (battle_initiative == 2 && index >= 4) {
        battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
        battle_piece_tasks[index]->state_19 = 0;
        return;
    }

    flags = battle_members[index]->flags_AE;
    if ((flags & 1) == 0) {
        battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
        battle_piece_tasks[index]->state_19 = 0;
        return;
    }

    if ((record->flags_1C & 1) != 0 && (flags & 2) != 0) {
        if (index <= 3) {
            battle_piece_tasks[index]->callback = battle_piece_task_two_stage;
            battle_piece_tasks[index]->state_19 = 0;
        } else {
            battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
            battle_piece_tasks[index]->state_19 = 0;
        }
        return;
    }

    if ((flags & 0x10) != 0 && (flags & 2) != 0) {
        if (index <= 3) {
            battle_piece_tasks[index]->callback = battle_piece_task_two_stage;
            battle_piece_tasks[index]->state_19 = 0;
        } else {
            battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
            battle_piece_tasks[index]->state_19 = 0;
        }
        return;
    }

    if ((flags & 0x20) != 0) {
        battle_piece_tasks[index]->callback = battle_slot_task_two_state_step;
        battle_piece_tasks[index]->state_19 = 0;
    } else {
        battle_piece_tasks[index]->callback = battle_piece_task_pick_move_cell;
        battle_piece_tasks[index]->state_19 = 0;
    }

fn_done:
    return;
}
