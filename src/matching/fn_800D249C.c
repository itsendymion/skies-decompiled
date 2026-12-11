typedef signed int s32;

typedef struct FadeLayerRangeTweenStartState {
    char pad_00[0x30];
    float second_30;
    float first_34;
    char pad_38[8];
    float fourth_40;
    float third_44;
    s32 mode_48;
} FadeLayerRangeTweenStartState;

extern FadeLayerRangeTweenStartState fade_layer_tweens;

void fade_layer_range_tween_start(s32 mode, void *unused, float first, float second,
                 float third, float fourth) {
    float bound;

    if (mode < 1) {
        return;
    }

    bound = 1.0f;
    if (bound < first) {
        first = bound;
    } else {
        bound = 0.0f;
        if (bound > first) {
            first = bound;
        }
    }

    bound = 1.0f;
    if (bound < second) {
        second = bound;
    } else {
        bound = 0.0f;
        if (bound > second) {
            second = bound;
        }
    }

    bound = 1.0f;
    if (bound < third) {
        third = bound;
    } else {
        bound = 0.0f;
        if (bound > third) {
            third = bound;
        }
    }

    bound = 1.0f;
    if (bound < fourth) {
        fourth = bound;
    } else {
        bound = 0.0f;
        if (bound > fourth) {
            fourth = bound;
        }
    }

    fade_layer_tweens.second_30 = second;
    fade_layer_tweens.fourth_40 = fourth;
    fade_layer_tweens.first_34 = first;
    fade_layer_tweens.third_44 = third;
    fade_layer_tweens.mode_48 = mode;
}
