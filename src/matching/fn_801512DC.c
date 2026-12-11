typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed int s32;

typedef struct ShipCameraSlotSetupRoot {
    u8 pad_00[4];
    u8 *field_04;
    u8 pad_08[0xA4];
    u8 *field_AC;
} ShipCameraSlotSetupRoot;

typedef struct ShipCameraSlotSetupResource {
    u8 pad_00[0x1C8];
    u8 *field_1C8;
} ShipCameraSlotSetupResource;

typedef struct ShipCameraSlotSetupInput {
    s32 field_00;
    s32 mode_04;
    s32 field_08;
    s32 index_0C;
    s32 field_10;
    float value_14;
    float value_18;
    float value_1C;
    float value_20;
    float value_24;
    float value_28;
    float value_2C;
    float value_30;
    float value_34;
    float value_38;
    float value_3C;
    float value_40;
} ShipCameraSlotSetupInput;

extern void *memset(void *, int, u32);
extern ShipCameraSlotSetupRoot *route_owners[2];
extern void ship_input_limits_init(void *);
extern void ship_camera_track_store_references(void *, void *, void *, void *, void *, void *);
extern void ship_camera_clamp_parameter_banks(void *, int);
extern void ship_camera_restore_working_block(void *);
extern u8 *field_index_spawned_object(void *);
extern void ship_diagnostic_format(char *, int);
extern char ship_camera_setup_error[];

void ship_camera_slot_setup(u8 *slot, ShipCameraSlotSetupInput *input) {
    u8 *state = slot + 0x20;
    u8 *limit;
    ShipCameraSlotSetupRoot *root;
    ShipCameraSlotSetupRoot *other;
    ShipCameraSlotSetupResource *resource;
    u8 *first_data;
    u8 *second_data;
    u8 *object;
    u8 *context;
    s32 index;

    switch (input->mode_04) {
    case 1:
        goto mode_one;
    case 0:
        goto mode_zero;
    default:
        goto common;
    }

mode_zero:
    {
        limit = 0;
        memset(slot, 0, 0x214);
        ship_input_limits_init(state);
        *(u32 *)(slot + 0x0C) = 1;
        *(s32 *)(slot + 0x00) = input->field_00;
        *(s32 *)(slot + 0x04) = input->field_08;
        *(s32 *)(slot + 0x08) = input->index_0C;
        index = *(s32 *)(slot + 0x04);
        root = route_owners[index];
        resource = (ShipCameraSlotSetupResource *)root->field_AC;
        if (resource != 0) {
            limit = resource->field_1C8 + 0x44;
        }
        first_data = root->field_04;
        other = route_owners[index ^ 1];
        second_data = other->field_04;
        object = field_index_spawned_object(*(u8 **)(slot + 0x08));
        if (object == 0) {
            ship_diagnostic_format(ship_camera_setup_error,
                        *(u16 *)(*(u8 **)(object + 0x24) + 0x178));
        }
        context = *(u8 **)(object + 0x24);
        ship_camera_track_store_references(state, first_data + 0x38, first_data + 0x44,
                    limit, *(u8 **)(context + 0x1C8) + 0x44,
                    second_data + 0x38);
        *(s32 *)(state + 0x00) = input->field_10;
        *(float *)(state + 0x34) = input->value_14;
        *(float *)(state + 0x38) = input->value_18;
        *(float *)(state + 0x3C) = input->value_1C;
        *(float *)(state + 0x40) = input->value_20;
        *(float *)(state + 0x44) = input->value_24;
        *(float *)(state + 0x48) = input->value_28;
        *(float *)(state + 0x4C) = input->value_2C;
        *(float *)(state + 0x50) = input->value_30;
        *(float *)(state + 0x54) = input->value_34;
        *(float *)(state + 0x58) = input->value_38;
        *(float *)(state + 0x5C) = input->value_3C;
        *(float *)(state + 0x60) = input->value_40;
        goto common;
    }

mode_one:
    {
        *(float *)(state + 0x64) = input->value_14;
        *(float *)(state + 0x68) = input->value_18;
        *(float *)(state + 0x6C) = input->value_1C;
        *(float *)(state + 0x70) = input->value_20;
        *(float *)(state + 0x74) = input->value_24;
        *(float *)(state + 0x78) = input->value_28;
        *(float *)(state + 0x7C) = input->value_2C;
        *(float *)(state + 0x80) = input->value_30;
        *(float *)(state + 0x84) = input->value_34;
        *(float *)(state + 0x88) = input->value_38;
        *(float *)(state + 0x8C) = input->value_3C;
        *(float *)(state + 0x90) = input->value_40;
    }

common:
    ship_camera_clamp_parameter_banks(state, 1);
    ship_camera_restore_working_block(state);
}
