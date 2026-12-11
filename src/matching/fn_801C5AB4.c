typedef signed int s32;
typedef float f32;

typedef struct ActorRecordRotationAnglesVector {
    s32 x;
    s32 y;
    s32 z;
} ActorRecordRotationAnglesVector;

#define INNER(object) (*(void **)((char *)(object) + 0x1C8))
#define INNER_COMPONENT(object, offset) \
    (*(f32 *)((char *)INNER(object) + (offset)))

extern const f32 lbl_8034BBE4;

void actor_record_rotation_angles(void *object, ActorRecordRotationAnglesVector *output) {
    s32 valid = object != 0 && INNER(object) != 0;

    if (!valid) {
        return;
    }
    if (output == 0) {
        return;
    }

    output->x = (s32)(lbl_8034BBE4 * INNER_COMPONENT(object, 0x50));
    output->y = (s32)(lbl_8034BBE4 * INNER_COMPONENT(object, 0x54));
    output->z = (s32)(lbl_8034BBE4 * INNER_COMPONENT(object, 0x58));
}
