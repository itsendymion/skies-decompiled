typedef signed char s8;
typedef unsigned short u16;

extern s8 *ship_battle_table;
extern int enemy_ship_id;
extern int party_ship_id;
extern int ship_route_entry_index;

extern void *ship_crew_entry_find(int id);

void ship_crew_status_flags(int selector)
{
    s8 value;
    u16 flags = 0;
    void *state;
    int index = ship_route_entry_index;

    if (selector == 0) {
        value = ship_battle_table[index * 0x3e + 0x50];
    } else {
        value = ship_battle_table[index * 0x3e + 0x68];
    }

    if (selector == 0) {
        state = ship_crew_entry_find(party_ship_id);
    } else {
        state = ship_crew_entry_find(enemy_ship_id);
    }

    if (value & 0x2) {
        flags |= 0x400;
    }
    if (value & 0x1) {
        flags |= 0x200;
    }
    if (value & 0x4) {
        flags |= 0x80;
    }
    if (value & 0x8) {
        flags |= 0x20;
    }

    *(u16 *)((char *)state + 0x4) = flags;
}
