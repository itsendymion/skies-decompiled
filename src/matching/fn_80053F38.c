typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCameraActionStartTaskObject {
    char pad_00[0x24];
    struct BattleCameraActionStartTaskInner *inner_24;
} BattleCameraActionStartTaskObject;

typedef struct BattleCameraActionStartTaskInner {
    char pad_00[0x1C];
    char vector_1C[0x10];
    char pad_2C[0x20];
    struct BattleCameraActionStartTaskState *state_4C;
} BattleCameraActionStartTaskInner;

typedef struct BattleCameraActionStartTaskState {
    char pad_00[0x6];
    s16 type_06;
    char pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x1C];
    s16 value_110;
    char pad_112[0x1A];
    f32 value_12C;
} BattleCameraActionStartTaskState;

typedef struct BattleCameraActionStartTaskCommand {
    char pad_00[0x1E];
    s16 value_1E;
    s16 value_20;
    s16 type_22;
} BattleCameraActionStartTaskCommand;

typedef struct BattleCameraActionStartTaskTaskData {
    char pad_00[0x6C];
    u32 flags_6C;
    char pad_70[0x4];
    BattleCameraActionStartTaskObject *owner_74;
    char pad_78[0x100];
    BattleCameraActionStartTaskCommand *command_178;
} BattleCameraActionStartTaskTaskData;

typedef struct BattleCameraActionStartTaskTask {
    char pad_00[0x24];
    BattleCameraActionStartTaskTaskData *data_24;
} BattleCameraActionStartTaskTask;

extern BattleCameraActionStartTaskObject *battle_character_find_by_id_or_first(s32 index);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern void arena_allocate_filled(void *result, s32 size, s32 alignment);
extern BattleCameraActionStartTaskTask *battle_task_node_create_counted(void *handler);
extern void battle_command_system_camera_task(void);

void battle_camera_action_start_task(s32 index, s8 force)
{
    BattleCameraActionStartTaskState *state;
    BattleCameraActionStartTaskInner *inner;
    BattleCameraActionStartTaskCommand *command;
    BattleCameraActionStartTaskTask *task;
    BattleCameraActionStartTaskTaskData *data;
    BattleCameraActionStartTaskObject *object;
    s32 type;
    s16 value = 1;
    u32 sign;

    object = battle_character_find_by_id_or_first(index);
    if (object == 0) {
        return;
    }

    inner = object->inner_24;
    state = inner->state_4C;
    if ((state->flags_EC & 0x00100000) != 0) {
        return;
    }

    if (force == 0) {
        switch (state->type_06) {
        default:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
        case 16:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
            type = 2;
            value = (s16)(battle_distance_3d((f32 *)inner->vector_1C,
                                      (f32 *)((u8 *)state + 0x110)) /
                              state->value_12C);
            value = (s16)(value - (((value & 1) ^ (value < 0)) -
                                   (value < 0)));
            break;
        case 4:
        case 8:
            type = 0x0E;
            break;
        case 5:
            type = 1;
            break;
        case 29:
            type = 1;
            break;
        case 12:
            type = 0x0F;
            break;
        case 17:
            type = 0x10;
            break;
        }
    } else {
        type = 0x11;
        state->flags_F0 = state->flags_F0 | 0x02000000;
        if ((state->flags_F0 & 0x00000004) != 0) {
            type = 0x11;
        }
    }

    arena_allocate_filled(&command, 0x24, 0);
    command->type_22 = type;
    switch ((s16)type) {
    default:
        break;
    case 6:
        {
            s32 rounded = value;

            sign = (u32)rounded >> 31;
            sign += rounded;
        }
        value = (s16)((s32)sign >> 1);
        command->value_1E = value;
        command->value_20 = value;
        break;
    }

    task = battle_task_node_create_counted((void *)battle_command_system_camera_task);
    arena_allocate_filled(&task->data_24, 0x17C, 0);
    data = task->data_24;
    data->command_178 = command;
    data->owner_74 = object;
    data->flags_6C |= 0x80000000;
}
