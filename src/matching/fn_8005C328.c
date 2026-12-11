typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandDragonmoveTaskVec3f {
    f32 x;
    f32 y;
    f32 z;
} BattleCommandDragonmoveTaskVec3f;

typedef struct BattleCommandDragonmoveTaskResource {
    u8 pad_00[0x10];
    u16 mode_10;
    u16 count_12;
    BattleCommandDragonmoveTaskVec3f vectors_14[4];
    f32 values_44[51];
} BattleCommandDragonmoveTaskResource;

typedef struct BattleCommandDragonmoveTaskState {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x1C];
    BattleCommandDragonmoveTaskVec3f vector_110;
} BattleCommandDragonmoveTaskState;

typedef struct BattleCommandDragonmoveTaskObject {
    u8 pad_00[0x1C];
    BattleCommandDragonmoveTaskVec3f vector_1C;
    u8 pad_28[0x04];
    s32 result_2C;
    u8 pad_30[0x1C];
    BattleCommandDragonmoveTaskState *state_4C;
} BattleCommandDragonmoveTaskObject;

typedef struct BattleCommandDragonmoveTaskOwner {
    u8 pad_00[0x24];
    BattleCommandDragonmoveTaskObject *object_24;
} BattleCommandDragonmoveTaskOwner;

typedef struct BattleCommandDragonmoveTaskPayload {
    u8 pad_00[0x04];
    BattleCommandDragonmoveTaskOwner *owner_04;
    BattleCommandDragonmoveTaskResource *resource_08;
} BattleCommandDragonmoveTaskPayload;

typedef struct BattleCommandDragonmoveTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandDragonmoveTaskPayload *payload_24;
} BattleCommandDragonmoveTaskTask;

typedef struct BattleCommandDragonmoveTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandDragonmoveTaskGlobals;

extern BattleCommandDragonmoveTaskGlobals battle_state;
extern const f32 lbl_80348844;
extern s32 game_rand(void);
extern void battle_vector_copy(BattleCommandDragonmoveTaskVec3f *src, BattleCommandDragonmoveTaskVec3f *dst);

void battle_command_dragonmove_task(BattleCommandDragonmoveTaskTask *task) {
    BattleCommandDragonmoveTaskPayload *payload = task->payload_24;
    BattleCommandDragonmoveTaskState *state = payload->owner_04->object_24->state_4C;

    switch (task->state_19) {
    case 0:
        switch (payload->resource_08->mode_10) {
        case 0: {
            s8 index;

            state->flags_F0 |= 0x4000u << 16;
            index = game_rand() % payload->resource_08->count_12;
            battle_vector_copy(&payload->resource_08->vectors_14[index],
                        &payload->owner_04->object_24->vector_1C);
            payload->owner_04->object_24->result_2C =
                (s32)(lbl_80348844 * payload->resource_08->values_44[index]);
            break;
        }
        case 1:
            state->flags_F0 &= ~0x40000000u;
            battle_vector_copy(&state->vector_110,
                        &payload->owner_04->object_24->vector_1C);
            payload->owner_04->object_24->result_2C = 0;
            break;
        default:
            break;
        }
        task->state_19 = 0xFA;
        break;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        break;
    default:
        break;
    }
}
