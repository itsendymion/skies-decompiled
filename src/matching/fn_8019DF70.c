typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct EventFlagMotionTaskModel {
    u32 kind_00;
    u8 pad_04[0x20];
    s32 id_24;
} EventFlagMotionTaskModel;

typedef struct EventFlagMotionTaskController {
    u8 pad_00[0x10];
    EventFlagMotionTaskModel *model_10;
} EventFlagMotionTaskController;

typedef struct EventFlagMotionTaskObject {
    u8 pad_000[0x4C];
    s32 value_04C;
    u8 pad_050[0x98];
    void *handle_0E8;
    u8 pad_0EC[0xA0];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[0x34];
    EventFlagMotionTaskController *controller_1C8;
} EventFlagMotionTaskObject;

typedef struct EventFlagMotionTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    EventFlagMotionTaskObject *object_24;
} EventFlagMotionTaskTask;

extern u32 event_flag_bits[];
extern const f32 lbl_8034B628;
extern const f32 lbl_8034B62C;
extern const f32 lbl_8034B630;

extern s32 fade_layer_object_shown(EventFlagMotionTaskObject *object);
extern void actor_switch_motion(s32 arg0, EventFlagMotionTaskObject *object, f32 value);
extern void object_textures_register(EventFlagMotionTaskObject *object);
extern void actor_script_state_create(EventFlagMotionTaskTask *task);
extern s32 script_actor_step(EventFlagMotionTaskObject *object);
extern void route_object_draw_with_textures(EventFlagMotionTaskObject *object);
extern void route_object_draw_plain_wrapped(EventFlagMotionTaskObject *object);
extern void actor_script_state_free(EventFlagMotionTaskObject *object);
extern void route_task_release_models(EventFlagMotionTaskTask *task);

/* True when the object's model (kind 9 or later, id below 0x180) has its
   event flag 0x800 + id set. */
static inline s32 model_flag_set(EventFlagMotionTaskObject *object)
{
    s32 set = 0;
    EventFlagMotionTaskController *controller = object->controller_1C8;

    if (controller != 0 && controller->model_10 != 0 && controller->model_10->kind_00 >= 9 &&
        controller->model_10->id_24 < 0x180) {
        u32 bit = controller->model_10->id_24 + 0x800;
        u32 hit = event_flag_bits[bit >> 5] & (1 << (bit & 31));

        hit = hit != 0;
        if (hit) {
            set = 1;
        }
    }
    return set;
}

/* State 0: picks state 3 (flag set, actor_switch_motion(-1.0)) or 1 (actor_switch_motion(1.0)),
   or 5 when the object has no +0xE8 handle after object_textures_register. */
static inline void start_approach(EventFlagMotionTaskTask *task, EventFlagMotionTaskObject *object)
{
    u8 next = 1;

    if (model_flag_set(object)) {
        actor_switch_motion(0, object, lbl_8034B628);
        next = 3;
    } else {
        actor_switch_motion(0, object, lbl_8034B62C);
    }
    object->value_190 = lbl_8034B630;
    object_textures_register(object);
    if (object->handle_0E8 == 0) {
        next = 5;
    }
    task->state_19 = next;
    actor_script_state_create(task);
}

/* Object task toggling between states 1 and 3 with the model's event flag:
   1 -> 3 when the flag is set (actor_switch_motion(-1.0), +0x190 cleared), 3 -> 1 when
   it clears (+0x18C/+0x190 cleared), each followed by route_object_draw_with_textures unless
   script_actor_step reports busy. State 5 advances +0x4C by 0x100 per frame; any
   other state releases the object through actor_script_state_free and route_task_release_models. */
void event_flag_motion_task(EventFlagMotionTaskTask *task)
{
    EventFlagMotionTaskObject *object = task->object_24;

    fade_layer_object_shown(object);
    switch (task->state_19) {
    case 0:
    case 0xFE:
        start_approach(task, object);
        break;
    case 1:
        if (script_actor_step(object) != 0) {
            break;
        }
        if (model_flag_set(object)) {
            actor_switch_motion(0, object, lbl_8034B628);
            object->value_190 = lbl_8034B630;
            task->state_19 = 3;
        }
        route_object_draw_with_textures(object);
        break;
    case 3:
        if (script_actor_step(object) != 0) {
            break;
        }
        if (!model_flag_set(object)) {
            object->value_18C = lbl_8034B630;
            object->value_190 = lbl_8034B630;
            task->state_19 = 1;
        }
        route_object_draw_with_textures(object);
        break;
    case 5:
        route_object_draw_plain_wrapped(object);
        object->value_04C += 0x100;
        break;
    case 4:
    default:
        actor_script_state_free(object);
        route_task_release_models(task);
        break;
    }
}
