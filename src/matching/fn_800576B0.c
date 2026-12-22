typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleCommandIconControllTaskResource {
    s8 id_00;
    u8 pad_01[0xEF];
    u32 flags_F0;
} BattleCommandIconControllTaskResource;

typedef struct BattleCommandIconControllTaskMiddle {
    u8 pad_00[0x4C];
    BattleCommandIconControllTaskResource *resource_4C;
} BattleCommandIconControllTaskMiddle;

typedef struct BattleCommandIconControllTaskActor {
    u8 pad_00[0x24];
    BattleCommandIconControllTaskMiddle *middle_24;
} BattleCommandIconControllTaskActor;

typedef struct BattleCommandIconControllTaskConfig {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 start_14;
    s16 end_16;
    u8 pad_18[0x02];
    s16 duration_1A;
    s16 action_1C;
} BattleCommandIconControllTaskConfig;

typedef struct BattleCommandIconControllTaskPayload {
    s16 frame_00;
    s16 countdown_02;
    BattleCommandIconControllTaskActor *owner_04;
    BattleCommandIconControllTaskConfig *config_08;
} BattleCommandIconControllTaskPayload;

typedef struct BattleCommandIconControllTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandIconControllTaskPayload *payload_24;
} BattleCommandIconControllTaskTask;

typedef struct BattleCommandIconControllTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandIconControllTaskGlobals;

