typedef signed int s32;

typedef struct Fn802281DCChild {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    unsigned char pad_24[0x20];
    s32 field_44;
} Fn802281DCChild;

typedef struct Fn802281DCState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    Fn802281DCChild *child_0C;
    s32 field_10;
    s32 field_14;
} Fn802281DCState;

void texture_cache_clear_record(Fn802281DCState *state) {
    Fn802281DCChild *child = state->child_0C;

    if (child != 0) {
        child->field_00 = -1;
        child->field_04 = 0;
        child->field_08 = 0;
        child->field_0C = 0;
        child->field_10 = 0;
        child->field_14 = 0;
        child->field_18 = 0;
        child->field_1C = 0;
        child->field_20 = 0;
        child->field_44 = 0;
    }

    state->field_08 = -1;
    state->field_00 = 0;
    state->field_04 = 0;
    state->child_0C = 0;
    state->field_14 = 0;
    state->field_10 = 0;
}
