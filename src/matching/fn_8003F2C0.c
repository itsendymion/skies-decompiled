/* Maps a signed runtime mode to this context's second offset series. */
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

int battle_sound_series2_for_level(Context *context) {
    switch ((s8)battle_name_classify_six_pairs(&context->inner_24->value_10->value_0C)) {
    default:
        return -1;
    case 0:
        return 0x96;
    case 1:
        return 0xFA;
    case 2:
        return 0x15E;
    case 3:
        return 0x1C2;
    case 4:
        return 0x226;
    case 5:
        return 0x28A;
    }
}
