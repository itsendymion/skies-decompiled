typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;

extern u32 battle_selected_slot;
extern void *battle_members[];

void battle_element_icon_colour(void *owner)
{
    void *selected = battle_members[battle_selected_slot];
    s8 mode = *(s8 *)((u8 *)selected + 0x100);
    u32 color;

    switch (mode) {
    case 0:
        color = 0xFF20FF0A;
        break;
    case 1:
        color = 0xFFFF4020;
        break;
    case 2:
        color = 0xFFC800FF;
        break;
    case 3:
        color = 0xFF0096FF;
        break;
    case 4:
        color = 0xFFFFC800;
        break;
    case 5:
        color = 0xFFDCDCDC;
        break;
    default:
        color = 0xFFFFFFFF;
        break;
    }

    *(u32 *)((u8 *)*(void **)((u8 *)owner + 4) + 0x14) = color;
}
