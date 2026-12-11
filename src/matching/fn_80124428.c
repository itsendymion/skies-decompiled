typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSpecValueMatchFlagObject {
    u8 pad_000[0x18C];
    f32 value_18C;
} ShipSpecValueMatchFlagObject;

typedef struct ShipSpecValueMatchFlagSpec {
    u8 pad_00[4];
    s8 kind_04;
    s8 sub_05;
} ShipSpecValueMatchFlagSpec;

typedef struct ShipSpecValueMatchFlagSlot {
    u8 pad_000[0x61C];
    s32 matched_61C;
} ShipSpecValueMatchFlagSlot;

__declspec(section ".sdata") extern ShipSpecValueMatchFlagSlot *route_owners[];

void ship_spec_value_match_flag(f32 value, ShipSpecValueMatchFlagObject *object, ShipSpecValueMatchFlagSpec *spec)
{
    s16 i;
    ShipSpecValueMatchFlagSlot *slot;

    switch (spec->kind_04) {
    case 0x18:
        if (spec->sub_05 == 1) {
            for (i = 0; i < 4; i++) {
                f32 levels[4] = {15.0f, 51.0f, 70.5f, 112.5f};

                if (object->value_18C == levels[i]) {
                    route_owners[1]->matched_61C = 1;
                    return;
                }
            }
        }
        break;
    case 0x19:
        if ((spec->sub_05 == 1) | (spec->sub_05 == 3)) {
            for (i = 0; i < 2; i++) {
                f32 levels[2];
                f32 low[2] = {30.0f, 90.0f};
                f32 high[2] = {2.0f, 64.0f};

                if (spec->sub_05 == 1) {
                    levels[0] = low[0];
                    levels[1] = low[1];
                } else {
                    levels[0] = high[0];
                    levels[1] = high[1];
                }
                if (object->value_18C == levels[i]) {
                    route_owners[1]->matched_61C = 1;
                    return;
                }
            }
        }
        break;
    case 0x23:
        if (spec->sub_05 != 1) {
            slot = route_owners[1];
            if (15.0f == object->value_18C) {
                slot->matched_61C = 1;
            }
        }
        break;
    case 0x1A:
        if (spec->sub_05 != 0) {
            if (spec->sub_05 == 1) {
                value = 20.0f;
            }
            if (spec->sub_05 == 3) {
                value = 32.0f;
            }
            slot = route_owners[1];
            if (object->value_18C == value) {
                slot->matched_61C = 1;
            }
        }
        break;
    }
}
