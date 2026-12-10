/* Maps a signed runtime mode to this context's first offset series. */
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

int battle_sound_series1_for_level(Context *context) {
    switch ((s8)battle_name_classify_six_pairs(&context->inner_24->value_10->value_0C)) {
    default:
        return -1;
    case 0:
        return 0x8D;
    case 1:
        return 0xF1;
    case 2:
        return 0x155;
    case 3:
        return 0x1B9;
    case 4:
        return 0x21D;
    case 5:
        return 0x281;
    }
}
