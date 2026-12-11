typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSideGatherBoundsNode {
    s32 type;
    char pad_004[0x44];
    u32 value_048;
    u32 value_04C;
} ShipSideGatherBoundsNode;

typedef struct ShipSideGatherBoundsState {
    char pad_000[0x10];
    ShipSideGatherBoundsNode *node;
    char pad_014[0x30];
    f32 value_044;
    f32 value_048;
    f32 value_04C;
} ShipSideGatherBoundsState;

typedef struct ShipSideGatherBoundsObject {
    char pad_000[0x1C8];
    ShipSideGatherBoundsState *state;
} ShipSideGatherBoundsObject;

typedef struct ShipSideGatherBoundsRoot {
    char pad_000[0x184];
    ShipSideGatherBoundsObject *object_184;
    char pad_188[0x14];
    ShipSideGatherBoundsObject *object_19C;
    char pad_1A0[0x14];
    ShipSideGatherBoundsObject *object_1B4;
    char pad_1B8[0x14];
    ShipSideGatherBoundsObject *object_1CC;
    char pad_1D0[0x424];
    f32 value_5F4;
    f32 value_5F8;
    f32 value_5FC;
    s32 valid;
} ShipSideGatherBoundsRoot;

typedef struct ShipSideGatherBoundsOutput {
    f32 value_000;
    f32 value_004;
    f32 value_008;
    f32 value_00C;
    f32 value_010;
    f32 value_014;
    f32 value_018;
    f32 value_01C;
    f32 value_020;
    f32 value_024;
    f32 value_028;
    f32 value_02C;
    f32 value_030;
    f32 value_034;
    f32 value_038;
    f32 value_03C;
    f32 value_040;
    f32 value_044;
    f32 value_048;
    f32 value_04C;
    f32 value_050;
} ShipSideGatherBoundsOutput;

extern ShipSideGatherBoundsRoot *route_owners[2];
extern const double lbl_8034A8D0;
extern const f32 lbl_8034A8DC;
extern const f32 lbl_8034A8F0;
extern const f32 lbl_8034A8F4;

void ship_side_gather_bounds(s32 side, ShipSideGatherBoundsOutput *output)
{
    ShipSideGatherBoundsRoot *root = route_owners[side];
    s32 type;
    u32 value;

    if (root->valid == 0) {
        output->value_008 = lbl_8034A8DC;
        output->value_00C = lbl_8034A8DC;
        output->value_000 = lbl_8034A8DC;
        output->value_004 = lbl_8034A8DC;
        output->value_010 = lbl_8034A8DC;
        output->value_014 = lbl_8034A8F0;
        output->value_018 = lbl_8034A8F0;
        output->value_01C = lbl_8034A8F0;
        output->value_020 = lbl_8034A8F0;
        output->value_024 = lbl_8034A8F0;
        output->value_028 = lbl_8034A8F0;
        output->value_02C = lbl_8034A8F0;
        output->value_030 = lbl_8034A8F0;
        output->value_044 = lbl_8034A8F0;
        output->value_048 = lbl_8034A8F0;
        output->value_04C = lbl_8034A8F4;
        output->value_050 = lbl_8034A8F4;
        output->value_034 = lbl_8034A8F0;
        output->value_038 = lbl_8034A8F0;
        output->value_03C = lbl_8034A8F4;
        output->value_040 = lbl_8034A8F4;
    } else {
        output->value_008 = root->object_184->state->value_044;
        output->value_00C = -root->object_19C->state->value_044;
        output->value_000 = root->object_1B4->state->value_04C;
        output->value_004 = -root->object_1CC->state->value_04C;
        output->value_010 = root->value_5F8;

        type = root->object_1B4->state->node->type;
        if (type > 0x12) {
            value = root->object_1B4->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_014 = (f32)(value >> 1);

        type = root->object_1B4->state->node->type;
        if (type > 0x12) {
            value = root->object_1B4->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_018 = (f32)(value >> 1);

        type = root->object_1B4->state->node->type;
        if (type > 0x11) {
            value = root->object_1B4->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_01C = (f32)(value >> 1);

        type = root->object_1B4->state->node->type;
        if (type > 0x11) {
            value = root->object_1B4->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_020 = (f32)(value >> 1);

        type = root->object_1CC->state->node->type;
        if (type > 0x12) {
            value = root->object_1CC->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_024 = (f32)(value >> 1);

        type = root->object_1CC->state->node->type;
        if (type > 0x12) {
            value = root->object_1CC->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_028 = (f32)(value >> 1);

        type = root->object_1CC->state->node->type;
        if (type > 0x11) {
            value = root->object_1CC->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_02C = (f32)(value >> 1);

        type = root->object_1CC->state->node->type;
        if (type > 0x11) {
            value = root->object_1CC->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_030 = (f32)(value >> 1);

        type = root->object_184->state->node->type;
        if (type > 0x12) {
            value = root->object_184->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_034 = (f32)(value >> 1);

        type = root->object_184->state->node->type;
        if (type > 0x12) {
            value = root->object_184->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_038 = (f32)(value >> 1);

        type = root->object_184->state->node->type;
        if (type > 0x11) {
            value = root->object_184->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_03C = (f32)(value >> 1);

        type = root->object_184->state->node->type;
        if (type > 0x11) {
            value = root->object_184->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_040 = (f32)(value >> 1);

        type = root->object_19C->state->node->type;
        if (type > 0x12) {
            value = root->object_19C->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_044 = (f32)(value >> 1);

        type = root->object_19C->state->node->type;
        if (type > 0x12) {
            value = root->object_19C->state->node->value_04C;
        } else {
            value = 0;
        }
        output->value_048 = (f32)(value >> 1);

        type = root->object_19C->state->node->type;
        if (type > 0x11) {
            value = root->object_19C->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_04C = (f32)(value >> 1);

        type = root->object_19C->state->node->type;
        if (type > 0x11) {
            value = root->object_19C->state->node->value_048;
        } else {
            value = 0;
        }
        output->value_050 = (f32)(value >> 1);
    }
}
