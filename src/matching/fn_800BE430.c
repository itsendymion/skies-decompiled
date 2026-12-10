typedef struct InnerState {
    char pad0[0x4c];
    void *field_4c;
} InnerState;

typedef struct OwnerState {
    char pad0[0x10];
    InnerState *inner;
} OwnerState;

typedef struct Object {
    char pad0[0xe4];
    void *field_e4;
    char pad_e8[0x1c8 - 0xe8];
    OwnerState *owner;
} Object;

/* Returns 1 when the input word (+0x1C8 -> +0x10 -> +0x4C) or the handle +0xE4
 * is null, otherwise 0. */
int effect_input_missing(Object *obj) {
    int result = 0;
    InnerState *inner = obj->owner->inner;

    if (inner->field_4c == 0) {
        goto set_true;
    }
    if (inner->field_4c == 0) {
        goto done;
    }
    if (obj->field_e4 != 0) {
        goto done;
    }

set_true:
    result = 1;
done:
    return result;
}
