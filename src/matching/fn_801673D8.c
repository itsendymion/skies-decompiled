typedef unsigned short u16;
typedef unsigned char u8;

typedef struct ActorSnapToNamedFloorObject {
    u8 pad_00[0x1B8];
    void *field_1B8;
} ActorSnapToNamedFloorObject;

extern int ground_floor_named_mesh(void *context, void *resource, int limit, u16 value);

int actor_snap_to_named_floor(ActorSnapToNamedFloorObject *object, unsigned int value) {
    if (object != 0 && object->field_1B8 != 0) {
        return ground_floor_named_mesh(
            (u8 *)object + 0x38,
            object->field_1B8,
            0xFFFF,
            (u16)value
        );
    }

    return 0;
}
