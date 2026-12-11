typedef unsigned char u8;

typedef struct AttachedChildStateCodeChild {
    u8 pad_00[0x19];
    u8 state_19;
} AttachedChildStateCodeChild;

typedef struct AttachedChildStateCodeState {
    u8 pad_00[4];
    AttachedChildStateCodeChild *child_04;
} AttachedChildStateCodeState;

typedef struct AttachedChildStateCodeObject {
    u8 pad_00[0x1D8];
    AttachedChildStateCodeState *state_1D8;
} AttachedChildStateCodeObject;

int attached_child_state_code(AttachedChildStateCodeObject *object) {
    if (object != 0 && object->state_1D8 != 0 &&
        object->state_1D8->child_04 != 0) {
        switch (object->state_1D8->child_04->state_19) {
        case 1:
            return 0;
        case 2:
            return 1;
        default:
            return 2;
        }
    }

    return 2;
}
