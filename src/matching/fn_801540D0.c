typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShipRouteOwnerRegisterMotionRecord {
    u32 mode;
    u32 slot;
    f32 value_a;
    f32 value_b;
    void *context;
    u32 word_014;
} ShipRouteOwnerRegisterMotionRecord;

typedef struct ShipRouteOwnerRegisterMotionBank {
    char pad_000[0x9c];
    ShipRouteOwnerRegisterMotionRecord mode0;
    ShipRouteOwnerRegisterMotionRecord mode1[8];
    ShipRouteOwnerRegisterMotionRecord output[8];
    ShipRouteOwnerRegisterMotionRecord input[32];
    ShipRouteOwnerRegisterMotionRecord mode3[8];
} ShipRouteOwnerRegisterMotionBank;

extern ShipRouteOwnerRegisterMotionBank *route_owners[2];

void ship_route_owner_register_motion(s32 index, s32 mode, s32 slot, void *context, f32 value_a, f32 value_b) {
    ShipRouteOwnerRegisterMotionRecord *record;

    if (mode != 2) {
        slot &= 7;
    }

    switch (mode) {
    case 0:
        record = &route_owners[index]->mode0;
        break;
    case 1:
        record = &route_owners[index]->mode1[slot];
        break;
    case 2:
        slot &= 31;
        record = &route_owners[index]->input[slot];
        break;
    case 3:
        record = &route_owners[index]->mode3[slot];
    }

    record->mode = mode;
    record->slot = slot;
    record->value_b = value_b;
    record->value_a = value_a;
    record->context = context;

    if (mode == 2 && slot < 8) {
        route_owners[index]->output[slot] = route_owners[index]->input[slot];
    }
}
