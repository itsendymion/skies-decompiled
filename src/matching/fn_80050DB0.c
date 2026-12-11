typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandTimedActorSelectionTaskData {
    u8 pad_00[0x6];
    s16 flags_06;
    u8 pad_08[0x8];
    s16 first_10;
    s16 second_12;
    s16 first_14;
    u8 selector_16;
    u8 value_17;
    u8 mode_18;
    u8 pad_19[0x3];
    u32 flags_1C;
} BattleCommandTimedActorSelectionTaskData;

typedef struct BattleCommandTimedActorSelectionTaskPayload {
    s16 timer_00;
    u8 pad_02[0x2];
    void *owner_04;
    BattleCommandTimedActorSelectionTaskData *data_08;
} BattleCommandTimedActorSelectionTaskPayload;

typedef struct BattleCommandTimedActorSelectionTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandTimedActorSelectionTaskPayload *payload_24;
} BattleCommandTimedActorSelectionTaskNode;

typedef struct BattleCommandTimedActorSelectionTaskOwnerArg {
    u8 pad_00[0x30];
    void *value_30;
} BattleCommandTimedActorSelectionTaskOwnerArg;

typedef struct BattleCommandTimedActorSelectionTaskInner {
    u8 pad_00[0x10];
    BattleCommandTimedActorSelectionTaskOwnerArg *arg_10;
    u8 pad_14[0x38];
    void *context_4C;
} BattleCommandTimedActorSelectionTaskInner;

typedef struct BattleCommandTimedActorSelectionTaskOwner {
    u8 pad_00[0x24];
    BattleCommandTimedActorSelectionTaskInner *inner_24;
} BattleCommandTimedActorSelectionTaskOwner;

typedef struct BattleCommandTimedActorSelectionTaskEntry {
    u8 pad_00[0x24];
    BattleCommandTimedActorSelectionTaskInner *inner_24;
} BattleCommandTimedActorSelectionTaskEntry;

typedef struct BattleCommandTimedActorSelectionTaskContext {
    s8 id_00;
    u8 pad_01[0xEB];
    u32 flags_EC;
} BattleCommandTimedActorSelectionTaskContext;

typedef struct BattleCommandTimedActorSelectionTaskGlobal {
    u8 pad_00[0x10];
    void *arg_10;
    u8 pad_14[0x16C];
    void *list_180;
    void *list_184;
    u8 pad_188[0x3C];
    s32 pending_1C4;
    u8 pad_1C8[0x4];
    u32 flags_1CC;
} BattleCommandTimedActorSelectionTaskGlobal;

typedef struct BattleCommandTimedActorSelectionTaskScratchContext {
    u8 pad_00[0xEC];
    u32 flags_EC;
} BattleCommandTimedActorSelectionTaskScratchContext;

typedef struct BattleCommandTimedActorSelectionTaskSequence {
    u8 pad_00[0x8];
    u32 flags_08;
    u8 pad_0C[0xC];
    s32 status_18;
    float progress_1C;
} BattleCommandTimedActorSelectionTaskSequence;

extern BattleCommandTimedActorSelectionTaskSequence battle_stage_state;
extern BattleCommandTimedActorSelectionTaskEntry *battle_character_tasks[12];
extern BattleCommandTimedActorSelectionTaskGlobal battle_state;

extern void battle_mld_add_reference(s32 arg0);
extern void battle_mld_file_id_release(s32 arg0);
extern s32 battle_characters_on_opposite_sides(s8 index, void *object);
extern void battle_match_dispatch_temporary_selectors(void *object, s32 arg1, s32 arg2, void *arg3);
extern void battle_match_dispatch_list_nodes(void *object, s32 arg1, s32 arg2, void *arg3, void *arg4);
extern void battle_actor_apply_action_event(void *object, u8 index);
extern void battle_actor_resolve_queued_actions_second(void *object);
extern void battle_character_finish_history_entry(void *object);
extern void battle_command_task_abort_check(void *object, void *state);

