typedef signed char s8;

typedef struct Payload {
    char pad_00[0xAE];
    s8 mode_AE;
} Payload;

typedef struct ResourcePair {
    void *first_00;
    void *second_04;
} ResourcePair;

typedef struct Task {
    char pad_00[0x24];
    Payload *payload_24;
    ResourcePair *resources_28;
} Task;

extern Task *ship_choice_grid;
extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;
extern void *sprite_file_find_group(void *owner, int id);

void ship_grid_panel_set_mode(s8 mode) {
    ship_choice_grid->payload_24->mode_AE = mode;
    if (mode == 3) {
        ship_choice_grid->resources_28->first_00 = sprite_file_find_group(ship_hud_sprites2, 0x52);
        ship_choice_grid->resources_28->second_04 = sprite_file_find_group(ship_hud_sprites2, 0x53);
    } else {
        ship_choice_grid->resources_28->first_00 = sprite_file_find_group(ship_hud_sprites3, 0x52);
        ship_choice_grid->resources_28->second_04 = sprite_file_find_group(ship_hud_sprites3, 0x53);
    }
}
