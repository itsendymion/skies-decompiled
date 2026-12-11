typedef signed char s8;
typedef unsigned char u8;

typedef struct BattleObjectIsMaModelInner {
    u8 pad0[0xC];
    s8 magic0;
    s8 magic1;
    u8 padE;
    s8 magic3;
} BattleObjectIsMaModelInner;

typedef struct BattleObjectIsMaModelMiddle {
    u8 pad0[0x10];
    BattleObjectIsMaModelInner* inner;
} BattleObjectIsMaModelMiddle;

typedef struct BattleObjectIsMaModelRoot {
    u8 pad0[0x24];
    BattleObjectIsMaModelMiddle* middle;
} BattleObjectIsMaModelRoot;

/* Returns 1 when the object's header name (+0x24 -> +0x10 -> +0xC) matches
   [Mm][Aa]?[12] (byte +0xE ignored); 0 otherwise or for a null root. */
int battle_object_is_ma_model(BattleObjectIsMaModelRoot* root) {
    BattleObjectIsMaModelInner* inner;
    s8 value;

    if (root == 0) {
        return 0;
    }

    inner = root->middle->inner;
    value = inner->magic0;
    if (value == 'M') {
        goto check_second;
    }
    if (value != 'm') {
        goto fail;
    }

check_second:
    value = inner->magic1;
    if (value == 'A') {
        goto check_third;
    }
    if (value != 'a') {
        goto fail;
    }

check_third:
    value = inner->magic3;
    if (value == '1') {
        goto success;
    }
    if (value != '2') {
        goto fail;
    }

success:
    return 1;

fail:
    return 0;
}
