/* Maps a signed runtime mode to this context's fourth offset series. */
typedef signed char s8;

typedef struct Value {
    char pad_00[0x0C];
    char value_0C;
} Value;

typedef struct Inner {
    char pad_00[0x10];
    Value *value_10;
} Inner;

typedef struct Context {
    char pad_00[0x24];
    Inner *inner_24;
} Context;

extern int battle_name_classify_six_pairs(void *value);

int battle_sound_series4_for_level(Context *context) {
    int result;

    switch ((s8)battle_name_classify_six_pairs(&context->inner_24->value_10->value_0C)) {
    case -1:
        return -1;
    case 0:
        result = 0x98;
        break;
    case 1:
        result = 0xFC;
        break;
    case 2:
        result = 0x160;
        break;
    case 3:
        result = 0x1C4;
        break;
    case 4:
        result = 0x228;
        break;
    case 5:
        result = 0x28C;
        break;
    }

    return result;
}
