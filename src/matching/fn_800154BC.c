typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn800154BCInner {
    u8 pad0[0xC];
    s8 magic0;
    s8 magic1;
    u8 padE;
    s8 magic3;
} Fn800154BCInner;

typedef struct Fn800154BCMiddle {
    u8 pad0[0x10];
    Fn800154BCInner* inner;
} Fn800154BCMiddle;

typedef struct Fn800154BCRoot {
    u8 pad0[0x24];
    Fn800154BCMiddle* middle;
} Fn800154BCRoot;

/* Returns 1 when the object's header name (+0x24 -> +0x10 -> +0xC) matches
   [Mm][Aa]?[12] (byte +0xE ignored); 0 otherwise or for a null root. */
int battle_object_is_ma_model(Fn800154BCRoot* root) {
    Fn800154BCInner* inner;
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
