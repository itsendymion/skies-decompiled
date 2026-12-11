typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;

typedef struct FadeLayerObjectShownGlobal {
    char pad_00[6];
    s16 state_06;
    char pad_08[0x22];
    u16 value_2A;
    char pad_2C[0x10];
    s32 value_3C;
} FadeLayerObjectShownGlobal;

typedef struct FadeLayerObjectShownLinked {
    char pad_00[0x34];
    s32 value_34;
} FadeLayerObjectShownLinked;

typedef struct FadeLayerObjectShownObject {
    char pad_00[0x184];
    s32 state_184;
    char pad_188[0x40];
    FadeLayerObjectShownLinked *linked_1C8;
} FadeLayerObjectShownObject;

extern FadeLayerObjectShownGlobal fade_layer_current;

int fade_layer_object_shown(FadeLayerObjectShownObject *object)
{
    int result;

    if (fade_layer_current.state_06 == 0) {
        object->state_184 = 0;
        result = 1;
    } else if (fade_layer_current.value_2A == 0xFFFF) {
        object->state_184 = 1;
        result = 0;
    } else if (object->linked_1C8 != 0) {
        if (fade_layer_current.value_3C == object->linked_1C8->value_34) {
            object->state_184 = 0;
            result = 1;
        } else {
            object->state_184 = 1;
            result = 0;
        }
    } else {
        object->state_184 = 0;
        result = 1;
    }

    return result;
}
