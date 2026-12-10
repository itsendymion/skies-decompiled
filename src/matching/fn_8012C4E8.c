typedef unsigned char u8;
typedef signed char s8;

extern u8 *ship_command_wheel;
extern void *ship_hud_sprites2;
extern const float lbl_8034A430;
extern const float lbl_8034A434;

extern void ship_command_wheel_layout(void);
extern void *sprite_file_find_group(void *, int);

void ship_command_wheel_reset(void) {
    u8 *root;
    void *resource;

    ship_command_wheel_layout();

    root = ship_command_wheel;
    if (root != 0) {
        (*(s8 **)(root + 0x24))[6] = -1;
    }

    {
        u8 *inner;
        float value54;

        inner = *(u8 **)(ship_command_wheel + 0x24);
        value54 = lbl_8034A430;
        *(float *)(inner + 0x54) = value54;
        *(float *)(*(u8 **)(ship_command_wheel + 0x24) + 0x58) = lbl_8034A434;
    }
    (*(u8 **)(ship_command_wheel + 0x24))[0x5c] = 3;
    (*(u8 **)(ship_command_wheel + 0x24))[0x5d] = 3;
    *(int *)(*(u8 **)(ship_command_wheel + 0x24) + 0x50) = 0;

    *(void **)(*(u8 **)(ship_command_wheel + 0x28) + 0x30) = sprite_file_find_group(ship_hud_sprites2, 0x14);
    *(void **)(*(u8 **)(ship_command_wheel + 0x28) + 0x34) = sprite_file_find_group(ship_hud_sprites2, 0x14);
    *(void **)(*(u8 **)(ship_command_wheel + 0x28) + 0x38) = sprite_file_find_group(ship_hud_sprites2, 0x2d);
    {
        u8 *resource_root;
        float value0c;

        resource = sprite_file_find_group(ship_hud_sprites2, 0x2d);
        resource_root = ship_command_wheel;
        value0c = lbl_8034A434;
        *(void **)(*(u8 **)(resource_root + 0x28) + 0x3c) = resource;
        *(float *)(*(u8 **)(ship_command_wheel + 0x24) + 0xc) = value0c;
    }
}
