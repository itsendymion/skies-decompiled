typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RenderState {
    u8 pad_000[0x18];
    s16 field_018;
    s16 field_01A;
    u8 pad_01C[0xD0];
    u32 flags_0EC;
    u8 pad_0F0[0x64];
    void *resource_154;
    void *resource_158;
    u8 pad_15C[0x13C];
    void *resource_298;
} RenderState;

typedef struct ActorPayload {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[0x38];
    RenderState *render_4C;
} ActorPayload;

typedef struct Actor {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    ActorPayload *payload_24;
} Actor;

typedef struct LimitRecord {
    u8 pad_00[0x14];
    s16 limit_14;
} LimitRecord;

typedef struct Payload {
    u8 pad_00[4];
    s16 counter_04;
    u8 flags_06;
    s8 selection_07;
    s8 entries_08[0x20];
    s32 resource_28;
    s32 resource_2C;
    Actor *actor_30;
    LimitRecord *limit_34;
} Payload;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

typedef struct Globals {
    u8 pad_000[0x6C];
    u32 flags_06C;
    u8 pad_070[4];
    u32 size_074;
    u8 pad_078[4];
    void *resource_07C;
    u8 pad_080[4];
    char name_084[0x20];
    u8 pad_0A4[0x120];
    s32 pending_1C4;
} Globals;

extern Globals battle_state;
extern s32 *battle_resource_registry;
extern char battle_sample_bank_strings[];
__declspec(section ".sdata2") extern const char battle_command_crew_waza_format[];

extern s32 sound_effect_play(s32, s32, s32);
extern void sound_request_stop_by_id(s32);
extern void sound_track_load_and_wait(void *, void *, s32);
extern void battle_actor_mask_set_low(void);
extern void battle_actor_mask_clear_low(void);
extern void battle_character_finish_history_entry(void *);
extern void battle_stv_load_task_create_indexed(s32, s32);
extern void battle_stv_load_task_create_default(void);
extern void battle_stv_release_cached_bank(void);
extern s16 battle_resources_pending_total(s32);
extern void battle_resources_sweep_pending(void);
extern s32 fn_8025CB24(char *, const char *, ...);
extern void battle_character_attach_records(const char *, const char *);
extern void *battle_record_table_find_named_payload(const char *);
extern void battle_archive_load_all_models(void *);
extern void arena_free_list0_clone(void *);
extern Actor *battle_character_find_by_id_or_first(s32);
extern void battle_character_remove_from_registry(Actor *);
extern void battle_resource_node_drop_reference(void *, s32);
extern void battle_match_dispatch_list_nodes(Actor *, s32, s32, void *, void *);
extern void battle_objects_apply_side_mode(Actor *, s32);
extern void battle_effect_broadcast_to_related(s32, s32, Actor *, s32, s32);
extern void battle_status_window_reset_forward(void);
extern void battle_crew_active_selectors_ordered(s8 *);
extern void battle_crew_resources_register(s32 *, s8 *, s8);

