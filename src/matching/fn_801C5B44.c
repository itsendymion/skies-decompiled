typedef signed int s32;
typedef float f32;

typedef struct ActorRecordPositionVector {
    f32 x;
    f32 y;
    f32 z;
} ActorRecordPositionVector;

#define INNER(object) (*(void **)((char *)(object) + 0x1C8))

void actor_record_position(void *object, ActorRecordPositionVector *output) {
    s32 valid = object != 0 && INNER(object) != 0;

    if (!valid) {
        return;
    }
    if (output == 0) {
        return;
    }

    output->x = *(f32 *)((char *)INNER(object) + 0x44);
    output->y = *(f32 *)((char *)INNER(object) + 0x48);
    output->z = *(f32 *)((char *)INNER(object) + 0x4C);
}
