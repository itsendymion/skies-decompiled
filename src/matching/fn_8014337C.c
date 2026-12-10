typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *ship_battle_table;
extern u8 magic_records[];

/* ship_side_records is defined `u8 *ship_side_records(void)`: it ignores the argument
   and returns its record-array base, which this caller discards. */
extern void ship_side_records(s32 slot);
extern void ship_enemy_cannon_shot(s8 *card, s32 target, s32 slot);
extern void ship_command_records_process_64_75(u8 *entry, s32 slot);

void ship_apply_played_card(s32 slot)
{
    s32 i;
    s16 *flags;
    s8 *card;
    u8 *player;
    u8 *scores;
    u8 *record;

    card = (s8 *)(ship_battle_table + slot * 0x3E + 0x52);
    ship_side_records(slot);
    player = ship_battle_table + slot * 0x90;
    scores = player + 0x124;
    switch (card[0]) {
    case 3:
        *(s16 *)(card + 0x0E) |= 2;
        break;
    case 4:
        switch (card[5]) {
        case 1:
            for (i = slot; i <= card[8]; i++) {
                ship_enemy_cannon_shot(card, i, slot);
            }
            break;
        case 2:
            ship_enemy_cannon_shot(card, card[8], slot);
            break;
        case 0:
        case 3:
            ship_enemy_cannon_shot(card, slot, slot);
            break;
        }
        break;
    case 5:
        record = player + slot * 0x10 + 0x134;
        record[0] = card[0];
        record[1] = card[1];
        record[2] = card[2];
        record[3] = card[3];
        record[4] = card[5];
        record[5] = *(s16 *)(card + 6);
        record[6] = card[9];
        *(s16 *)(record + 8) = *(s16 *)(card + 0x0C);
        *(s16 *)(record + 0x0A) = *(s16 *)(card + 0x14);
        record[7] = 1;
        if (ship_battle_table[0x29] & 4) {
            if ((s8)magic_records[*(s16 *)(card + 0x0C) * 0x30 + 0x24] == 0) {
                record[7] = 0;
            }
        } else if (*(s16 *)(ship_battle_table + 2) & 8) {
            record[7] = 0;
        } else {
            flags = (s16 *)(ship_battle_table + 0x32);
            if (flags[slot * 0x1F] == 0xFF) {
                record[7] = 0;
            }
        }
        break;
    case 6:
        break;
    }
    for (i = 0; i < 8; i++) {
        ship_command_records_process_64_75(scores + i * 0x10 + 0x10, slot);
        *(s32 *)(scores + 0x0C) += *(s32 *)(scores + i * 0x10 + 0x1C);
    }
}
