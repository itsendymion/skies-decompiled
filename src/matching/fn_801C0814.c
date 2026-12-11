typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShopCounterSetStepState {
    u8 pad_00[0x11C];
    u32 value;
    u32 pad_120;
    u32 step;
} ShopCounterSetStepState;

typedef struct ShopCounterSetStepObject {
    u8 pad_00[0x24];
    ShopCounterSetStepState *state;
} ShopCounterSetStepObject;

void shop_counter_set_step(ShopCounterSetStepObject *object)
{
    ShopCounterSetStepState *state = object->state;
    u32 value = state->value;

    if (value > 1000000) {
        state->step = 100000;
        return;
    }
    if (value > 100000) {
        state->step = 10000;
        return;
    }
    if (value > 10000) {
        state->step = 1000;
        return;
    }
    if (value > 1000) {
        state->step = 100;
        return;
    }
    if (value > 100) {
        state->step = 10;
        return;
    }
    if (value > 50) {
        state->step = 5;
        return;
    }
    state->step = 1;
}