void battle_command_timed_actor_selection_task(BattleCommandTimedActorSelectionTaskNode *node)
{
    BattleCommandTimedActorSelectionTaskEntry *entry;
    BattleCommandTimedActorSelectionTaskPayload *payload = node->payload_24;
    s8 i;
    BattleCommandTimedActorSelectionTaskContext *entry_context;
    BattleCommandTimedActorSelectionTaskContext *owner_context;
    s32 matched;

    owner_context = (BattleCommandTimedActorSelectionTaskContext *)
        ((BattleCommandTimedActorSelectionTaskOwner *)payload->owner_04)->inner_24->context_4C;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(1);
        if ((payload->data_08->flags_1C & 0x00001000u) != 0) {
            owner_context->flags_EC |= 0x00080000U;
        }
        node->state_19 = 1;
    case 1:
        if (payload->timer_00 < payload->data_08->first_10) {
            goto tick;
        }
        node->state_19 = 3;
    case 3:
    case 4:
        for (i = 0; i < 12; i++) {
            entry = battle_character_tasks[i];

            if (entry == 0) {
                continue;
            }
            matched = 0;
            entry_context = (BattleCommandTimedActorSelectionTaskContext *)entry->inner_24->context_4C;
            switch (payload->data_08->selector_16) {
            case 0:
                if (battle_characters_on_opposite_sides(entry_context->id_00,
                                node->payload_24->owner_04) == 0) {
                    matched = 1;
                }
                break;
            case 1:
                if (battle_characters_on_opposite_sides(entry_context->id_00,
                                node->payload_24->owner_04) != 0) {
                    matched = 1;
                }
                break;
            case 2:
                if (entry_context->id_00 == owner_context->id_00) {
                    matched = 1;
                }
                break;
            case 3:
                if (entry_context->id_00 == *((s8 *)owner_context + 4)) {
                    matched = 1;
                }
                break;
            case 4:
                if (entry_context->id_00 == payload->data_08->value_17 &&
                    owner_context->id_00 != payload->data_08->value_17) {
                    matched = 1;
                }
                break;
            default:
                break;
            }
            if (matched != 0) {
                if (node->state_19 == 3 || node->state_19 == 5) {
                    BattleCommandTimedActorSelectionTaskData *data = payload->data_08;

                    if ((data->flags_1C & 0x20000000u) != 0) {
                        battle_match_dispatch_temporary_selectors(entry, data->second_12,
                                    (s16)(data->first_14 + 0x12C),
                                    ((BattleCommandTimedActorSelectionTaskOwner *)payload->owner_04)
                                        ->inner_24->arg_10->value_30);
                    } else if ((data->flags_1C & 0x8000u) != 0) {
                        if ((data->flags_1C & 0x10u) != 0) {
                            battle_match_dispatch_list_nodes(entry, data->second_12,
                                        (s16)(data->first_14 + 0x64),
                                        battle_state.arg_10, battle_state.list_184);
                        } else {
                            battle_match_dispatch_list_nodes(entry, data->second_12, data->first_14,
                                        battle_state.arg_10, battle_state.list_184);
                        }
                    } else {
                        battle_match_dispatch_list_nodes(entry, data->second_12, data->first_14,
                                    *(void **)((u8 *)&battle_state + 0x0C), battle_state.list_180);
                    }
                }
                if ((payload->data_08->flags_1C & 0x800u) != 0) {
                    if (payload->data_08->mode_18 != 0 &&
                        (node->state_19 == 3 || node->state_19 == 5)) {
                        node->state_19 = 5;
                    } else {
                        battle_actor_apply_action_event(owner_context, entry_context->id_00);
                        if ((payload->data_08->flags_1C & 0x100u) != 0) {
                            battle_actor_resolve_queued_actions_second(entry);
                        }
                    }
                }
            }
        }
        if (node->state_19 != 5) {
            node->state_19 = 0xFA;
            goto tick;
        }
        payload->timer_00 = 0;
        goto tick;
    case 5:
        if (payload->timer_00 < payload->data_08->mode_18) {
            goto tick;
        }
        node->state_19 = 4;
        goto tick;
    case 6:
        if ((battle_state.flags_1CC & 0x20u) == 0) {
            goto tick;
        }
        node->state_19 = 1;
        payload->timer_00 = payload->data_08->first_10;
        goto tick;
    case 0xF9:
        battle_mld_file_id_release(1);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        goto done;
    case 0xFA:
        battle_mld_file_id_release(1);
        battle_character_finish_history_entry(owner_context);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        goto done;
    default:
        goto tick;
    }

tick:
    payload->timer_00++;
    if ((payload->data_08->flags_06 & 0x1000) != 0) {
        battle_command_task_abort_check(payload->data_08, &node->state_19);
        goto done;
    }
    if ((payload->data_08->flags_06 & 0x2000) != 0) {
        switch (node->state_19) {
        default:
            battle_state.flags_1CC |= 0x10;
            break;
        case 1:
            break;
        }
        if ((battle_state.flags_1CC & 0x80u) != 0 &&
            (battle_state.flags_1CC & 0x20u) == 0) {
            switch (node->state_19) {
            case 1:
                node->state_19 = 6;
                break;
            }
        }
    }

done:
    ;
}
