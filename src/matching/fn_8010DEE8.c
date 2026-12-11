typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct FadingModelTaskObject {
    char pad_00[0x1C];
    f32 alpha_1C;
    char pad_20[0x18C - 0x20];
    f32 limit_18C;
    f32 margin_190;
    char pad_194[0x198 - 0x194];
    s32 done_198;
    char pad_19C[0x24C - 0x19C];
    f32 fade_in_24C;
    f32 fade_in_rate_250;
    f32 progress_254;
    f32 fade_out_rate_258;
} FadingModelTaskObject;

typedef struct FadingModelTaskTask {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x06];
    f32 timer_20;
    FadingModelTaskObject *object_24;
} FadingModelTaskTask;

extern const f32 lbl_80349D38;
extern const f32 lbl_80349D3C;
extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;

extern void route_object_draw_with_textures(FadingModelTaskObject *object);
extern void field_object_release_model(FadingModelTaskTask *task);

void fading_model_task(FadingModelTaskTask *task)
{
    FadingModelTaskObject *object = task->object_24;
    f32 progress;
    f32 limit;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        object->alpha_1C = lbl_80349D38;
        task->state_19 = 1;
        task->timer_20 = lbl_80349D3C;
    case 1:
        if (lbl_80349D38 != object->fade_in_24C) {
            route_object_draw_with_textures(object);
            object->alpha_1C += lbl_80349D40 / object->fade_in_rate_250;
            if (object->alpha_1C >= lbl_80349D44) {
                object->alpha_1C = lbl_80349D44;
                task->state_19 = 2;
            }
            break;
        }
        object->alpha_1C = lbl_80349D44;
        task->state_19 = 2;
    case 2:
        route_object_draw_with_textures(object);
        if (object->done_198 == 1) {
            task->state_19 = 0xFF;
        }
        progress = object->progress_254;
        limit = object->limit_18C;
        if (progress <= limit && progress + object->margin_190 > limit) {
            task->state_19 = 3;
        }
        break;
    case 3:
        route_object_draw_with_textures(object);
        object->alpha_1C -= lbl_80349D40 / object->fade_out_rate_258;
        if (object->alpha_1C <= lbl_80349D38 || object->done_198 == 1) {
            task->state_19 = 0xFF;
        }
        break;
    case 0xFF:
        field_object_release_model(task);
        break;
    }
}
