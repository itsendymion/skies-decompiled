typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipShotTama01RouteTaskTask ShipShotTama01RouteTaskTask;
typedef struct ShipShotTama01RouteTaskOwner ShipShotTama01RouteTaskOwner;
typedef struct ShipShotTama01RouteTaskState ShipShotTama01RouteTaskState;

struct ShipShotTama01RouteTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x08];
    ShipShotTama01RouteTaskOwner *owner_24;
};

struct ShipShotTama01RouteTaskState {
    s32 flags_00;
    u8 pad_04[0x08];
    s32 value_0C;
    u8 pad_10[0x20];
    void *resource_30;
    u8 pad_34[0x48];
    ShipShotTama01RouteTaskOwner *owner_7C;
};

struct ShipShotTama01RouteTaskOwner {
    u8 pad_000[0x1EC];
    s8 byte_1EC;
    u8 pad_1ED[0x04];
    s8 byte_1F1;
    u8 pad_1F2[0x08];
    s8 byte_1FA;
    s8 byte_1FB;
    u8 pad_1FC[0x60];
    ShipShotTama01RouteTaskState *state_25C;
    u8 pad_260[0x0C];
    u8 byte_26C;
};

extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void actor_script_state_create(ShipShotTama01RouteTaskTask *task);
extern void script_handler_install(ShipShotTama01RouteTaskOwner *owner, s32 id, void *callback);
extern s32 script_actor_step(ShipShotTama01RouteTaskOwner *owner);
extern void ship_shot_tama01_step(ShipShotTama01RouteTaskOwner *owner);
extern void arena_free_list0(void *resource);
extern void ship_shot_tama01_callback_true(void);
extern void *memset(void *dst, s32 value, u32 size);

void ship_shot_tama01_route_task(ShipShotTama01RouteTaskTask *task) {
    ShipShotTama01RouteTaskOwner *owner = task->owner_24;
    ShipShotTama01RouteTaskState *state = owner->state_25C;
    s32 mode;

    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    mode = task->state_19;
    switch (mode) {
    case 0:
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        state = arena_allocate_counted_list0(1, 0x84);
        memset(state, 0, 0x84);
        state->value_0C = owner->byte_1F1;
        owner->state_25C = state;
        owner->byte_1FA = 0;
        actor_script_state_create(task);
        script_handler_install(owner, 0, ship_shot_tama01_callback_true);
        script_handler_install(owner, 0x0D, ship_shot_tama01_callback_true);
        task->state_19 = 1;
        break;
    case 1:
        script_actor_step(owner);
        if (owner->byte_1FB == 1) {
            memset(state, 0, 0x84);
            owner->byte_1FB = 0;
        }
        if (owner->byte_1EC != 0) {
            owner->byte_1FA = 1;
            task->state_19 = 2;
            state->value_0C = owner->byte_1F1;
        }
        break;
    case 2:
        if (owner->byte_1FA == 1) {
            state->owner_7C = owner;
            owner->byte_1FA = 0;
        }
        script_actor_step(owner);
        ship_shot_tama01_step(owner);
        if ((state->flags_00 & (s32)0x80000000) != 0) {
            if (state->resource_30 != 0) {
                arena_free_list0(state->resource_30);
                state->resource_30 = 0;
            }
            owner->byte_1EC = 0;
            owner->byte_1FB = 1;
            task->state_19 = 1;
        }
        break;
    case 0xFE:
        break;
    case 0xFF:
        if (state != 0) {
            if (state->resource_30 != 0) {
                arena_free_list0(state->resource_30);
                state->resource_30 = 0;
            }
            if (owner->state_25C != 0) {
                arena_free_list0(owner->state_25C);
                owner->state_25C = 0;
            }
        }
        task->flags_18 |= 0x40;
        break;
    default:
        break;
    }
}
