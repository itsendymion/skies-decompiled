typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80054B74Config {
    u8 pad_00[0x14];
    s16 action_14[10];
    s16 slot_28[10];
    s16 frame_3C[10];
} Fn80054B74Config;

typedef struct Fn80054B74Inner {
    u8 pad_00[6];
    s16 kind_06;
    u8 pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
} Fn80054B74Inner;

typedef struct Fn80054B74Record {
    u8 pad_00[0x30];
    void *field_30;
} Fn80054B74Record;

typedef struct Fn80054B74Outer {
    u8 pad_00[0x10];
    Fn80054B74Record *record_10;
    u8 pad_14[0x38];
    Fn80054B74Inner *inner_4C;
} Fn80054B74Outer;

typedef struct Fn80054B74Object {
    u8 pad_00[0x24];
    Fn80054B74Outer *outer_24;
} Fn80054B74Object;

typedef struct Fn80054B74Data {
    s16 timer_00;
    s16 end_02;
    Fn80054B74Object *source_04;
    Fn80054B74Object *actor_08;
    Fn80054B74Inner *inner_0C;
    Fn80054B74Config *config_10;
} Fn80054B74Data;

typedef struct Fn80054B74Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn80054B74Data *data_24;
} Fn80054B74Task;

extern u8 battle_state[];

extern Fn80054B74Object *battle_character_resolve_partner(Fn80054B74Object *object);
extern s32 battle_character_start_action_motion(Fn80054B74Object *object, s16 action, s16 slot);
extern void battle_match_dispatch_entries_temporary(Fn80054B74Object *object, s16 action, s16 slot, s32 kind, s32 mode, void *arg);
extern void battle_command_task_abort_check(Fn80054B74Config *config, u8 *state);

void battle_command_set_pause_ex_task(Fn80054B74Task *task) {
    Fn80054B74Data *d = task->data_24;
    Fn80054B74Inner *inner;
    Fn80054B74Object *actor;
    s16 action;
    s16 slot;
    s16 frame;
    s16 i;

    switch (task->state_19) {
    case 0:
        for (i = 0; i < 10; i++) {
            if (d->config_10->frame_3C[i] == 0) {
                if (i == 0) {
                    task->state_19 = 0xFA;
                    return;
                }
                d->end_02 = d->config_10->frame_3C[i - 1];
                break;
            }
        }
        d->actor_08 = battle_character_resolve_partner(d->source_04);
        d->inner_0C = d->actor_08->outer_24->inner_4C;
        task->state_19 = 1;
    case 1:
        if (d->timer_00 > d->end_02 || d->inner_0C->kind_06 == 0xE) {
            task->state_19 = 0xFA;
        } else {
            for (i = 0; i < 10; i++) {
                frame = d->config_10->frame_3C[i];
                if (frame != 0 && d->timer_00 == frame) {
                    d->inner_0C->flags_EC |= 1;
                    if (battle_character_start_action_motion(d->actor_08, d->config_10->action_14[i], d->config_10->slot_28[i]) == 0) {
                        d->inner_0C->flags_EC &= ~1U;
                    } else {
                        actor = d->actor_08;
                        inner = actor->outer_24->inner_4C;
                        slot = d->config_10->slot_28[i];
                        action = d->config_10->action_14[i];
                        inner->flags_F0 |= 8;
                        battle_match_dispatch_entries_temporary(actor, action, slot, 0xE, 3, actor->outer_24->record_10->field_30);
                        if ((inner->flags_F0 & 0x800) == 0) {
                            if (action == 0xE && (inner->flags_EC & 0x100) == 0) {
                                action = 0x20;
                            }
                            battle_match_dispatch_entries_temporary(actor, action, slot, 0x36, 3, actor->outer_24->record_10->field_30);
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