typedef struct BattleCommandIconControllTaskGlobalInner {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleCommandIconControllTaskGlobalInner;

typedef struct BattleCommandIconControllTaskGlobalRoot {
    u8 pad_00[0x24];
    BattleCommandIconControllTaskGlobalInner *inner_24;
} BattleCommandIconControllTaskGlobalRoot;

extern BattleCommandIconControllTaskGlobals battle_state;
extern BattleCommandIconControllTaskGlobalRoot *battle_debug_root;
extern s16 battle_slot_wait_bits;
extern BattleCommandIconControllTaskActor *battle_character_tasks[];

extern void battle_status_window_dispatch_gated(u8 index, s16 duration);
extern void battle_status_window_show_or_hide_gated(u8 index, s32 state);
extern void battle_slot_set_activity_mode_guarded(s32 id, s8 mode, s32 action, s32 enabled);
extern void battle_actor_mask_set_low(void);
extern void battle_actor_resolve_queued_actions(BattleCommandIconControllTaskActor *actor, s32 clear_flag, s32 duration);
extern s16 battle_slot_activity_mode(s16 id);
extern void battle_actor_mask_clear_low(void);
extern void battle_status_window_set_step_gated(u8 index, s32 state);
extern int battle_command_task_abort_check(BattleCommandIconControllTaskConfig *config, u8 *state);

static inline void mark_actor(BattleCommandIconControllTaskActor *actor) {
    if (actor != 0) {
        BattleCommandIconControllTaskResource *actor_resource = actor->middle_24->resource_4C;
        actor_resource->flags_F0 |= 0x00800000U;
    }
}

static inline void begin_actor_transition(BattleCommandIconControllTaskActor *actor,
                                          BattleCommandIconControllTaskPayload *payload) {
    if (actor != 0) {
        BattleCommandIconControllTaskResource *actor_resource = actor->middle_24->resource_4C;
        if ((actor_resource->flags_F0 & 0x08000000) != 0) {
            battle_actor_resolve_queued_actions(actor, 0, payload->config_08->duration_1A);
        }
    }
}

void battle_command_icon_controll_task(BattleCommandIconControllTaskTask *task) {
    BattleCommandIconControllTaskResource *actor_resource;
    s16 i;
    BattleCommandIconControllTaskResource *resource;
    BattleCommandIconControllTaskPayload *payload = task->payload_24;

    resource = payload->owner_04->middle_24->resource_4C;

    if (battle_debug_root != 0 && (battle_debug_root->inner_24->flags_3C & 0x10) == 0) {
        task->state_19 = 0xFA;
        return;
    }

    switch (task->state_19) {
    case 0:
        if ((payload->config_08->flags_10 & 0x20000000) == 0 &&
            (payload->config_08->flags_10 & 0x40000000) == 0) {
            s16 slot;
            for (slot = 0; slot < 12; slot++) {
                BattleCommandIconControllTaskActor *actor = battle_character_tasks[slot];
                if (actor != 0) {
                    mark_actor(actor);
                }
            }
        }
        task->state_19 = 2;
        /* fall through */
    case 2:
        if ((payload->config_08->flags_10 & 0x20000000) != 0) {
            BattleCommandIconControllTaskResource *owner_resource =
                payload->owner_04->middle_24->resource_4C;

            if ((payload->config_08->flags_10 & 0x80000000) != 0) {
                battle_slot_wait_bits |= 1 << owner_resource->id_00;
            }
            if (payload->frame_00 >= payload->config_08->start_14) {
                battle_status_window_dispatch_gated(owner_resource->id_00, payload->config_08->duration_1A);
                task->state_19 = 3;
            } else {
                battle_status_window_show_or_hide_gated(owner_resource->id_00, 0);
            }
            break;
        }

        if ((payload->config_08->flags_10 & 0x40000000) != 0) {
            if (payload->frame_00 == payload->config_08->start_14) {
                s16 action = payload->config_08->action_1C;
                if (action != 0) {
                    battle_slot_set_activity_mode_guarded(resource->id_00, 2, action, 1);
                } else {
                    battle_status_window_show_or_hide_gated(resource->id_00, 0);
                }
            }
            break;
        }

        if (payload->frame_00 >= payload->config_08->start_14 &&
            payload->frame_00 <= payload->config_08->end_16 &&
            (payload->config_08->flags_10 & 0x80000000) != 0) {
            battle_actor_mask_set_low();
        }

        if (payload->frame_00 == payload->config_08->start_14) {
            s16 slot;
            for (slot = 0; slot < 12; slot++) {
                BattleCommandIconControllTaskActor *actor = battle_character_tasks[slot];
                if (actor != 0) {
                    begin_actor_transition(actor, payload);
                }
            }
        } else if (payload->frame_00 == payload->config_08->end_16) {
            task->state_19 = 0xFA;
            for (i = 0; i < 12; i++) {
                BattleCommandIconControllTaskActor *actor = battle_character_tasks[i];
                if (actor != 0) {
                    if (actor != 0) {
                        actor_resource = actor->middle_24->resource_4C;
                        if ((actor_resource->flags_F0 & 0x08000000) != 0) {
                            s16 action = payload->config_08->action_1C;
                            if (action != 0) {
                                battle_slot_set_activity_mode_guarded(actor_resource->id_00, 2, action, 1);
                            } else {
                                battle_status_window_show_or_hide_gated(actor_resource->id_00, 0);
                            }
                        }
                        actor_resource->flags_F0 &= ~0x08000000U;
                    }
                }
            }
            if ((payload->config_08->flags_10 & 0x80000000) != 0) {
                battle_actor_mask_clear_low();
            }
        }
        break;
    case 3:
        if ((payload->config_08->flags_10 & 0x80000000) != 0) {
            battle_slot_wait_bits |= 1 << resource->id_00;
        }
        if (payload->frame_00 >= payload->config_08->end_16) {
            if (payload->config_08->action_1C != 0) {
                task->state_19 = 4;
            } else {
                if ((payload->config_08->flags_10 & 0x80000000) != 0) {
                    battle_slot_wait_bits &= ~(1 << resource->id_00);
                }
                battle_status_window_show_or_hide_gated(resource->id_00, 0);
                task->state_19 = 0xFA;
            }
        }
        break;
    case 4:
        if (battle_slot_activity_mode(resource->id_00) == 3) {
            break;
        }
        battle_slot_set_activity_mode_guarded(resource->id_00, 2, payload->config_08->action_1C, 1);
        payload->countdown_02 = payload->config_08->action_1C;
        task->state_19 = 5;
        /* fall through */
    case 5:
        if (payload->countdown_02 == 0) {
            if ((payload->config_08->flags_10 & 0x80000000) != 0) {
                battle_slot_wait_bits &= ~(1 << resource->id_00);
            }
            task->state_19 = 0xFA;
        } else {
            payload->countdown_02--;
        }
        break;
    case 0xF9:
        battle_slot_wait_bits &= ~(1 << resource->id_00);
        battle_actor_mask_clear_low();
        battle_status_window_set_step_gated(resource->id_00, 1);
        resource->flags_F0 &= ~0x00800000U;
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    case 0xFA:
        if (battle_slot_activity_mode(resource->id_00) != 3) {
            battle_status_window_set_step_gated(resource->id_00, 1);
            task->flags_18 |= 0x40;
            battle_state.pending_1C4--;
        }
        return;
    }

    payload->frame_00++;
    battle_command_task_abort_check(payload->config_08, &task->state_19);
}
