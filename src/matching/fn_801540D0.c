typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801540D0Record {
    u32 mode;
    u32 slot;
    f32 value_a;
    f32 value_b;
    void *context;
    u32 word_014;
} Fn801540D0Record;

typedef struct Fn801540D0Bank {
    char pad_000[0x9c];
    Fn801540D0Record mode0;
    Fn801540D0Record mode1[8];
    Fn801540D0Record output[8];
    Fn801540D0Record input[32];
    Fn801540D0Record mode3[8];
} Fn801540D0Bank;

extern Fn801540D0Bank *route_owners[2];

void ship_route_owner_register_motion(s32 index, s32 mode, s32 slot, void *context, f32 value_a, f32 value_b) {
    Fn801540D0Record *record;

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
