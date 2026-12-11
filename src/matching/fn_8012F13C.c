typedef struct ShipBattleListLoadResourcesState {
    unsigned char pad[0x28];
    void **field_28;
} ShipBattleListLoadResourcesState;

extern void *ship_hud_sprites2;
extern ShipBattleListLoadResourcesState *ship_battle_list;

void *arena_allocate_tracked(int size);
void *sprite_file_find_group(void *table, int index);
void ship_battle_list_reset_payload(void);

void ship_battle_list_load_resources(void) {
    ship_battle_list->field_28 = arena_allocate_tracked(0x40);
    ship_battle_list->field_28[0x00] = sprite_file_find_group(ship_hud_sprites2, 0x38);
    ship_battle_list->field_28[0x01] = sprite_file_find_group(ship_hud_sprites2, 0x39);
    ship_battle_list->field_28[0x02] = sprite_file_find_group(ship_hud_sprites2, 0x3A);
    ship_battle_list->field_28[0x03] = sprite_file_find_group(ship_hud_sprites2, 0x3B);
    ship_battle_list->field_28[0x04] = sprite_file_find_group(ship_hud_sprites2, 0x3C);
    ship_battle_list->field_28[0x05] = sprite_file_find_group(ship_hud_sprites2, 0x3D);
    ship_battle_list->field_28[0x06] = sprite_file_find_group(ship_hud_sprites2, 0x3E);
    ship_battle_list->field_28[0x07] = sprite_file_find_group(ship_hud_sprites2, 0x3F);
    ship_battle_list->field_28[0x08] = sprite_file_find_group(ship_hud_sprites2, 0x20);
    ship_battle_list->field_28[0x09] = sprite_file_find_group(ship_hud_sprites2, 0x1F);
    ship_battle_list->field_28[0x0A] = sprite_file_find_group(ship_hud_sprites2, 0x20);
    ship_battle_list->field_28[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x40);
    ship_battle_list->field_28[0x0C] = sprite_file_find_group(ship_hud_sprites2, 0x34);
    ship_battle_list->field_28[0x0D] = sprite_file_find_group(ship_hud_sprites2, 0x36);
    ship_battle_list->field_28[0x0E] = sprite_file_find_group(ship_hud_sprites2, 0x37);
    ship_battle_list->field_28[0x0F] = sprite_file_find_group(ship_hud_sprites2, 0x48);
    ship_battle_list_reset_payload();
}
