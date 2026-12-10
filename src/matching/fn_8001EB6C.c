typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8001EB6CObject {
    u8 padding_00[6];
    s16 state_06;
} Fn8001EB6CObject;

int battle_object_state_in_set_4_5_8_15_24(Fn8001EB6CObject *object) {
    switch (object->state_06) {
    case 4:
    case 5:
    case 8:
    case 15:
    case 24:
        return 1;
    default:
        return 0;
    }
}
