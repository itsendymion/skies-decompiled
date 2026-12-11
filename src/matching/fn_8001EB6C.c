typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleObjectStateInSet4581524Object {
    u8 padding_00[6];
    s16 state_06;
} BattleObjectStateInSet4581524Object;

int battle_object_state_in_set_4_5_8_15_24(BattleObjectStateInSet4581524Object *object) {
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
