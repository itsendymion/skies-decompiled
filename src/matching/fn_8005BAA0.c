typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8005BAA0Resource {
    u8 pad_00[0x3C];
    u32 flags_3C;
} Fn8005BAA0Resource;

typedef struct Fn8005BAA0Config {
    u8 pad_00[0x06];
    s16 flags_06;
    int helper_08;
} Fn8005BAA0Config;

typedef struct Fn8005BAA0Payload {
    s16 count_00;
    u8 pad_02[0x16];
    Fn8005BAA0Resource *resource_18;
    u8 pad_1C[0x38];
    Fn8005BAA0Config config_54;
    u8 pad_60[0x08];
    s16 threshold_68;
    s16 threshold_6A;
} Fn8005BAA0Payload;

typedef struct Fn8005BAA0Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8005BAA0Payload *payload_24;
} Fn8005BAA0Task;

typedef struct Fn8005BAA0Globals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} Fn8005BAA0Globals;

extern Fn8005BAA0Globals battle_state;
extern void battle_command_task_abort_check(Fn8005BAA0Config *config, u8 *state);
extern int battle_mld_add_reference(int count);
extern void battle_mld_file_id_release(int count);

void battle_command_motion_pause2_task(Fn8005BAA0Task *task) {
    Fn8005BAA0Payload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(payload->config_54.helper_08);
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->count_00 < payload->threshold_68) {
            break;
        }
        payload->resource_18->flags_3C |= 0x40000000;
        task->state_19 = 2;
        /* fall through */
    case 2:
        if (payload->count_00 >= payload->threshold_6A) {
            payload->resource_18->flags_3C &= ~0x40000000u;
            task->state_19 = 0xFA;
        }
        break;
    case 0xF9:
        payload->resource_18->flags_3C &= ~0x40000000u;
        /* fall through */
    case 0xFA:
        battle_mld_file_id_release(payload->config_54.helper_08);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(&payload->config_54, &task->state_19);
}
