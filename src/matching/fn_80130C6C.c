typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Destination80130C6C {
    u8 pad_00[0x0C];
    u32 values_0C[8];
    u32 colors_2C[8];
} Destination80130C6C;

typedef struct GlobalOwner80130C6C {
    u8 pad_00[0x24];
    Destination80130C6C *destination_24;
} GlobalOwner80130C6C;

extern GlobalOwner80130C6C *ship_rank_panel;

void ship_rank_panel_colours_all(void)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        switch (ship_rank_panel->destination_24->values_0C[i]) {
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
