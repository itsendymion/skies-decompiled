typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn800B29ACTask Fn800B29ACTask;
typedef struct Fn800B29ACOwner Fn800B29ACOwner;
typedef struct Fn800B29ACClockHolder Fn800B29ACClockHolder;
typedef struct Fn800B29ACClock Fn800B29ACClock;
typedef struct Fn800B29ACSub Fn800B29ACSub;

struct Fn800B29ACTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    Fn800B29ACOwner *owner_24;
};

struct Fn800B29ACClock {
    u32 frame_00;
};

struct Fn800B29ACClockHolder {
    u8 pad_00[0x10];
    Fn800B29ACClock *clock_10;
};

struct Fn800B29ACSub {
    u8 pad_000[0x1A0];
    u32 field_1A0;
};

struct Fn800B29ACOwner {
    u8 pad_000[0x1C8];
    Fn800B29ACClockHolder *clock_holder_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    Fn800B29ACSub *sub_1D8;
    u8 pad_1DC[0x26C - 0x1DC];
    u8 byte_26C;
};

typedef struct Fn800B29ACTiming {
    u8 pad_00[4];
    s32 phase_04;
    u8 pad_08[8];
} Fn800B29ACTiming;

extern Fn800B29ACTiming party_route;

extern void actor_script_state_create(Fn800B29ACTask *task);
extern void script_handler_install(Fn800B29ACOwner *owner, s32 id, void *callback);
extern void script_actor_step(Fn800B29ACOwner *owner);
extern void actor_script_state_free(Fn800B29ACOwner *owner);
extern void timeline_step_dispatch(Fn800B29ACTask *task, Fn800B29ACOwner *owner);
extern void route_task_release(Fn800B29ACTask *task);
extern s32 effect_callback0_empty(void);
extern s32 particle_emitter_callback13(void);

void timeline_effect_task(Fn800B29ACTask *task) {
    Fn800B29ACOwner *owner;

    owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
        if (owner->clock_holder_1C8->clock_10->frame_00 < 8) {
            task->state_19 = 4;
            break;
        }
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        actor_script_state_create(task);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0x0D, particle_emitter_callback13);
        if (owner->sub_1D8 != 0) {
            owner->sub_1D8->field_1A0 = 0;
        }
        task->state_19 = 1;
    case 1: {
        s32 blocked = 0;

        if (party_route.phase_04 >= 500 && party_route.phase_04 < 600) {
            blocked = 1;
        }
        /* The retail build normalizes the range flag before testing it. */
        blocked = blocked != 0;
        if (blocked) {
            break;
        }
        script_actor_step(owner);
        break;
    }
    case 2:
        timeline_step_dispatch(task, owner);
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        route_task_release(task);
        break;
    case 4:
        if (owner->clock_holder_1C8->clock_10->frame_00 >= 8) {
            task->state_19 = 0;
        }
        break;
    case 0xFE:
        break;
    default:
        break;
    }
}
