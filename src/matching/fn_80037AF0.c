typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleFieldTransitionTaskStats {
    u8 pad_00[4];
    u32 count_04;
} BattleFieldTransitionTaskStats;

typedef struct BattleFieldTransitionTaskActor {
    s8 index_00;
    u8 pad_01[0x5B];
    BattleFieldTransitionTaskStats *stats_5C;
    u8 pad_60[8];
    f32 limit_68;
} BattleFieldTransitionTaskActor;

typedef struct BattleFieldTransitionTaskState {
    u8 pad_00[0x4C];
    BattleFieldTransitionTaskActor *actor_4C;
} BattleFieldTransitionTaskState;

typedef struct BattleFieldTransitionTaskObject {
    u8 pad_00[0x24];
    BattleFieldTransitionTaskState *state_24;
} BattleFieldTransitionTaskObject;

typedef struct BattleFieldTransitionTaskPayload {
    s16 counter_00;
    s16 timer_02;
    u8 pad_04[4];
    BattleFieldTransitionTaskObject *owner_08;
} BattleFieldTransitionTaskPayload;

typedef struct BattleFieldTransitionTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleFieldTransitionTaskPayload *payload_24;
} BattleFieldTransitionTaskTask;

typedef struct BattleFieldTransitionTaskController {
    u8 pad_00[8];
    u32 flags_08;
} BattleFieldTransitionTaskController;

typedef struct BattleFieldTransitionTaskGlobal {
    u8 pad_00[0x1C8];
    s16 field_1C8;
    s16 field_1CA;
    u32 flags_1CC;
} BattleFieldTransitionTaskGlobal;

typedef struct BattleFieldTransitionTaskCamera {
    u8 pad_00[0x48];
    u32 flags_48;
} BattleFieldTransitionTaskCamera;

extern BattleFieldTransitionTaskController *pad_record_table[];
extern BattleFieldTransitionTaskGlobal battle_state;
extern BattleFieldTransitionTaskCamera battle_camera_globals;
extern s32 screen_fading;
extern f32 fade_level;
extern s32 current_battle_phase;

extern s32 battle_character_is_acting(s32 index, BattleFieldTransitionTaskObject *owner);
extern void fade_restart(void);
extern void fade_start_to_black(f32 value);
extern void battle_gauge_request_snap(void);
extern s32 battle_frame_counter_phase(void);
extern void battle_gauge_step_animator(void);
extern void battle_slots_reset_from_snapshot(void);
extern void fade_start_from_black(f32 value);
extern void battle_draw_flat_rectangle(f32 a, f32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void fade_request_step_flag(void);
extern s32 battle_resources_ready(void);

/* Shared clear of the four low state flags. */
static inline void fn_80037AF0_clear_flags(void)
{
    battle_state.flags_1CC &= ~0x80;
    battle_state.flags_1CC &= ~0x40;
    battle_state.flags_1CC &= ~0x20;
    battle_state.flags_1CC &= ~0x10;
}

void battle_field_transition_task(BattleFieldTransitionTaskTask *task)
{
    BattleFieldTransitionTaskPayload *payload;
    BattleFieldTransitionTaskActor *actor;

    payload = task->payload_24;
    actor = task->payload_24->owner_08->state_24->actor_4C;
    switch (task->state_19) {
    case 0:
        if (payload->counter_00 >= 5) {
            task->state_19 = 1;
        }
        break;
    case 1:
        if ((pad_record_table[0]->flags_08 & 0x1000) || payload->counter_00 == battle_state.field_1CA) {
            battle_state.flags_1CC |= 0x80;
            battle_state.field_1C8 = payload->counter_00;
            task->state_19 = 2;
        } else if (battle_character_is_acting(actor->index_00, task->payload_24->owner_08) == 0 ||
                   (battle_state.flags_1CC & 0x10) ||
                   actor->limit_68 > 2.0f * (((f32)actor->stats_5C->count_04 - 1.0f) / 3.0f)) {
            task->state_19 = 7;
        }
        break;
    case 2:
        if (battle_state.flags_1CC & 0x10) {
            fn_80037AF0_clear_flags();
            battle_state.field_1C8 = 0;
            task->state_19 = 7;
        } else {
            task->state_19 = 3;
            fade_restart();
            fade_start_to_black(10.0f);
            screen_fading = 1;
            fade_level = 0.0f;
        }
        break;
    case 3:
        if (payload->timer_02 > 10) {
            if (screen_fading == 0) {
                payload->timer_02 = 0;
                task->state_19 = 4;
                battle_state.flags_1CC |= 0x40;
                actor->limit_68 = (f32)actor->stats_5C->count_04 - 1.0f;
                battle_gauge_request_snap();
                switch (battle_frame_counter_phase()) {
                case 3:
                    battle_gauge_step_animator();
                    break;
                }
            }
        } else {
            payload->timer_02++;
        }
        break;
    case 4:
        if (payload->timer_02 > 3) {
            battle_slots_reset_from_snapshot();
            task->state_19 = 5;
            battle_camera_globals.flags_48 |= 0x20000000;
            fade_start_from_black(20.0f);
            screen_fading = 1;
        } else {
            payload->timer_02++;
        }
        battle_draw_flat_rectangle(8.0f, -1.0f, 0, 0, 0x50, 4, 0xFF);
        break;
    case 5:
        if (screen_fading == 0) {
            fade_request_step_flag();
            battle_state.flags_1CC |= 0x20;
            task->state_19 = 6;
        }
        break;
    case 6:
        if (battle_resources_ready() != 0 && current_battle_phase != 4) {
            battle_camera_globals.flags_48 &= ~0x20000000;
            if (battle_character_is_acting(actor->index_00, task->payload_24->owner_08) == 0 ||
                !(battle_state.flags_1CC & 0x80) || current_battle_phase == 3 || current_battle_phase == 7 ||
                current_battle_phase == 1) {
                task->state_19 = 7;
                battle_state.field_1C8 = 0;
                fn_80037AF0_clear_flags();
            }
        }
        break;
    case 7:
        task->flags_18 |= 0x40;
        return;
    }
    payload->counter_00++;
}
