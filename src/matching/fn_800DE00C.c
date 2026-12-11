typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScreenPictureActorTaskItem {
    char pad_00[0x20];
    void *handle_20;
} ScreenPictureActorTaskItem;

typedef struct ScreenPictureActorTaskObject {
    char pad_00[0x1C];
    f32 timer_1C;
    char pad_20[0x18];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    char pad_44[0xBC];
    void *handle_100;
    char pad_104[0xC4];
    ScreenPictureActorTaskItem *item_1C8;
} ScreenPictureActorTaskObject;

typedef struct ScreenPictureActorTaskTask {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x0A];
    ScreenPictureActorTaskObject *object_24;
} ScreenPictureActorTaskTask;

extern const f32 lbl_80349674;
extern const f32 lbl_80349678;
extern const f32 lbl_8034967C;
extern const f32 lbl_80349680;
extern const f32 lbl_80349684;
extern const f32 lbl_80349688;
extern const f32 lbl_8034968C;
extern const f32 lbl_80349690;

extern void actor_script_state_create(ScreenPictureActorTaskTask *task);
extern s32 actor_poll_sync_record(ScreenPictureActorTaskObject *object);
extern void script_actor_step(ScreenPictureActorTaskObject *object);
extern void actor_script_state_free(ScreenPictureActorTaskObject *object);
extern void texture_cache_release_list(void *handle, s32 mode);
extern void route_task_release(ScreenPictureActorTaskTask *task);
extern void screen_rectangle_draw_textured(s32 x, s32 y, s32 x2, s32 y2, void *handle, s32 index, f32 timer, f32 z);

void screen_picture_actor_task(ScreenPictureActorTaskTask *task)
{
    ScreenPictureActorTaskObject *object = task->object_24;
    f32 step;

    switch (task->state_19) {
    case 0:
        object->x_38 = lbl_80349674;
        object->y_3C = lbl_80349678;
        object->z_40 = lbl_8034967C;
        object->handle_100 = object->item_1C8->handle_20;
        actor_script_state_create(task);
        task->state_19 = 3;
    case 3:
        switch (actor_poll_sync_record(object)) {
        case 1:
            task->state_19 = 1;
            break;
        }
        script_actor_step(object);
        break;
    case 1: {
        f32 x;
        f32 y;

        script_actor_step(object);
        x = object->x_38;
        y = object->y_3C;
        step = lbl_80349680 * (lbl_80349684 - x);
        screen_rectangle_draw_textured((s32)x, (s32)y, (s32)(lbl_80349688 + x), (s32)(lbl_80349688 + y), object->handle_100, 0, object->timer_1C, object->z_40);
        object->x_38 += step;
        switch (actor_poll_sync_record(object)) {
        case 2:
            task->state_19 = 4;
            break;
        }
        break;
    }
    case 4: {
        f32 y;
        f32 x;

        y = object->y_3C;
        x = object->x_38;
        screen_rectangle_draw_textured((s32)x, (s32)y, (s32)(lbl_80349688 + x), (s32)(lbl_80349688 + y), object->handle_100, 0, object->timer_1C, object->z_40);
        object->timer_1C -= lbl_8034968C;
        if (object->timer_1C < lbl_80349690) {
            task->state_19 = 3;
        }
        break;
    }
    case 2:
    case 0xFF:
        actor_script_state_free(object);
        texture_cache_release_list(object->handle_100, 0);
        route_task_release(task);
        break;
    case 5:
        break;
    }
}
