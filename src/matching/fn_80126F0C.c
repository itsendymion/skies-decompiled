typedef unsigned int u32;
typedef float f32;

typedef struct ShipObjectCopyTransformStateState {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0C;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1C;
    u32 value_20;
    u32 flags_24;
    u32 value_28;
    u32 value_2C;
    u32 value_30;
    u32 value_34;
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
} ShipObjectCopyTransformStateState;

void ship_object_copy_transform_state(const ShipObjectCopyTransformStateState *source,
                 ShipObjectCopyTransformStateState *destination) {
    if (destination->flags_24 & 0x400) {
        return;
    }

    destination->x_38 = source->x_38;
    destination->y_3C = source->y_3C;
    destination->z_40 = source->z_40;

    if (!(destination->flags_24 & 0x80)) {
        destination->value_44 = source->value_44;
    }
    if (!(destination->flags_24 & 0x100)) {
        destination->value_48 = source->value_48;
    }
    if (destination->flags_24 & 0x200) {
        return;
    }
    destination->value_4C = source->value_4C;
}
