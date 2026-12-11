typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;

typedef struct LightLocusTaskTask LightLocusTaskTask;
typedef struct LightLocusTaskOwner LightLocusTaskOwner;
typedef struct LightLocusTaskClockHolder LightLocusTaskClockHolder;
typedef struct LightLocusTaskClock LightLocusTaskClock;
typedef struct LightLocusTaskSub LightLocusTaskSub;
typedef struct LightLocusTaskData LightLocusTaskData;

struct LightLocusTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    LightLocusTaskOwner *owner_24;
};

struct LightLocusTaskClock {
    u32 frame_00;
};

struct LightLocusTaskClockHolder {
    u8 pad_00[0x10];
    LightLocusTaskClock *clock_10;
};

struct LightLocusTaskSub {
    u8 pad_000[0x1A0];
    u32 field_1A0;
};

struct LightLocusTaskData {
    u32 flags_00;
    u16 value_04;
    u16 value_06;
    u16 value_08;
    u16 value_0A;
    u8 value_0C;
    u8 value_0D;
    u8 value_0E;
    u8 value_0F;
    u8 value_10;
    u8 value_11;
    u8 value_12;
    u8 value_13;
    float value_14;
    u8 pad_18[0x24 - 0x18];
    void *field_24;
    void *field_28;
};

struct LightLocusTaskOwner {
    u8 pad_000[0x1C8];
    LightLocusTaskClockHolder *clock_holder_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    LightLocusTaskSub *sub_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 byte_1FA;
    u8 pad_1FB[0x25C - 0x1FB];
    LightLocusTaskData *data_25C;
    u8 pad_260[0x26C - 0x260];
    u8 byte_26C;
};

extern LightLocusTaskData *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void actor_script_state_create(LightLocusTaskTask *task);
extern void script_handler_install(LightLocusTaskOwner *owner, s32 id, void *callback);
extern s32 script_actor_step(LightLocusTaskOwner *owner);
extern void actor_script_state_free(LightLocusTaskOwner *owner);
extern void light_locus_build_params(LightLocusTaskOwner *owner, LightLocusTaskData *data);
extern s32 light_locus_draw_trail(LightLocusTaskOwner *owner, s32 arg1);
extern s32 light_locus_callback13_stub(void);

void light_locus_task(LightLocusTaskTask *task) {
    LightLocusTaskOwner *owner;
    LightLocusTaskData *data;
    s32 state;

    owner = task->owner_24;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    state = task->state_19;
    if (state == 3) {
        goto state_3;
    }
    if (state >= 3) {
        goto state_high;
    }
    if (state == 1) {
        goto state_1;
    }
    if (state >= 1) {
        goto state_2;
    }
    if (state >= 0) {
        goto state_0;
    }
    goto done;

state_high:
    if (state == 0xFE) {
        goto done;
    }
    if (state >= 0xFE) {
        goto done;
    }
    if (state >= 5) {
        goto done;
    }

state_4:
    if (owner != 0) {
        if (owner->clock_holder_1C8->clock_10->frame_00 >= 0x1FU) {
            task->state_19 = 0;
        }
    }
    goto done;

state_0:
    task->timer_1B = 0xFA;
    owner->byte_26C = 1;
    if (owner->clock_holder_1C8->clock_10->frame_00 < 0x1FU) {
        task->state_19 = 4;
        goto done;
    }
    data = arena_allocate_counted_list0(1, 0x30);
    data->field_24 = 0;
    data->field_28 = 0;
    owner->data_25C = data;
    owner->byte_1FA = 0;
    actor_script_state_create(task);
    script_handler_install(owner, 0x0D, light_locus_callback13_stub);
    owner->sub_1D8->field_1A0 = 0;
    task->state_19 = 1;
    goto done;

state_1:
    script_actor_step(owner);
    goto done;

state_2:
    data = owner->data_25C;
    if (owner->byte_1FA == 1) {
        light_locus_build_params(owner, data);
        owner->byte_1FA = 0;
        data->field_24 = arena_allocate_counted_list0(1, data->value_06 << 3);
        data->field_28 = arena_allocate_counted_list0(1, data->value_06 * 12);
        data->flags_00 |= 0x200;
    }
    if (script_actor_step(owner) == 0) {
        light_locus_draw_trail(owner, 0);
    }
    goto done;

state_3:
    data = owner->data_25C;
    if (data != 0) {
        if (data->field_24 != 0) {
            arena_free_list0(data->field_24);
            data->field_24 = 0;
        }
        if (data->field_28 != 0) {
            arena_free_list0(data->field_28);
            data->field_28 = 0;
        }
        if (owner->data_25C != 0) {
            arena_free_list0(owner->data_25C);
            owner->data_25C = 0;
        }
    }
    actor_script_state_free(owner);
    goto done;

done:
    ;
}
