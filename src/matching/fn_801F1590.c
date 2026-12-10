typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

extern u8 weapon_records[];
extern u8 game_progress[];

extern s32 equipment_check_usable(s32 arg0, s16 arg1);
extern u32 item_data_row(s16 arg0);
extern u32 item_description_text(s16 arg0);

/*
 * Equipment query row builder (called by inventory_query_equipment): walks `count` 4-byte inventory
 * entries, keeps ids usable by the owner (equipment_check_usable == 2), skips page * 6 of them and
 * fills up to six 0x14-byte rows at out + 0x10; writes the page count to out[9].
 */
void inventory_query_equipment_rows(u8 *out, s16 *ids, s32 count, s32 mode) {
    u8 *cursor;
    s16 *match10;
    s16 *match12;
    s16 *match14;
    s16 *match1580;
    s16 *match158a;
    s16 id;
    s32 i;
    s32 valid_seen;
    s32 accepted;
    s32 table_index;

    cursor = out;
    accepted = 0;
    valid_seen = 0;
    i = 0;
    table_index = *(s32 *)out; /* query owner (member index) */
    match10 = (s16 *)(game_progress + (table_index * 0x5C) + 0x10); /* member slot +0x10 (mode 1) */
    match1580 = (s16 *)(game_progress + (table_index * 2) + 0x1580); /* slot array +0x1580 (mode 6) */
    match12 = (s16 *)(game_progress + (table_index * 0x5C) + 0x12);
    match14 = (s16 *)(game_progress + (table_index * 0x5C) + 0x14);
    match158a = (s16 *)(game_progress + (table_index * 2) + 0x158A); /* slot array +0x158A (mode 7) */

    while (i < count) {
        id = *ids;
        if (id != -1) {
            if (equipment_check_usable(table_index, id) == 2) {
                if (((s8)out[8] * 6) <= valid_seen && accepted < 6) { /* out[8] = page */
                    *(s16 *)(cursor + 0x16) = id;
                    cursor[0x10] = 1;
                    ((s8 *)cursor)[0x11] = -2; /* -2 = not equipped, -1 = equipped by the owner */
                    *(u32 *)(cursor + 0x1C) = item_data_row(id); /* metadata record */
                    *(u32 *)(cursor + 0x20) = item_description_text(id);

                    switch (mode) {
                    case 1:
                        if (id == *match10) {
                            ((s8 *)cursor)[0x11] = -1;
                        }
                        cursor[0x12] = weapon_records[(id * 0x20) + 0x11]; /* owner byte */
                        break;
                    case 2:
                        if (id == *match12) {
                            ((s8 *)cursor)[0x11] = -1;
                        }
                        break;
                    case 3:
                        if (id == *match14) {
                            ((s8 *)cursor)[0x11] = -1;
                        }
                        break;
                    case 6:
                        if (*match1580 == id) {
                            ((s8 *)cursor)[0x11] = -1;
                        }
                        break;
                    case 7:
                        if (*match158a == id) {
                            ((s8 *)cursor)[0x11] = -1;
                        }
                        break;
                    }
                    cursor += 0x14;
                    accepted++;
                }
                valid_seen++;
            }
        }
        ids += 2; /* 4-byte entries: s16 id, count byte, pad */
        i++;
    }

    {
        s32 pages = valid_seen / 6;
        if ((valid_seen % 6) != 0) {
            pages++;
        }
        out[9] = pages; /* ceil(valid_seen / 6) */
    }
}
