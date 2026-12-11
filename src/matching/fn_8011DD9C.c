typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct LensFxTaskData {
    u32 flags;
    u8 pad_04[0x84];
    void *field_88;
    u8 pad_8C[0x74];
} LensFxTaskData;

typedef struct LensFxTaskConfig2 {
    u32 value_00;
    u8 pad_04[0x20];
    void *value_24;
} LensFxTaskConfig2;

typedef struct LensFxTaskConfig1 {
    u8 pad_00[0x10];
    LensFxTaskConfig2 *value_10;
} LensFxTaskConfig1;

typedef struct LensFxTaskSub {
    u8 pad_00[0x1A0];
    u32 value_1A0;
} LensFxTaskSub;

typedef struct LensFxTaskInner {
    u8 pad_00[0x17A];
    u16 value_17A;
    u8 pad_17C[0x4C];
    LensFxTaskConfig1 *config;
    u8 pad_1CC[0x0C];
    LensFxTaskSub *sub;
    u8 pad_1DC[0x1E];
    signed char value_1FA;
    signed char value_1FB;
    u8 pad_1FC[0x60];
    LensFxTaskData *data;
    u8 pad_260[0x0C];
    u8 value_26C;
} LensFxTaskInner;

typedef struct LensFxTaskObject {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A;
    u8 field_1B;
    u8 pad_1C[4];
    f32 field_20;
    LensFxTaskInner *inner;
    u8 pad_28[0x234];
} LensFxTaskObject;

extern void *streak_quads;
extern s32 streak_quad_count;
extern int heap_current_index;
extern const f32 lbl_80349FF8;
extern void *heap_allocate_zeroed(s32 heap_index, u32 size);
extern void heap_free(s32 heap_index, void *allocation);
extern void *arena_allocate_counted_list0(s32, s32);
extern void actor_script_state_create(LensFxTaskObject *);
extern void script_handler_install(LensFxTaskInner *, s32, void (*)(void));
extern void script_actor_step(LensFxTaskInner *);
extern void actor_script_state_free(LensFxTaskInner *);
extern void arena_free_list0(void *);
extern s32 script_object_queue_tag1a(void *, u16);
extern s32 lens_fx_record_refresh(LensFxTaskInner *, LensFxTaskData *, s32);
extern void streak_quad_update(void);
extern s32 lens_fx_callback13_stub(void);
extern void memset(void *, s32, u32);

void lens_fx_task(LensFxTaskObject *object) {
    LensFxTaskInner *inner = object->inner;
    LensFxTaskData *data = inner->data;

    if ((object->flags & 0x20) != 0)
        object->state = 0xFF;

    switch (object->state) {
    case 0:
        goto state0;
    case 1:
        goto state1;
    case 2:
        goto state2;
    case 3:
        goto done;
    case 4:
        goto state4;
    case 5:
        goto done;
    case 0xFF:
        goto stateFF;
    default:
        goto done;
    }

state0:
        if (streak_quads == 0) {
            streak_quads = heap_allocate_zeroed(heap_current_index, 0x7D0);
            streak_quad_count = 0;
        }
        object->field_1B = 0xFA;
        inner->value_26C = 1;
        if (inner->config->value_10->value_00 < 0x3D) {
            object->state = 4;
            goto done;
        }
        data = arena_allocate_counted_list0(1, 0xD8);
        memset(data, 0, 0xD8);
        inner->data = data;
        inner->value_1FA = 0;
        actor_script_state_create(object);
        script_handler_install(inner, 0, streak_quad_update);
        script_handler_install(inner, 0xD, (void (*)(void))lens_fx_callback13_stub);
        inner->sub->value_1A0 = 0;
        object->state = 1;
        goto done;

state1:
        script_actor_step(inner);
        if (inner->value_1FB == 1) {
            if (data->field_88 != 0) {
                arena_free_list0(data->field_88);
                data->field_88 = 0;
            }
            memset(data, 0, 0xD8);
            script_object_queue_tag1a(inner->config->value_10->value_24,
                        inner->value_17A);
            inner->value_1FB = 0;
        }
        goto done;

state2:
        if (inner->value_1FA == 1) {
            if (lens_fx_record_refresh(inner, data, 0) == 0)
                goto done;
            inner->value_1FA = 0;
        }
        if ((data->flags & 0x01000000) != 0)
            lens_fx_record_refresh(inner, data, 1);
        script_actor_step(inner);
        goto done;

state4:
        if (inner != 0 && inner->config->value_10->value_00 >= 0x3D)
            object->state = 0;
        goto done;

stateFF:
        if (streak_quads != 0) {
            heap_free(heap_current_index, streak_quads);
            streak_quads = 0;
        }
        if (data != 0 && data->field_88 != 0) {
            arena_free_list0(data->field_88);
            data->field_88 = 0;
        }
        if (inner->data != 0) {
            arena_free_list0(inner->data);
            inner->data = 0;
        }
        actor_script_state_free(inner);
        object->flags |= 0x40;
        goto done;

done:
    object->field_20 = lbl_80349FF8;
}
