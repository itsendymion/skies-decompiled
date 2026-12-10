typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn80130040State {
    u8 pad0[0x24];
    u8 *field_24;
} Fn80130040State;

extern Fn80130040State *ship_rank_panel;

void ship_rank_panel_colours_all(void);

/* Recolour the panel (ship_rank_panel_colours_all), then copy the eight cached words at
   payload +0xC8..+0xE4 into the published block at +0xA8..+0xC4. */
void ship_rank_panel_recolour_and_publish(void) {
    ship_rank_panel_colours_all();

    *(u32 *)(ship_rank_panel->field_24 + 0xA8) = *(u32 *)(ship_rank_panel->field_24 + 0xC8);
    *(u32 *)(ship_rank_panel->field_24 + 0xAC) = *(u32 *)(ship_rank_panel->field_24 + 0xCC);
    *(u32 *)(ship_rank_panel->field_24 + 0xB0) = *(u32 *)(ship_rank_panel->field_24 + 0xD0);
    *(u32 *)(ship_rank_panel->field_24 + 0xB4) = *(u32 *)(ship_rank_panel->field_24 + 0xD4);
    *(u32 *)(ship_rank_panel->field_24 + 0xB8) = *(u32 *)(ship_rank_panel->field_24 + 0xD8);
    *(u32 *)(ship_rank_panel->field_24 + 0xBC) = *(u32 *)(ship_rank_panel->field_24 + 0xDC);
    *(u32 *)(ship_rank_panel->field_24 + 0xC0) = *(u32 *)(ship_rank_panel->field_24 + 0xE0);
    *(u32 *)(ship_rank_panel->field_24 + 0xC4) = *(u32 *)(ship_rank_panel->field_24 + 0xE4);
}
