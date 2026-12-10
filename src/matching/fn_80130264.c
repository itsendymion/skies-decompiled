typedef unsigned int u32;

typedef struct Destination {
    char pad_00[0x0C];
    u32 values_0C[8];
} Destination;

typedef struct GlobalOwner {
    char pad_00[0x24];
    Destination *destination_24;
} GlobalOwner;

extern GlobalOwner *ship_rank_panel;
extern void ship_rank_panel_colours_from_values(void);

void ship_rank_panel_set_selection_block(const u32 *source) {
    ship_rank_panel->destination_24->values_0C[0] = source[0];
    ship_rank_panel->destination_24->values_0C[1] = source[1];
    ship_rank_panel->destination_24->values_0C[2] = source[2];
    ship_rank_panel->destination_24->values_0C[3] = source[3];
    ship_rank_panel->destination_24->values_0C[4] = source[4];
    ship_rank_panel->destination_24->values_0C[5] = source[5];
    ship_rank_panel->destination_24->values_0C[6] = source[6];
    ship_rank_panel->destination_24->values_0C[7] = source[7];
    ship_rank_panel_colours_from_values();
}
