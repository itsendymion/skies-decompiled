typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct WindowEffectSetSpriteFrameInputPair {
    s16 first;
    s16 second;
} WindowEffectSetSpriteFrameInputPair;

typedef struct WindowEffectSetSpriteFrameInputQuad {
    s16 first;
    s16 second;
    s16 third;
    s16 fourth;
} WindowEffectSetSpriteFrameInputQuad;

typedef struct WindowEffectSetSpriteFrameState {
    u8 pad_00[4];
    u32 field_04;
    u32 field_08;
    u8 pad_0C[0x18];
    u32 field_24;
    u32 field_28;
    s16 value_2C;
    s16 value_2E;
    s16 value_30;
    s16 value_32;
    s16 value_34;
    s16 value_36;
    s16 value_38;
    s16 value_3A;
    u16 value_3C;
    s16 value_3E;
} WindowEffectSetSpriteFrameState;

void window_effect_set_sprite_frame(WindowEffectSetSpriteFrameState *state, const WindowEffectSetSpriteFrameInputPair *pair,
                 const WindowEffectSetSpriteFrameInputQuad *quad, s16 mode)
{
    state->value_2C = pair->first;
    state->value_2E = pair->second;

    switch (mode) {
    case 0:
    default:
        state->value_30 = pair->first / 2;
        state->value_32 = pair->second / 2;
        break;
    case 1:
        state->value_30 = 0;
        state->value_32 = 0;
        break;
    case 2:
        state->value_30 = pair->first;
        state->value_32 = 0;
        break;
    case 3:
        state->value_30 = 0;
        state->value_32 = pair->second;
        break;
    case 4:
        state->value_30 = pair->first;
        state->value_32 = pair->second;
        break;
    case 5:
        state->value_30 = pair->first / 2;
        state->value_32 = 0;
        break;
    case 6:
        state->value_30 = pair->first / 2;
        state->value_32 = pair->second;
        break;
    case 7:
        state->value_30 = 0;
        state->value_32 = pair->second / 2;
        break;
    case 8:
        state->value_30 = pair->first;
        state->value_32 = pair->second / 2;
        break;
    }

    state->value_34 = quad->first;
    state->value_36 = quad->second;
    state->value_38 = quad->third;
    state->value_3A = quad->fourth;
    state->value_3C = state->field_08;
    state->value_3E = 0;
    state->field_24 = state->field_04;
    state->field_28 = (u32)&state->value_2C;
}
