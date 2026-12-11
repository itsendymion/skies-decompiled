typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleEndOfTurnDrainTaskRecord {
    u8 pad_00[0x1C];
    s32 flags_1C;
} BattleEndOfTurnDrainTaskRecord;

typedef struct BattleEndOfTurnDrainTaskState {
    s8 index_00;
} BattleEndOfTurnDrainTaskState;

typedef struct BattleEndOfTurnDrainTaskInner {
    u8 pad_00[0x4C];
    BattleEndOfTurnDrainTaskState *state_4C;
} BattleEndOfTurnDrainTaskInner;

typedef struct BattleEndOfTurnDrainTaskRoot {
    u8 pad_00[0x24];
    BattleEndOfTurnDrainTaskInner *inner_24;
} BattleEndOfTurnDrainTaskRoot;

typedef struct BattleEndOfTurnDrainTaskObject {
    u8 pad_00[0x04];
    u32 flags_04;
} BattleEndOfTurnDrainTaskObject;

typedef struct BattleEndOfTurnDrainTaskPayload {
    s16 timer_00;
    u8 pad_02[0x02];
    BattleEndOfTurnDrainTaskObject *object_04;
    u8 side_08;
} BattleEndOfTurnDrainTaskPayload;

typedef struct BattleEndOfTurnDrainTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleEndOfTurnDrainTaskPayload *payload_24;
} BattleEndOfTurnDrainTaskTask;

typedef struct BattleEndOfTurnDrainTaskGlobals {
    u8 pad_000[0x0C];
    s32 value_0C;
    u8 pad_010[0x170];
    void *list_180;
    u8 pad_184[0x40];
    s32 queued_1C4;
} BattleEndOfTurnDrainTaskGlobals;

extern BattleEndOfTurnDrainTaskRecord *battle_members[];
extern BattleEndOfTurnDrainTaskGlobals battle_state;

extern BattleEndOfTurnDrainTaskRoot *battle_character_find_by_id(s32 index);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);
extern void battle_status_window_set_step_gated(u8 index, s32 state);
extern s32 battle_slot_payload_pointer(s32 index);
extern void battle_status_window_set_pending_step(s16 index, s32 value);
extern void battle_status_window_set_mask_gated(u8 index, s32 state);
extern void battle_match_dispatch_list_nodes(void *actor, s32 first, s32 second, s32 third, void *list);
extern void battle_status_window_reset_forward(void);

void battle_end_of_turn_drain_task(BattleEndOfTurnDrainTaskTask *task) {
    BattleEndOfTurnDrainTaskPayload *payload = task->payload_24;
    s8 end;
    s32 start;
    BattleEndOfTurnDrainTaskRoot *root;
    BattleEndOfTurnDrainTaskState *state;
    s32 start_temp;
    s8 end_temp;
    s32 value;
    s16 amount;
    s16 clamped;
    s32 index;
    BattleEndOfTurnDrainTaskRecord *record;

    if (payload->side_08 != 0) {
        start_temp = 4;
        end_temp = 12;
    } else {
        start_temp = 0;
        end_temp = 4;
    }

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        break;
    case 1:
        start = start_temp;
        end = end_temp;
        for (; (s8)start < end; start++) {
            root = battle_character_find_by_id(start);

            if (root != 0) {
                state = root->inner_24->state_4C;

                index = state->index_00;
                if (index < 12) {
                    record = battle_members[index];
                    value = record->flags_1C;
                    value &= 0x80;
                } else {
                    value = 0;
                }
                if (value != 0) {
                    battle_status_window_show_or_hide_gated(state->index_00, 1);
                    battle_status_window_set_step_gated(state->index_00, 8);
                    amount = battle_slot_payload_pointer(state->index_00);
                    clamped = amount;
                    if (amount < 0) {
                        clamped = 0;
                    }
                    battle_status_window_set_pending_step(state->index_00, (s16)-clamped);
                    battle_status_window_set_mask_gated(state->index_00, 1);
                    battle_match_dispatch_list_nodes(root, 0x1E, 0x14, battle_state.value_0C, battle_state.list_180);
                }
            }
        }
        payload->timer_00 = 0x5A;
        task->state_19 = 2;
        break;
    case 2:
        if (payload->timer_00 != 0) {
            payload->timer_00--;
        } else {
            task->state_19 = 3;
        }
        break;
    case 3:
        payload->object_04->flags_04 = (payload->object_04->flags_04 << 1) >> 1;
        battle_status_window_reset_forward();
        task->flags_18 |= 0x40;
        battle_state.queued_1C4--;
        break;
    }
}