void battle_command_crew_waza_task(Task *task) {
    char *strings = battle_sample_bank_strings;
    Payload *payload = task->payload_24;
    RenderState *render = payload->actor_30->payload_24->render_4C;

    switch (task->state_19) {
    case 0:
        payload->resource_28 = sound_effect_play(3, 3, 0);
        battle_actor_mask_set_low();
        battle_state.flags_06C &= ~0x01000000u;
        battle_state.flags_06C |= 0x00020000u;
        render->flags_0EC |= 0x00080000u;
        if (payload->counter_04 > payload->limit_34->limit_14) {
            task->state_19 = 1;
        }
        break;
    case 1:
        battle_crew_active_selectors_ordered(payload->entries_08);
        if (payload->entries_08[payload->selection_07] >= 0) {
            battle_crew_resources_register(battle_resource_registry, payload->entries_08, 0);
            task->state_19 = 3;
        }
        break;
    case 3:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            battle_stv_load_task_create_indexed((s8)(payload->entries_08[0] + 1), -1);
            task->state_19 = 4;
        }
        break;
    case 4:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            s32 ready = 0;
            if (payload->selection_07 == 0) {
                if (battle_resources_pending_total(1) == 0) {
                    ready = 1;
                    battle_resources_sweep_pending();
                }
            } else {
                ready = 1;
            }
            if (ready != 0) {
                char name[0x0C];
                void *resource;
                fn_8025CB24(name, battle_command_crew_waza_format,
                            payload->entries_08[payload->selection_07] + 1);
                battle_character_attach_records(strings + 0x64, name);
                fn_8025CB24(name, strings + 0x4C,
                            payload->entries_08[payload->selection_07] + 1);
                resource = battle_record_table_find_named_payload(name);
                if (resource != 0) {
                    battle_archive_load_all_models(resource);
                    arena_free_list0_clone(resource);
                }
                task->state_19 = 5;
                if (payload->resource_28 != 0) {
                    sound_request_stop_by_id(payload->resource_28);
                }
            }
        }
        break;
    case 5:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            Actor *actor;
            RenderState *state;
            battle_reload_sample_banks(payload);
            battle_state.flags_06C &= ~0x0E000000u;
            if (payload->selection_07 == 0 &&
                payload->entries_08[payload->selection_07 + 1] >= 0) {
                battle_state.flags_06C |= 0x08000000u;
            } else if (payload->selection_07 != 0) {
                battle_state.flags_06C |= 0x04000000u;
            }
            actor = battle_character_find_by_id_or_first(13);
            state = actor->payload_24->render_4C;
            state->field_018 = 24;
            state->field_01A = 60;
            state->flags_0EC |= 0x40000000u;
            task->state_19 = 6;
        }
        break;
    case 6:
        if (battle_resources_pending_total(1) != 0) {
            battle_state.flags_06C |= 0x01000000u;
            payload->selection_07++;
            if (payload->entries_08[payload->selection_07] >= 0) {
                battle_crew_resources_register(battle_resource_registry,
                            payload->entries_08 + payload->selection_07, 0);
            } else {
                battle_crew_resources_register(battle_resource_registry, payload->entries_08, 1);
            }
            task->state_19 = 7;
        }
        break;
    case 7:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            s8 value = payload->entries_08[payload->selection_07];
            if (value < 0) {
                battle_stv_load_task_create_indexed(26, -1);
            } else if (payload->entries_08[payload->selection_07 - 1] < 11 &&
                       value >= 11) {
                battle_stv_load_task_create_indexed((s8)(value + 1), 101);
            } else {
                battle_stv_load_task_create_indexed((s8)(value + 1), -1);
            }
            task->state_19 = 8;
        }
        break;
    case 8:
        {
            Actor *actor = battle_character_find_by_id_or_first(13);
            RenderState *state = actor->payload_24->render_4C;
            state->flags_0EC &= ~0x40000000u;
            battle_state.flags_06C &= ~0x01000000u;
            if (battle_resources_pending_total(1) == 0) {
                actor = battle_character_find_by_id_or_first(13);
                state = actor->payload_24->render_4C;
                battle_character_remove_from_registry(actor);
                battle_resource_node_drop_reference(actor->payload_24->field_10, 1);
                if (state->resource_154 != 0) arena_free_list0_clone(state->resource_154);
                if (state->resource_158 != 0) arena_free_list0_clone(state->resource_158);
                if (state->resource_298 != 0) arena_free_list0_clone(state->resource_298);
                arena_free_list0_clone(state);
                actor->flags_18 |= 0x40;
                battle_resources_sweep_pending();
                if (payload->entries_08[payload->selection_07] >= 0) {
                    task->state_19 = 4;
                } else {
                    task->state_19 = 10;
                    if (payload->resource_2C != 0) {
                        sound_request_stop_by_id(payload->resource_2C);
                    }
                }
            }
        }
        break;
    case 10:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            void *resource = battle_record_table_find_named_payload(strings + 0x70);
            if (resource != 0) {
                battle_archive_load_all_models(resource);
                arena_free_list0_clone(resource);
            }
            if (payload->actor_30 != 0) {
                s16 i;
                battle_match_dispatch_list_nodes(payload->actor_30, 30, 30,
                            *(void **)((u8 *)payload->actor_30->payload_24->field_10 + 0x30),
                            render->resource_298);
                for (i = 0; i < 22; i++) {
                    if (payload->entries_08[i] < 0) break;
                    if (payload->entries_08[i] < 11) payload->flags_06 |= 1;
                    if (payload->entries_08[i] >= 11) payload->flags_06 |= 2;
                }
                if (payload->flags_06 & 1) {
                    task->state_19 = 15;
                } else {
                    task->state_19 = 19;
                }
            } else {
                task->state_19 = 24;
            }
        }
        break;
    case 15:
        if (battle_resources_pending_total(1) != 0) {
            if (payload->flags_06 & 2) {
                if (battle_state.resource_07C != 0) {
                    if (payload->resource_28 != 0) sound_request_stop_by_id(payload->resource_28);
                    sound_track_load_and_wait(battle_state.name_084,
                                battle_state.resource_07C,
                                (battle_state.size_074 + 31) & ~31);
                    payload->resource_28 = sound_effect_play(3, 3, 1);
                    battle_state.resource_07C = 0;
                    battle_state.size_074 = 0;
                }
            } else if (battle_state.resource_07C != 0) {
                if (payload->resource_28 != 0) sound_request_stop_by_id(payload->resource_28);
                sound_track_load_and_wait(battle_state.name_084,
                            battle_state.resource_07C,
                            (battle_state.size_074 + 31) & ~31);
                payload->resource_28 = sound_effect_play(3, 3, 0);
                battle_state.resource_07C = 0;
                battle_state.size_074 = 0;
            }
            battle_state.flags_06C |= 0x01000000u;
            battle_crew_resources_register(battle_resource_registry, payload->entries_08, 2);
            task->state_19 = 17;
        }
        break;
    case 17:
        battle_state.flags_06C &= ~0x01000000u;
        if ((battle_state.flags_06C & 0x80000000u) == 0 &&
            battle_resources_pending_total(1) == 0) {
            void *resource;
            battle_state.flags_06C &= ~0x0E000000u;
            battle_objects_apply_side_mode(payload->actor_30, 1);
            battle_resources_sweep_pending();
            resource = battle_record_table_find_named_payload(strings + 0x7C);
            if (resource != 0) {
                battle_archive_load_all_models(resource);
                arena_free_list0_clone(resource);
            }
            battle_match_dispatch_list_nodes(payload->actor_30, 30, 31,
                        *(void **)((u8 *)payload->actor_30->payload_24->field_10 + 0x30),
                        render->resource_298);
            battle_effect_broadcast_to_related(24, 60, payload->actor_30, 0, 0);
            if (payload->flags_06 & 2) {
                task->state_19 = 19;
            } else {
                task->state_19 = 18;
            }
        }
        break;
    case 18:
        if (battle_resources_pending_total(1) != 0) {
            battle_state.flags_06C |= 0x01000000u;
            task->state_19 = 23;
        }
        break;
    case 19:
        if (battle_resources_pending_total(1) != 0) {
            if ((payload->flags_06 & 1) == 0 && battle_state.resource_07C != 0) {
                if (payload->resource_28 != 0) sound_request_stop_by_id(payload->resource_28);
                sound_track_load_and_wait(battle_state.name_084,
                            battle_state.resource_07C,
                            (battle_state.size_074 + 31) & ~31);
                payload->resource_28 = sound_effect_play(3, 3, 2);
                battle_state.resource_07C = 0;
                battle_state.size_074 = 0;
            }
            battle_state.flags_06C |= 0x01000000u;
            battle_crew_resources_register(battle_resource_registry, payload->entries_08, 3);
            task->state_19 = 21;
        }
        break;
    case 21:
        battle_state.flags_06C &= ~0x01000000u;
        if ((battle_state.flags_06C & 0x80000000u) == 0 &&
            battle_resources_pending_total(1) == 0) {
            void *resource;
            battle_status_window_reset_forward();
            battle_state.flags_06C &= ~0x0E000000u;
            battle_resources_sweep_pending();
            battle_objects_apply_side_mode(payload->actor_30, 0);
            resource = battle_record_table_find_named_payload(strings + 0x88);
            if (resource != 0) {
                battle_archive_load_all_models(resource);
                arena_free_list0_clone(resource);
            }
            battle_match_dispatch_list_nodes(payload->actor_30, 30, 32,
                        *(void **)((u8 *)payload->actor_30->payload_24->field_10 + 0x30),
                        render->resource_298);
            battle_effect_broadcast_to_related(24, 60, payload->actor_30, 1, 0);
            task->state_19 = 22;
        }
        break;
    case 22:
        if (battle_resources_pending_total(1) != 0) {
            battle_state.flags_06C |= 0x01000000u;
            task->state_19 = 23;
        }
        break;
    case 23:
        if (battle_resources_pending_total(1) == 0) {
            battle_resources_sweep_pending();
            task->state_19 = 24;
            battle_stv_load_task_create_default();
            task->state_19 = 11;
        }
        break;
    case 11:
        if ((battle_state.flags_06C & 0x80000000u) == 0) {
            if (payload->resource_28 != 0) sound_request_stop_by_id(payload->resource_28);
            if (payload->resource_2C != 0) sound_request_stop_by_id(payload->resource_2C);
            battle_stv_release_cached_bank();
            task->state_19 = 24;
        }
        break;
    case 24:
        battle_actor_mask_clear_low();
        battle_state.flags_06C &= ~0x00020000u;
        battle_character_finish_history_entry(render);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->counter_04++;
}
