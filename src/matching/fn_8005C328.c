typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8005C328Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Fn8005C328Vec3f;

typedef struct Fn8005C328Resource {
    u8 pad_00[0x10];
    u16 mode_10;
    u16 count_12;
    Fn8005C328Vec3f vectors_14[4];
    f32 values_44[51];
} Fn8005C328Resource;

typedef struct Fn8005C328State {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x1C];
    Fn8005C328Vec3f vector_110;
} Fn8005C328State;

typedef struct Fn8005C328Object {
    u8 pad_00[0x1C];
    Fn8005C328Vec3f vector_1C;
    u8 pad_28[0x04];
    s32 result_2C;
    u8 pad_30[0x1C];
    Fn8005C328State *state_4C;
} Fn8005C328Object;

typedef struct Fn8005C328Owner {
    u8 pad_00[0x24];
    Fn8005C328Object *object_24;
} Fn8005C328Owner;

typedef struct Fn8005C328Payload {
    u8 pad_00[0x04];
    Fn8005C328Owner *owner_04;
    Fn8005C328Resource *resource_08;
} Fn8005C328Payload;

typedef struct Fn8005C328Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8005C328Payload *payload_24;
} Fn8005C328Task;

typedef struct Fn8005C328Globals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Fn8005C328Globals;

extern Fn8005C328Globals battle_state;
extern const f32 lbl_80348844;
extern s32 game_rand(void);
extern void battle_vector_copy(Fn8005C328Vec3f *src, Fn8005C328Vec3f *dst);

void battle_command_dragonmove_task(Fn8005C328Task *task) {
    Fn8005C328Payload *payload = task->payload_24;
    Fn8005C328State *state = payload->owner_04->object_24->state_4C;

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
