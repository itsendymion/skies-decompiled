typedef unsigned char u8;
typedef signed char s8;

typedef struct ShipCommandWheelInitResourcesInner {
    u8 pad_00[4];
    s8 field_04;
    u8 field_05;
    u8 pad_06[0x4A];
    int field_50;
} ShipCommandWheelInitResourcesInner;

typedef struct ShipCommandWheelInitResourcesRoot {
    u8 pad_00[0x24];
    ShipCommandWheelInitResourcesInner *inner;
    void **resources;
} ShipCommandWheelInitResourcesRoot;

extern ShipCommandWheelInitResourcesRoot *ship_command_wheel;
extern void *ship_hud_sprites2;

extern void *sprite_file_find_group(void *table, int index);
extern void *sprite_copy_draw_context_head(const void *source);
extern void sprite_arena_release(void *allocation);
extern void ship_command_wheel_layout(void);

void ship_command_wheel_init_resources(void) {
    int state = ship_command_wheel->inner->field_50;
    void *resource;

    switch (state) {
    case 0:
        ship_command_wheel->inner->field_05 = 0;
        ship_command_wheel->resources[0] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[1] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[2] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[3] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[4] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[5] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[6] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel->resources[7] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
        ship_command_wheel_layout();
        break;
    case 1:
        sprite_arena_release(ship_command_wheel->resources[0]);
        sprite_arena_release(ship_command_wheel->resources[1]);
        sprite_arena_release(ship_command_wheel->resources[2]);
        sprite_arena_release(ship_command_wheel->resources[3]);
        sprite_arena_release(ship_command_wheel->resources[4]);
        sprite_arena_release(ship_command_wheel->resources[5]);
        sprite_arena_release(ship_command_wheel->resources[6]);
        sprite_arena_release(ship_command_wheel->resources[7]);
        ship_command_wheel->resources[0] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[1] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[2] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[3] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[4] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[5] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[6] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel->resources[7] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 0x12));
        ship_command_wheel_layout();
        break;
    case 2:
        sprite_arena_release(ship_command_wheel->resources[0]);
        sprite_arena_release(ship_command_wheel->resources[1]);
        sprite_arena_release(ship_command_wheel->resources[2]);
        sprite_arena_release(ship_command_wheel->resources[3]);
        sprite_arena_release(ship_command_wheel->resources[4]);
        sprite_arena_release(ship_command_wheel->resources[5]);
        sprite_arena_release(ship_command_wheel->resources[6]);
        sprite_arena_release(ship_command_wheel->resources[7]);
        ship_command_wheel->resources[0] = sprite_file_find_group(ship_hud_sprites2, 0x10);
        ship_command_wheel->resources[1] = sprite_file_find_group(ship_hud_sprites2, 0x0E);
        ship_command_wheel->resources[2] = sprite_file_find_group(ship_hud_sprites2, 0x0C);
        ship_command_wheel->resources[3] = sprite_file_find_group(ship_hud_sprites2, 0x0B);
        ship_command_wheel->resources[4] = sprite_file_find_group(ship_hud_sprites2, 0x0F);
        ship_command_wheel->resources[5] = sprite_file_find_group(ship_hud_sprites2, 0x0D);
        if (ship_command_wheel->inner->field_04 == 0) {
            resource = sprite_file_find_group(ship_hud_sprites2, 0x8C);
        } else {
            resource = sprite_file_find_group(ship_hud_sprites2, 0x8D);
        }
        ship_command_wheel->resources[6] = resource;
        ship_command_wheel->resources[7] = sprite_file_find_group(ship_hud_sprites2, 0x11);
        ship_command_wheel_layout();
        ship_command_wheel->inner->field_05 = 1;
        break;
    }
}
