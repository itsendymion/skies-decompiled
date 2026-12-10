typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn800BBEACTask Fn800BBEACTask;
typedef struct Fn800BBEACOwner Fn800BBEACOwner;
typedef struct Fn800BBEACData100 Fn800BBEACData100;
typedef struct Fn800BBEACData100Inner Fn800BBEACData100Inner;
typedef struct Fn800BBEACResource Fn800BBEACResource;
typedef struct Fn800BBEACClockHolder Fn800BBEACClockHolder;
typedef struct Fn800BBEACClock Fn800BBEACClock;

struct Fn800BBEACTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a;
    u8 pad_1b[0x24 - 0x1b];
    Fn800BBEACOwner *owner_24;
};

struct Fn800BBEACData100Inner {
    u8 pad_00[8];
    void *field_08;
};

struct Fn800BBEACData100 {
    Fn800BBEACData100Inner *inner_00;
};

struct Fn800BBEACResource {
    u8 pad_00[0x34];
    Fn800BBEACResource *next_34;
};

struct Fn800BBEACClock {
    u32 frame_00;
};

struct Fn800BBEACClockHolder {
    u8 pad_00[0x10];
    Fn800BBEACClock *clock_10;
};

struct Fn800BBEACOwner {
    u8 pad_000[0x100];
    Fn800BBEACData100 *data_100;
    u8 pad_104[0xc4];
    Fn800BBEACClockHolder *clock_holder_1c8;
    u8 pad_1cc[0x2e];
    u8 byte_1fa;
    u8 byte_1fb;
    u8 pad_1fc[0x60];
    void *data_25c;
    Fn800BBEACResource *data_260;
    void *data_264;
    void *data_268;
};

extern void putmodel_ex_run_frame(Fn800BBEACTask *task, Fn800BBEACOwner *owner);
extern void putmodel_ex_wait_trigger(Fn800BBEACTask *task, Fn800BBEACOwner *owner);
extern void putmodel_ex_setup(Fn800BBEACTask *task, Fn800BBEACOwner *owner);
extern void route_task_release(Fn800BBEACTask *task);
extern void actor_script_state_free(Fn800BBEACOwner *owner);
extern void arena_free_list0(void *resource);
extern void texcoord_table_free(void *resource);
extern void texture_cache_release_list(void *resource, u32 mode);

/* Task step of the "eff_putmodelEx" script effect (entry 108 of the named
 * handler table lbl_802E2888): states 0/1/2 delegate to putmodel_ex_setup,
 * putmodel_ex_wait_trigger and putmodel_ex_run_frame; states 3/0xFF free everything; state 4 waits
 * for input clock 60. The second parameter is unused. */
void putmodel_ex_task(Fn800BBEACTask *task, Fn800BBEACOwner *owner) {
    Fn800BBEACResource *next;
    Fn800BBEACResource *resource;
    Fn800BBEACOwner *task_owner;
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
    putmodel_ex_setup(task, task_owner);
state_1:
    putmodel_ex_wait_trigger(task, task_owner);
    goto done;
state_2:
    putmodel_ex_run_frame(task, task_owner);
    goto done;
state_cleanup:
    actor_script_state_free(task_owner);
    if (task_owner->data_25c != 0) {
        texcoord_table_free(task_owner->data_25c);
    }
    if (task_owner->data_100 != 0) {
        if (task_owner->data_100->inner_00->field_08 != 0) {
            texture_cache_release_list(task_owner->data_100, 0);
        }
    }
    if (task_owner->data_268 != 0) {
        if (task_owner->data_268 != 0) {
            arena_free_list0(task_owner->data_268);
            task_owner->data_268 = 0;
        }
    }
    resource = task_owner->data_260;
    if (resource != 0) {
        while (resource != 0) {
            next = resource->next_34;
            if (resource != 0) {
                arena_free_list0(resource);
            }
            resource = next;
        }
    }
    task_owner->data_268 = 0;
    task_owner->data_264 = 0;
    task_owner->data_260 = 0;
    task_owner->data_25c = 0;
    route_task_release(task);
    goto done;
state_4:
    if (task_owner->clock_holder_1c8->clock_10->frame_00 >= 0x3c) {
        task->state_19 = 0;
    }
done:
    ;
}
