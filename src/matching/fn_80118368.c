typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct PlayerApplyRouteCommandRouteRecord {
    u8 pad_00[0x24];
    u16 field_24;
    u16 field_26;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
} PlayerApplyRouteCommandRouteRecord;

typedef struct PlayerApplyRouteCommandRouteObject {
    u8 pad_000[0x38];
    f32 value_038;
    f32 value_03c;
    f32 value_040;
    s32 value_044;
    s32 value_048;
    s32 value_04c;
    u8 pad_050[0x104 - 0x50];
    f32 value_104;
    f32 value_108;
    f32 value_10c;
    s32 value_110;
    s32 value_114;
    s32 value_118;
    u8 pad_11c[0x170 - 0x11c];
    u16 state_170;
    u16 state_172;
    u8 pad_174[0x1b8 - 0x174];
    PlayerApplyRouteCommandRouteRecord *record_1b8;
    void *resource_1bc;
} PlayerApplyRouteCommandRouteObject;

typedef struct PlayerApplyRouteCommandRouteCommand {
    s32 kind_00;
    s32 limit_04;
    f32 values_08[6];
} PlayerApplyRouteCommandRouteCommand;

extern PlayerApplyRouteCommandRouteCommand placement_command_block;
extern const f32 lbl_80349E68;
extern const f32 lbl_80349E90;

extern void collision_list_update_world(void *resource);
extern void ground_probe_state_init(s32 first, u16 second, PlayerApplyRouteCommandRouteRecord *record);

void player_apply_route_command(PlayerApplyRouteCommandRouteObject *object) {
    f32 value;
    s32 converted;
    u16 saved;
    u16 limit;

    if (placement_command_block.kind_00 == 0) {
        return;
    }

    if (lbl_80349E90 != placement_command_block.values_08[0]) {
        value = placement_command_block.values_08[0];
        object->value_104 = value;
        object->value_038 = value;
        placement_command_block.values_08[0] = lbl_80349E90;
    }

    if (lbl_80349E90 != placement_command_block.values_08[1]) {
        value = placement_command_block.values_08[1];
        object->value_108 = value;
        object->value_03c = value;
        placement_command_block.values_08[1] = lbl_80349E90;
    }

    if (lbl_80349E90 != placement_command_block.values_08[2]) {
        value = placement_command_block.values_08[2];
        object->value_10c = value;
        object->value_040 = value;
        placement_command_block.values_08[2] = lbl_80349E90;
    }

    if (lbl_80349E90 != placement_command_block.values_08[3]) {
        converted = (s32)(lbl_80349E68 * placement_command_block.values_08[3]);
        object->value_110 = converted;
        object->value_044 = converted;
        placement_command_block.values_08[3] = lbl_80349E90;
    }

    if (lbl_80349E90 != placement_command_block.values_08[4]) {
        converted = (s32)(lbl_80349E68 * placement_command_block.values_08[4]);
        object->value_114 = converted;
        object->value_048 = converted;
        placement_command_block.values_08[4] = lbl_80349E90;
    }

    if (lbl_80349E90 != placement_command_block.values_08[5]) {
        converted = (s32)(lbl_80349E68 * placement_command_block.values_08[5]);
        object->value_118 = converted;
        object->value_04c = converted;
        placement_command_block.values_08[5] = lbl_80349E90;
    }

    if (placement_command_block.kind_00 != 1) {
        object->state_170 = 0x16;
        object->state_172 = 0;
    }

    if (placement_command_block.limit_04 != 0x7FFFFFFF) {
        limit = (u16)placement_command_block.limit_04;
        saved = object->record_1b8->field_30;
        ground_probe_state_init(0xFFFF, limit,
                     object->record_1b8);
        object->record_1b8->field_30 = saved;
        placement_command_block.limit_04 = 0x7FFFFFFF;
    }

    if (object->resource_1bc != 0) {
        collision_list_update_world(object->resource_1bc);
    }

    placement_command_block.kind_00 = 0;
}
