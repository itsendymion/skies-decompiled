typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern u8 game_progress[];
extern void inventory_add_count(s16 id, s32 mode);

void ship_equipment_add_to_inventory(void)
{
    u8 *state = game_progress + 0x1568;
    s32 i;

    for (i = 0; i < 5; i++) {
        s16 id = *(s16 *)(state + 0x18 + i * 2);
        if (id != -1) {
            inventory_add_count(id, 1);
        }
    }

    for (i = 0; i < 3; i++) {
        s16 id = *(s16 *)(state + 0x22 + i * 2);
        if (id != -1) {
            inventory_add_count(id, 1);
        }
    }
}
