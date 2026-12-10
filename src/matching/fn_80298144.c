typedef signed int s32;

typedef struct Fn80298144Child {
    s32 field00;
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    unsigned char pad24[0x20];
    s32 field44;
} Fn80298144Child;

typedef struct Fn80298144State {
    s32 field00;
    s32 field04;
    s32 field08;
    Fn80298144Child *child;
    s32 field10;
    s32 field14;
} Fn80298144State;

extern s32 render_texture_live_count;

void render_texture_clear_released_record(Fn80298144State *state) {
    Fn80298144Child *child = state->child;

    if (child->field44 <= 0) {
        child->field00 = -1;
        child->field04 = 0;
        child->field08 = 0;
        child->field0C = 0;
        child->field10 = 0;
        child->field14 = 0;
        child->field18 = 0;
        child->field1C = 0;
        child->field20 = 0;
        render_texture_live_count--;
    }

    if (state->field10 <= 0) {
        state->field08 = -1;
        state->field00 = 0;
        state->field04 = 0;
        state->child = 0;
        state->field14 = 0;
    }
}
