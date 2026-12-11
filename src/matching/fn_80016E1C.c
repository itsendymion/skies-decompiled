typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleEndOfTurnRegenerationTaskRecord {
    s16 value_00;
    u8 pad_02[0x1A];
    s32 flags_1C;
} BattleEndOfTurnRegenerationTaskRecord;

typedef struct BattleEndOfTurnRegenerationTaskState {
    s8 index_00;
} BattleEndOfTurnRegenerationTaskState;

typedef struct BattleEndOfTurnRegenerationTaskInner {
    u8 pad_00[0x4C];
    BattleEndOfTurnRegenerationTaskState *state_4C;
} BattleEndOfTurnRegenerationTaskInner;

typedef struct BattleEndOfTurnRegenerationTaskRoot {
    u8 pad_00[0x24];
    BattleEndOfTurnRegenerationTaskInner *inner_24;
} BattleEndOfTurnRegenerationTaskRoot;

typedef struct BattleEndOfTurnRegenerationTaskObject {
    u8 pad_00[0x04];
    u32 flags_04;
} BattleEndOfTurnRegenerationTaskObject;

typedef struct BattleEndOfTurnRegenerationTaskPayload {
    s16 timer_00;
    u8 pad_02[0x02];
    BattleEndOfTurnRegenerationTaskObject *object_04;
    u8 side_08;
} BattleEndOfTurnRegenerationTaskPayload;

typedef struct BattleEndOfTurnRegenerationTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleEndOfTurnRegenerationTaskPayload *payload_24;
} BattleEndOfTurnRegenerationTaskTask;

typedef struct BattleEndOfTurnRegenerationTaskGlobals {
    u8 pad_000[0x10];
    s32 value_10;
    u8 pad_014[0x170];
    void *list_184;
    u8 pad_188[0x3C];
    s32 queued_1C4;
} BattleEndOfTurnRegenerationTaskGlobals;

extern BattleEndOfTurnRegenerationTaskRecord *battle_members[];
extern BattleEndOfTurnRegenerationTaskGlobals battle_state;

extern BattleEndOfTurnRegenerationTaskRoot *battle_character_find_by_id(s32 index);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);
extern void battle_status_window_set_step_gated(u8 index, s32 state);
extern s32 battle_slot_is_able(u8 index);
extern void sound_effect_play(s32 a, s32 b, s32 c);
extern void battle_status_window_set_pending_step(s16 index, s32 value);
extern void battle_status_window_set_mask_gated(u8 index, s32 state);
extern void battle_match_dispatch_list_nodes(void *actor, s32 first, s32 second, s32 third, void *list);
extern void battle_status_window_reset_forward(void);

void battle_end_of_turn_regeneration_task(BattleEndOfTurnRegenerationTaskTask *task) {
    s32 start;
    BattleEndOfTurnRegenerationTaskRoot *root;
    BattleEndOfTurnRegenerationTaskState *state;
    BattleEndOfTurnRegenerationTaskPayload *payload = task->payload_24;
    s8 end;
    s32 start_temp;
    s8 end_temp;
    s32 value;
    s16 amount;
    s16 clamped;
    s8 index;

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

                if (state->index_00 < 12) {
                    value = battle_members[state->index_00]->flags_1C & 0x40000;
                } else {
                    value = 0;
                }
                if (value != 0) {
                    battle_status_window_show_or_hide_gated(state->index_00, 1);
                    battle_status_window_set_step_gated(state->index_00, 8);
                    index = state->index_00;
                    amount = 0;
                    if (battle_slot_is_able(index) != 0) {
                        amount = battle_members[index]->value_00;
                    }
                    clamped = amount;
                    if (amount < 0) {
                        clamped = 0;
                    }
                    battle_status_window_set_pending_step(state->index_00, clamped);
                    battle_status_window_set_mask_gated(state->index_00, 0x100);
                    battle_match_dispatch_list_nodes(root, 0x1F, -1, battle_state.value_10, battle_state.list_184);
                }
            }
        }
        sound_effect_play(3, 1, 0x14);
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
