typedef float f32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SourceData {
    char pad_00[0x1C];
    Vec3f vector;
} SourceData;

typedef struct OutputData {
    char pad_00[0x10];
    f32 value_10;
} OutputData;

typedef struct TaskPayload {
    SourceData *source;
    OutputData *output;
    char pad_08[2];
    s16 limit;
    char pad_0C[0xC];
    Vec3f vector;
    char pad_24[0x20];
    f32 value_44;
    s16 mode_48;
    s16 pad_4A;
    s16 counter;
    s16 field_4E;
} TaskPayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    TaskPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

extern const f32 lbl_80348140;
extern const f32 lbl_80348138;
extern void battle_vector_copy(Vec3f *dst, Vec3f *src);

void battle_stage_path_start_next_segment(TaskObject *task) {
    TaskPayload *payload = task->inner->payload;
    SourceData *source = payload->source;
    OutputData *output = payload->output;

    payload->counter++;
    if (payload->limit != -1 && payload->counter > payload->limit) {
        task->state = 3;
    } else {
        payload->field_4E = 0;
        if (lbl_80348140 != payload->value_44) {
            output->value_10 = lbl_80348138;
            payload->mode_48 = 0;
        } else {
            payload->mode_48 = 1;
        }
        battle_vector_copy(&payload->vector, &source->vector);
        task->state = 2;
    }
}
