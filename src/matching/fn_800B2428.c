typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct QuadEffectClockTaskTask QuadEffectClockTaskTask;
typedef struct QuadEffectClockTaskOwner QuadEffectClockTaskOwner;
typedef struct QuadEffectClockTaskClock QuadEffectClockTaskClock;
typedef struct QuadEffectClockTaskClockHolder QuadEffectClockTaskClockHolder;
typedef struct QuadEffectClockTaskData100 QuadEffectClockTaskData100;
typedef struct QuadEffectClockTaskData100Inner QuadEffectClockTaskData100Inner;

struct QuadEffectClockTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 timer_1b;
    u8 pad_1c[0x24 - 0x1c];
    QuadEffectClockTaskOwner *owner_24;
};

struct QuadEffectClockTaskClock {
    u32 frame_00;
};

struct QuadEffectClockTaskClockHolder {
    u8 pad_00[0x10];
    QuadEffectClockTaskClock *clock_10;
};

struct QuadEffectClockTaskData100Inner {
    u8 pad_00[8];
    void *field_08;
};

struct QuadEffectClockTaskData100 {
    QuadEffectClockTaskData100Inner *inner_00;
};

struct QuadEffectClockTaskOwner {
    u8 pad_000[0x100];
    QuadEffectClockTaskData100 *data_100;
    u8 pad_104[0xc4];
    QuadEffectClockTaskClockHolder *clock_holder_1c8;
    u8 pad_1cc[0x2e];
    s8 byte_1fa;
    s8 byte_1fb;
    u8 pad_1fc[0x60];
    void *data_25c;
};

extern void motion_light_effect_setup(QuadEffectClockTaskTask *task, QuadEffectClockTaskOwner *owner);
extern void quad_effect_step(QuadEffectClockTaskTask *task, QuadEffectClockTaskOwner *owner);
extern s32 script_actor_step(QuadEffectClockTaskOwner *owner);
extern s32 actor_poll_sync_record(QuadEffectClockTaskOwner *owner);
extern void actor_script_state_free(QuadEffectClockTaskOwner *owner);
extern void arena_free_list0(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(QuadEffectClockTaskTask *task);

void quad_effect_clock_task(QuadEffectClockTaskTask *task, QuadEffectClockTaskOwner *owner) {
    QuadEffectClockTaskOwner *task_owner;
    s32 state;

    task_owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xff;
    }

    state = task->state_19;
    if (state == 4) {
        goto state_4;
    }
    if (state < 4) {
        if (state == 1) {
            goto state_1;
        }
        if (state >= 1) {
            goto state_2_dispatch;
        }
        if (state >= 0) {
            goto state_0;
        }
        goto done;
state_2_dispatch:
        if (state >= 3) {
            goto state_cleanup;
        }
        goto state_2;
    } else {
        if (state == 0xff) {
            goto state_cleanup;
        }
        if (state >= 0xff) {
            return;
        }
        return;
    }

state_0:
        motion_light_effect_setup(task, task_owner);
state_1:
        if (task_owner->byte_1fb != 0) {
            task_owner->byte_1fb = 0;
        }
        if (script_actor_step(task_owner) == 0) {
            goto done;
        }
        if (actor_poll_sync_record(task_owner) != 1) {
            goto done;
        }
        task->owner_24->byte_1fa = 1;
        task->state_19 = 2;
state_2:
        quad_effect_step(task, task_owner);
        goto done;
state_cleanup:
        actor_script_state_free(task_owner);
        if (task_owner->data_25c != 0) {
            if (task_owner->data_25c != 0) {
                arena_free_list0(task_owner->data_25c);
                task_owner->data_25c = 0;
            }
        }
        if (task_owner->data_100 != 0) {
            if (task_owner->data_100->inner_00->field_08 != 0) {
                texture_cache_release_list(task_owner->data_100, 0);
            }
        }
        route_task_release(task);
        goto done;
state_4:
    if (task_owner->clock_holder_1c8->clock_10->frame_00 >= 0x33) {
        task->state_19 = 0;
    }
done:
    ;
}
