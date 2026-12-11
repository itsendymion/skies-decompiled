typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandSetPauseTaskConfig {
    u8 pad_00[0x14];
    s16 action_14[10];
    s16 frame_28[10];
} BattleCommandSetPauseTaskConfig;

typedef struct BattleCommandSetPauseTaskInner {
    u8 pad_00[6];
    s16 kind_06;
    u8 pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
} BattleCommandSetPauseTaskInner;

typedef struct BattleCommandSetPauseTaskRecord {
    u8 pad_00[0x30];
    void *field_30;
} BattleCommandSetPauseTaskRecord;

typedef struct BattleCommandSetPauseTaskOuter {
    u8 pad_00[0x10];
    BattleCommandSetPauseTaskRecord *record_10;
    u8 pad_14[0x38];
    BattleCommandSetPauseTaskInner *inner_4C;
} BattleCommandSetPauseTaskOuter;

typedef struct BattleCommandSetPauseTaskObject {
    u8 pad_00[0x24];
    BattleCommandSetPauseTaskOuter *outer_24;
} BattleCommandSetPauseTaskObject;

typedef struct BattleCommandSetPauseTaskData {
    s16 timer_00;
    s16 end_02;
    BattleCommandSetPauseTaskObject *source_04;
    BattleCommandSetPauseTaskObject *actor_08;
    BattleCommandSetPauseTaskInner *inner_0C;
    BattleCommandSetPauseTaskConfig *config_10;
} BattleCommandSetPauseTaskData;

typedef struct BattleCommandSetPauseTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandSetPauseTaskData *data_24;
} BattleCommandSetPauseTaskTask;

extern u8 battle_state[];

extern BattleCommandSetPauseTaskObject *battle_character_resolve_partner(BattleCommandSetPauseTaskObject *object);
extern s32 battle_character_start_action_motion(BattleCommandSetPauseTaskObject *object, s16 action, s16 slot);
extern void battle_match_dispatch_entries_temporary(BattleCommandSetPauseTaskObject *object, s16 action, s16 slot, s32 kind, s32 mode, void *arg);
extern void battle_command_task_abort_check(BattleCommandSetPauseTaskConfig *config, u8 *state);

void battle_command_set_pause_task(BattleCommandSetPauseTaskTask *task) {
    BattleCommandSetPauseTaskData *d = task->data_24;
    BattleCommandSetPauseTaskInner *inner;
    BattleCommandSetPauseTaskObject *actor;
    s16 action;
    s16 frame;
    s16 i;

    switch (task->state_19) {
    case 0:
        for (i = 0; i < 10; i++) {
            if (d->config_10->frame_28[i] == 0) {
                if (i == 0) {
                    task->state_19 = 0xFA;
                    return;
                }
                d->end_02 = d->config_10->frame_28[i - 1];
                break;
            }
        }
        if (i == 10) {
            d->end_02 = d->config_10->frame_28[i - 1];
        }
        d->actor_08 = battle_character_resolve_partner(d->source_04);
        d->inner_0C = d->actor_08->outer_24->inner_4C;
        task->state_19 = 1;
    case 1:
        if (d->timer_00 > d->end_02 || d->inner_0C->kind_06 == 0xE) {
            task->state_19 = 0xFA;
        } else {
            for (i = 0; i < 10; i++) {
                frame = d->config_10->frame_28[i];
                if (frame != 0 && d->timer_00 == frame) {
                    d->inner_0C->flags_EC |= 1;
                    if (battle_character_start_action_motion(d->actor_08, d->config_10->action_14[i], -1) == 0) {
                        d->inner_0C->flags_EC &= ~1U;
                    } else {
                        actor = d->actor_08;
                        action = d->config_10->action_14[i];
                        inner = actor->outer_24->inner_4C;
                        inner->flags_F0 |= 8;
                        battle_match_dispatch_entries_temporary(actor, action, 0, 0xE, 3, actor->outer_24->record_10->field_30);
                        if ((inner->flags_F0 & 0x800) == 0) {
                            if (action == 0xE && (inner->flags_EC & 0x100) == 0) {
                                action = 0x20;
                            }
                            battle_match_dispatch_entries_temporary(actor, action, 0, 0x36, 3, actor->outer_24->record_10->field_30);
                        }
                    }
                }
            }
        }
        break;
    case 0xF9:
    case 0xFA:
        task->flags_18 |= 0x40;
        (*(s32 *)(battle_state + 0x1C4))--;
        return;
    }
    d->timer_00++;
    battle_command_task_abort_check(d->config_10, &task->state_19);
}
