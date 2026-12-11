typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ShipCommandCardDisplayRecordTables {
    u8 pad_00[0x74];
    void *kind8_74[9];
    void *kind6_98[3];
    u8 pad_A4[0x30];
    void *fixed_D4[9];
} ShipCommandCardDisplayRecordTables;

extern void *ship_command_pool_head[];
extern const u8 magic_records[];
extern const u8 crew_records[];
extern const u8 ship_item_records[];
extern const u8 item_records[];
extern u8 script_byte_variables[];

/* ship_side_records is defined `u8 *ship_side_records(void)`: it ignores the argument
   passed here and returns the base of its four 0x10C-byte records. */
extern u8 *ship_side_records(s32 side);
extern u8 *ship_party_record(void);

void *ship_command_card_display_record(s32 side, s8 *card)
{
    void **tables;
    s32 offset;
    void **table;
    u8 *records;
    u8 *other;
    s32 kind;
    s16 index;
    s16 raw;
    void *result;

    tables = ship_command_pool_head;
    records = ship_side_records(side);
    other = ship_party_record();
    kind = card[0];
    if (kind == -1) {
        kind = 8;
    }
    offset = kind * 4;
    table = tables + 0x35;
    result = *(void **)((char *)table + offset);
    if (result == 0) {
        if (kind == 4) {
            if (side == 1) {
                result = records + card[2] * 0x10C + card[5] * 0x22 + 0x60;
            } else {
                result = other + card[5] * 0x22 + 0x298;
            }
        } else if (kind == 5) {
            result = (void *)(magic_records + *(s16 *)(card + 8) * 0x30);
        } else if (kind == 7) {
            result = (void *)(crew_records + *(s16 *)(card + 8) * 0x24);
        } else if (kind == 1) {
            result = (void *)(ship_item_records + (*(s16 *)(card + 8) - 0x1E0) * 0x24);
        } else if (kind == 2) {
            result = (void *)(item_records + (*(s16 *)(card + 8) - 0xF0) * 0x24);
        } else if (kind == 6) {
            index = *(s16 *)(card + 8);
            if (index < 0) {
                index = 0;
            } else if ((u32)index >= 3) {
                index = 2;
            }
            table = tables + 0x26;
            table += index;
            result = *table;
        } else if (kind == 8) {
            raw = *(s16 *)(card + 8);
            index = raw;
            if (raw < 0) {
                index = 0;
            } else if ((u32)raw >= 9) {
                index = 8;
            }
            script_byte_variables[0x113] = raw;
            table = tables + 0x1D;
            table += index;
            result = *table;
        }
    }
    return result;
}
