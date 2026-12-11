typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandRangeFadeTaskActor {
    s8 id;
    u8 pad_01[0xEF];
    u32 flags_F0;
    u8 pad_F4[0x70];
    f32 value_164;
} BattleCommandRangeFadeTaskActor;

typedef struct BattleCommandRangeFadeTaskPayload {
    u8 pad_00[0x4C];
    BattleCommandRangeFadeTaskActor *actor_4C;
} BattleCommandRangeFadeTaskPayload;

typedef struct BattleCommandRangeFadeTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 phase_19;
    u8 pad_1A[10];
    void *payload_24;
} BattleCommandRangeFadeTaskTask;

typedef struct BattleCommandRangeFadeTaskConfig {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 start1_14;
    s16 duration1_16;
    s16 start2_18;
    s16 duration2_1A;
    u16 mode_1C;
    s16 arg_1E;
    u32 pad_20;
    f32 radius_24;
} BattleCommandRangeFadeTaskConfig;

typedef struct BattleCommandRangeFadeTaskState {
    u16 frame_00;
    u16 pad_02;
    BattleCommandRangeFadeTaskTask *owner_04;
    f32 step2_08;
    f32 step1_0C;
    s8 ids_10[13];
    s8 count_1D;
    u16 pad_1E;
    BattleCommandRangeFadeTaskConfig *config_20;
} BattleCommandRangeFadeTaskState;

typedef struct BattleCommandRangeFadeTaskGlobals {
    u8 pad_00[0x1C4];
    int count_1C4;
} BattleCommandRangeFadeTaskGlobals;

extern BattleCommandRangeFadeTaskTask *battle_character_tasks[12];
extern BattleCommandRangeFadeTaskGlobals battle_state;
extern const f32 lbl_803487D8;
extern const f32 lbl_803487DC;
extern const f32 lbl_803487E0;

extern int battle_object_is_ma_model(BattleCommandRangeFadeTaskTask *task);
extern int battle_area_query_dispatch(BattleCommandRangeFadeTaskTask *owner, int id, int arg, int a, int b, int mode, f32 radius);
extern int battle_characters_on_opposite_sides(u8 id, BattleCommandRangeFadeTaskTask *owner);
extern void battle_command_task_abort_check(BattleCommandRangeFadeTaskConfig *config, u8 *phase);

void battle_command_range_fade_task(BattleCommandRangeFadeTaskTask *task)
{
    BattleCommandRangeFadeTaskState *state = task->payload_24;
    BattleCommandRangeFadeTaskActor *self = ((BattleCommandRangeFadeTaskPayload *)state->owner_04->payload_24)->actor_4C;
    f32 delta = lbl_803487D8;
    s16 i;
    s16 j;
    s16 count = 0;
    int selected = 0;
    BattleCommandRangeFadeTaskActor *actor;

    switch (task->phase_19) {
    case 0:
        for (i = 0; i < 12; i++) {
            if (battle_character_tasks[i] && !battle_object_is_ma_model(battle_character_tasks[i])) {
                actor = ((BattleCommandRangeFadeTaskPayload *)battle_character_tasks[i]->payload_24)->actor_4C;
                switch (state->config_20->mode_1C) {
                case 0:
                    selected = battle_area_query_dispatch(state->owner_04, actor->id, state->config_20->arg_1E, 0, 0, 0, lbl_803487D8);
                    break;
                case 1:
                    selected = battle_area_query_dispatch(state->owner_04, actor->id, 0, 0, 0, 3, state->config_20->radius_24);
                    break;
                }
                if (selected) {
                    if (state->config_20->flags_10 & 0x10000000) {
                        selected = 0;
                    }
                } else {
                    if (state->config_20->flags_10 & 0x10000000) {
                        selected = 1;
                    }
                }
                if (selected) {
                    if (!(state->config_20->flags_10 & 0x80000000) && !battle_characters_on_opposite_sides((u8)actor->id, state->owner_04)) {
                        selected = 0;
                    }
                    if (!(state->config_20->flags_10 & 0x40000000) && battle_characters_on_opposite_sides((u8)actor->id, state->owner_04)) {
                        selected = 0;
                    }
                }
                if (actor->id == self->id) {
                    selected = 0;
                }
                if (selected) {
                    state->ids_10[count++] = actor->id;
                }
            }
        }
        state->count_1D = count;
        task->phase_19 = 1;
    case 1:
        if (state->frame_00 >= state->config_20->start2_18 && state->config_20->duration2_1A != 0) {
            if (state->frame_00 == state->config_20->start2_18) {
                state->step2_08 = lbl_803487DC / state->config_20->duration2_1A;
            }
            if (state->frame_00 < state->config_20->start2_18 + state->config_20->duration2_1A) {
                delta = state->step2_08;
            }
        } else if (state->frame_00 >= state->config_20->start1_14 && state->config_20->duration1_16 != 0) {
            if (state->frame_00 == state->config_20->start1_14) {
                state->step1_0C = lbl_803487E0 / state->config_20->duration1_16;
            }
            if (state->frame_00 < state->config_20->start1_14 + state->config_20->duration1_16) {
                delta = state->step1_0C;
            }
        }
        if (state->frame_00 >= state->config_20->start1_14 + state->config_20->duration1_16 &&
            state->frame_00 >= state->config_20->start2_18 + state->config_20->duration2_1A) {
            task->phase_19 = 250;
            for (i = 0; i < 12; i++) {
                if (battle_character_tasks[i] && !battle_object_is_ma_model(battle_character_tasks[i])) {
                    actor = ((BattleCommandRangeFadeTaskPayload *)battle_character_tasks[i]->payload_24)->actor_4C;
                    for (j = 0; j < state->count_1D; j++) {
                        if (state->ids_10[j] == actor->id) {
                            actor->flags_F0 &= ~0x80000000u;
                        }
                    }
                }
            }
        }
        if (delta != lbl_803487D8) {
            for (i = 0; i < 12; i++) {
                if (battle_character_tasks[i] && !battle_object_is_ma_model(battle_character_tasks[i])) {
                    actor = ((BattleCommandRangeFadeTaskPayload *)battle_character_tasks[i]->payload_24)->actor_4C;
                    if (actor->value_164 > 0.0f) {
                        actor->value_164 = 0.0f;
                    }
                    for (j = 0; j < state->count_1D; j++) {
                        if (state->ids_10[j] == actor->id) {
                            actor->value_164 += delta;
                            actor->flags_F0 |= 0x80000000u;
                        }
                    }
                    if (actor->value_164 <= lbl_803487E0) {
                        actor->value_164 = lbl_803487E0;
                    } else if (actor->value_164 > lbl_803487D8) {
                        actor->value_164 = lbl_803487D8;
                    }
                }
            }
        }
        break;
    case 249:
    case 250:
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    }
    state->frame_00++;
    battle_command_task_abort_check(state->config_20, &task->phase_19);
}
