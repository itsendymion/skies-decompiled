typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipRankPanelColoursFromValuesDestination {
    unsigned char pad_00[0x0C];
    u32 values_0C[8];
    u32 colors_2C[8];
    unsigned char pad_4C[0x48];
    s8 start_94;
} ShipRankPanelColoursFromValuesDestination;

typedef struct ShipRankPanelColoursFromValuesGlobalOwner {
    unsigned char pad_00[0x24];
    ShipRankPanelColoursFromValuesDestination *destination_24;
} ShipRankPanelColoursFromValuesGlobalOwner;

extern ShipRankPanelColoursFromValuesGlobalOwner *ship_rank_panel;

void ship_rank_panel_colours_from_values(void)
{
    s32 start;
    s32 i;

    start = ship_rank_panel->destination_24->start_94;
    for (i = start; i < 8; i++) {
        switch (ship_rank_panel->destination_24->values_0C[i - start]) {
        case 0:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFF40DC40;
            break;
        case 4:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFF40DCDC;
            break;
        case 1:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFFDCDC40;
            break;
        case 5:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFFDC7040;
            break;
        case 2:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFFDC4040;
            break;
        case 3:
            ship_rank_panel->destination_24->colors_2C[i] = 0;
            break;
        default:
            ship_rank_panel->destination_24->colors_2C[i] = 0xFF40DC40;
            break;
        }
    }
}
