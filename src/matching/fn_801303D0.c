typedef unsigned char u8;
typedef int s32;

typedef struct ShipRankPanelTaskState {
    u8 pad0[0x18];
    u8 flags;
    u8 mode;
} ShipRankPanelTaskState;

typedef struct ShipRankPanelTaskGlobal {
    u8 pad0[0x28];
    void **field_28;
} ShipRankPanelTaskGlobal;

extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;
extern ShipRankPanelTaskGlobal *ship_rank_panel;
extern void *ship_rank_icons[];

extern void *sprite_file_find_group(void *, s32);
extern void *arena_allocate_tracked(s32);
extern s32 ship_rank_panel_run(void);
extern void ship_rank_panel_payload_init(void *);

/* Panel task callback: states 0/0xFE load the seven panel resources and the
   2x4 rank icon table ship_rank_icons; state 1 runs ship_rank_panel_run each frame;
   state 2 -> 0xFF; 0xFF sets the task end flag. */
void ship_rank_panel_task(ShipRankPanelTaskState *arg0) {
    void *item;

    switch (arg0->mode) {
    case 0:
    case 0xFE:
        /* seven resource handles from table ship_hud_sprites2 */
        ship_rank_panel->field_28 = arena_allocate_tracked(0x1C);

        item = sprite_file_find_group(ship_hud_sprites2, 0x64);
        ship_rank_panel->field_28[0] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x66);
        ship_rank_panel->field_28[2] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x67);
        ship_rank_panel->field_28[5] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x65);
        ship_rank_panel->field_28[3] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x68);
        ship_rank_panel->field_28[4] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x83);
        ship_rank_panel->field_28[1] = item;
        item = sprite_file_find_group(ship_hud_sprites2, 0x84);
        ship_rank_panel->field_28[6] = item;

        /* the argument is unused by ship_rank_panel_payload_init */
        ship_rank_panel_payload_init(item);

        /* rank icons: row 0 from ship_hud_sprites2, row 1 from ship_hud_sprites3 */
        ship_rank_icons[0] = sprite_file_find_group(ship_hud_sprites2, 0x84);
        ship_rank_icons[1] = sprite_file_find_group(ship_hud_sprites2, 0x85);
        ship_rank_icons[2] = sprite_file_find_group(ship_hud_sprites2, 0x86);
        ship_rank_icons[3] = sprite_file_find_group(ship_hud_sprites2, 0x87);
        ship_rank_icons[4] = sprite_file_find_group(ship_hud_sprites3, 0x84);
        ship_rank_icons[5] = sprite_file_find_group(ship_hud_sprites3, 0x85);
        ship_rank_icons[6] = sprite_file_find_group(ship_hud_sprites3, 0x86);
        ship_rank_icons[7] = sprite_file_find_group(ship_hud_sprites3, 0x87);
        arg0->mode = 1;
        break;
    case 1:
        /* ship_rank_panel_run always returns 1, so only ship_rank_panel_request_finish ends state 1 */
        if (ship_rank_panel_run() == 0) {
            arg0->mode = 2;
        }
        break;
    case 2:
        arg0->mode = 0xFF;
        break;
    case 0xFF:
        /* task end flag */
        arg0->flags |= 0x40;
        break;
    }
}
