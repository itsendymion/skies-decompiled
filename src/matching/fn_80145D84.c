typedef signed short s16;
typedef unsigned char u8;

typedef struct Result {
    char pad_00[7];
    u8 passed_07;
} Result;

typedef struct Value {
    char pad_00[0x24];
    s16 value_24;
} Value;

extern int game_rand(void);

int ship_roll_run_away(Result *result, Value *first, Value *second) {
    int threshold;
    int value;

    threshold = 0x50 - second->value_24 + first->value_24;
    value = game_rand() % 100;
    if (threshold >= value) {
        result->passed_07 = 1;
        return 1;
    }
    result->passed_07 = 0;
    return 0;
}
