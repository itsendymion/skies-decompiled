typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ControlledObject {
    u8 pad_00[0x04];
    u8 status_04;
    u8 pad_05[0x13];
    s16 value_18;
    u8 pad_1A[0x36];
    u32 transition_flags_50;
    u8 pad_54[0x06];
    u8 status_5A;
    u8 pad_5B[0x91];
    u32 flags_EC;
} ControlledObject;

typedef struct NestedPayload {
    u8 pad_00[0x4C];
    ControlledObject *object_4C;
} NestedPayload;

typedef struct NestedTask {
    u8 pad_00[0x24];
    NestedPayload *payload_24;
} NestedTask;

typedef struct Payload {
    u8 pad_00[2];
    s16 argument_02;
    s16 argument_04;
    s16 status_06;
    NestedTask *owner_08;
    NestedTask *handle_0C;
    u8 copied_config_10[0x06];
    s16 sync_flags_16;
    u8 pad_18[0x08];
    u32 options_20;
    s16 countdown_24;
    s16 value_26;
    u8 pad_28[0x04];
} Payload;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload *payload_24;
} Task;

typedef struct Globals {
    u8 pad_00[0x1C4];
    s32 queued_1C4;
    u8 pad_1C8[4];
    u32 flags_1CC;
} Globals;

extern Globals battle_state;

extern NestedTask *battle_character_resolve_partner(NestedTask *owner);
extern void battle_actor_effective_mode(NestedTask *owner, s16 *argument_02,
                        s16 *argument_04);
extern void battle_object_prepare_update(NestedTask *owner, s16 argument_02,
                        s16 argument_04, s32 helper_flag);
extern void battle_character_finish_history_entry(ControlledObject *object);

void battle_command_set_command_task(Task *task)
{
    Payload *payload = task->payload_24;
    ControlledObject *controlled =
        payload->owner_08->payload_24->object_4C;
    s32 helper_flag = 0;

    if ((controlled->transition_flags_50 & 0x00200000U) != 0) {
        switch (task->state_19) {
        case 0:
            task->state_19 = 0xFA;
            break;
        case 3:
            break;
        default:
            task->state_19 = 4;
            break;
        }
    }

    switch (task->state_19) {
    case 0:
        payload->handle_0C = battle_character_resolve_partner(payload->owner_08);
        task->state_19 = 1;

        if ((payload->options_20 & 0x20000000U) != 0) {
            controlled->flags_EC |= 0x00080000U;
        }
        if ((payload->options_20 & 0x10000000U) != 0) {
            controlled->flags_EC |= 0x00040000U;
        }

        battle_actor_effective_mode(payload->owner_08, &payload->argument_02,
                    &payload->argument_04);
        payload->status_06 = (s8)controlled->status_04;
        break;

    case 1:
        if (payload->countdown_24 != 0) {
            payload->countdown_24--;
            break;
        }
        task->state_19 = 2;
        /* fall through */

    case 2:
        if ((payload->options_20 & 0x20000000U) != 0) {
            if ((payload->options_20 & 0x00000400U) != 0) {
                helper_flag = 1;
            }

            controlled->flags_EC |= 0x00000080U;
            controlled->status_5A = (u8)payload->status_06;
            battle_object_prepare_update(payload->owner_08, payload->argument_02,
                        payload->argument_04, helper_flag);
            controlled->flags_EC &= ~0x00000080U;
            task->state_19 = 3;
        } else {
            ControlledObject *secondary =
                payload->handle_0C->payload_24->object_4C;
            secondary->value_18 = payload->value_26;
            secondary->flags_EC |= 0x40000000U;
            task->state_19 = 3;
        }
        break;

    case 3:
        if ((payload->options_20 & 0x10000000U) != 0) {
            battle_character_finish_history_entry(payload->owner_08->payload_24->object_4C);
        }
        task->flags_18 |= 0x40;
        battle_state.queued_1C4--;
        return;

    case 5:
        if ((battle_state.flags_1CC & 0x20) != 0) {
            task->state_19 = 1;
            payload->countdown_24 = 0;
        }
        break;

    case 4:
        if ((payload->options_20 & 0x20000000U) != 0) {
            controlled->flags_EC &= ~0x00080000U;
        }
        if ((payload->options_20 & 0x10000000U) != 0) {
            controlled->flags_EC &= ~0x00040000U;
        }
        /* fall through */

    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.queued_1C4--;
        return;

    default:
        break;
    }

    if ((payload->sync_flags_16 & 0x2000) != 0) {
        if ((s32)task->state_19 != 1) {
            battle_state.flags_1CC |= 0x10;
        }

        if ((battle_state.flags_1CC & 0x80) != 0 &&
            (battle_state.flags_1CC & 0x20) == 0) {
            if ((s32)task->state_19 == 1) {
                goto begin_synchronized_state;
            }
        }
    }
    return;

begin_synchronized_state:
    task->state_19 = 5;
}
