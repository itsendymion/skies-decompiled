typedef unsigned char u8;
typedef signed char s8;

typedef struct ShipCommandWheelLoadResourcesInner {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    s8 field_04;
    u8 field_05;
    u8 pad_06[6];
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
    float field_28;
    float field_2c;
    float values[8];
    u8 pad_50[0x0e];
    s8 field_5e;
    u8 field_5f[8];
} ShipCommandWheelLoadResourcesInner;

typedef struct ShipCommandWheelLoadResourcesResources {
    void *field_00;
    void *field_04;
    void *field_08;
    void *field_0c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    void *field_20;
    void *field_24;
    void *field_28;
    void *field_2c;
    void *field_30;
    void *field_34;
    void *field_38;
    void *field_3c;
    void *field_40;
    void *field_44;
} ShipCommandWheelLoadResourcesResources;

typedef struct ShipCommandWheelLoadResourcesRoot {
    u8 pad_00[0x24];
    ShipCommandWheelLoadResourcesInner *inner;
    ShipCommandWheelLoadResourcesResources *resources;
} ShipCommandWheelLoadResourcesRoot;

typedef struct ShipCommandWheelLoadResourcesLoopCursor {
    s8 index;
    int offset;
} ShipCommandWheelLoadResourcesLoopCursor;

extern ShipCommandWheelLoadResourcesRoot *ship_command_wheel;
extern void *ship_hud_sprites2;
extern const float lbl_8034A430;
extern const float lbl_8034A434;
extern const float lbl_8034A438;

extern ShipCommandWheelLoadResourcesResources *arena_allocate_tracked(int size);
extern void *sprite_file_find_group(void *table, int index);

void ship_command_wheel_load_resources(void) {
    ShipCommandWheelLoadResourcesLoopCursor cursor;
    void *resource;

    ship_command_wheel->resources = arena_allocate_tracked(0x48);
    ship_command_wheel->resources->field_00 = sprite_file_find_group(ship_hud_sprites2, 0x10);
    ship_command_wheel->resources->field_04 = sprite_file_find_group(ship_hud_sprites2, 0x0e);
    ship_command_wheel->resources->field_08 = sprite_file_find_group(ship_hud_sprites2, 0x0c);
    ship_command_wheel->resources->field_0c = sprite_file_find_group(ship_hud_sprites2, 0x0b);
    ship_command_wheel->resources->field_10 = sprite_file_find_group(ship_hud_sprites2, 0x0f);
    ship_command_wheel->resources->field_14 = sprite_file_find_group(ship_hud_sprites2, 0x0d);
    if (ship_command_wheel->inner->field_04 == 0) {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8c);
    } else {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8d);
    }
    ship_command_wheel->resources->field_18 = resource;
    ship_command_wheel->resources->field_1c = sprite_file_find_group(ship_hud_sprites2, 0x11);
    ship_command_wheel->resources->field_20 = sprite_file_find_group(ship_hud_sprites2, 0x09);
    ship_command_wheel->resources->field_24 = sprite_file_find_group(ship_hud_sprites2, 0x0a);
    ship_command_wheel->resources->field_28 = sprite_file_find_group(ship_hud_sprites2, 0x1b);
    ship_command_wheel->resources->field_2c = sprite_file_find_group(ship_hud_sprites2, 0x1c);
    ship_command_wheel->resources->field_30 = sprite_file_find_group(ship_hud_sprites2, 0x14);
    ship_command_wheel->resources->field_34 = sprite_file_find_group(ship_hud_sprites2, 0x14);
    ship_command_wheel->resources->field_38 = sprite_file_find_group(ship_hud_sprites2, 0x2d);
    ship_command_wheel->resources->field_3c = sprite_file_find_group(ship_hud_sprites2, 0x2d);
    ship_command_wheel->resources->field_40 = sprite_file_find_group(ship_hud_sprites2, 0x1d);
    resource = sprite_file_find_group(ship_hud_sprites2, 0x1e);
    ship_command_wheel->resources->field_44 = resource;

    ship_command_wheel->inner->field_10 = lbl_8034A434;
    ship_command_wheel->inner->values[0] = lbl_8034A430;
    ship_command_wheel->inner->field_14 = lbl_8034A434;
    ship_command_wheel->inner->values[1] = lbl_8034A430;
    ship_command_wheel->inner->field_18 = lbl_8034A434;
    ship_command_wheel->inner->values[2] = lbl_8034A430;
    ship_command_wheel->inner->field_1c = lbl_8034A434;
    ship_command_wheel->inner->values[3] = lbl_8034A430;
    ship_command_wheel->inner->field_20 = lbl_8034A434;
    ship_command_wheel->inner->values[4] = lbl_8034A430;
    ship_command_wheel->inner->field_24 = lbl_8034A434;
    ship_command_wheel->inner->values[5] = lbl_8034A430;
    ship_command_wheel->inner->field_28 = lbl_8034A434;
    ship_command_wheel->inner->values[6] = lbl_8034A430;
    ship_command_wheel->inner->field_2c = lbl_8034A434;
    ship_command_wheel->inner->values[7] = lbl_8034A430;
    ship_command_wheel->inner->field_0c = lbl_8034A434;
    cursor.index = 0;
    cursor.offset = cursor.index;
    ship_command_wheel->inner->field_5e = 0x0f;

    for (; cursor.index < 8; cursor.offset += 4, cursor.index++) {
        if (0x0f & (1 << cursor.index)) {
            *(float *)((u8 *)ship_command_wheel->inner + 0x30 + cursor.offset) = lbl_8034A430;
        } else {
            *(float *)((u8 *)ship_command_wheel->inner + 0x30 + cursor.offset) = lbl_8034A438;
        }
    }

    ship_command_wheel->inner->field_03 = 0;
    ship_command_wheel->inner->field_04 = 0;
    if (ship_command_wheel->inner->field_04 == 0) {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8c);
    } else {
        resource = sprite_file_find_group(ship_hud_sprites2, 0x8d);
    }
    ship_command_wheel->resources->field_18 = resource;
    ship_command_wheel->inner->field_02 = 0;
    ship_command_wheel->inner->field_5f[0] = 0;
    ship_command_wheel->inner->field_5f[1] = 0;
    ship_command_wheel->inner->field_5f[2] = 0;
    ship_command_wheel->inner->field_5f[3] = 0;
    ship_command_wheel->inner->field_5f[4] = 0;
    ship_command_wheel->inner->field_5f[5] = 0;
    ship_command_wheel->inner->field_5f[6] = 0;
    ship_command_wheel->inner->field_5f[7] = 0;
    ship_command_wheel->inner->field_5f[0] = 1;
    ship_command_wheel->inner->field_05 = 1;
}
