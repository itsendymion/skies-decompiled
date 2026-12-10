typedef unsigned char u8;

typedef struct Fn800A35E0Child {
    u8 pad_00[0x19];
    u8 state_19;
} Fn800A35E0Child;

typedef struct Fn800A35E0State {
    u8 pad_00[4];
    Fn800A35E0Child *child_04;
} Fn800A35E0State;

typedef struct Fn800A35E0Object {
    u8 pad_00[0x1D8];
    Fn800A35E0State *state_1D8;
} Fn800A35E0Object;

int attached_child_state_code(Fn800A35E0Object *object) {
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
