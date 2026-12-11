typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopBuildBuyListTableEntry {
    char pad_00[0x4];
    void *field_04;
    s16 key_08;
    char pad_0a[0x5e];
} ShopBuildBuyListTableEntry;

typedef struct ShopBuildBuyListRecord {
    char pad_00[0x2c];
    s8 *output;
} ShopBuildBuyListRecord;

extern ShopBuildBuyListTableEntry shop_records[];
extern u8 game_progress[];
extern u16 lbl_803473BC;
extern s32 item_category(s16 value);
extern s32 item_base_price(s32 value);
extern s32 inventory_owned_count(s32 value);

void shop_build_buy_list(ShopBuildBuyListRecord *self) {
    s16 *table;
    s16 key;
    s32 offset;
    u32 i;
    u32 entry_count;
    s32 available;
    s32 invalid;
    u32 page_count;

    table = (s16 *)&shop_records[lbl_803473BC];
    i = 0;
    entry_count = 0;
    offset = 0;

    for (; i < 0x30; i++, offset += 6) {
        if (table[4] != -1) {
            *(s16 *)(self->output + offset + 0xa) = table[4];
            self->output[offset + 9] = item_category(table[4]);
            key = (s16)(u16)table[4];
            if ((u16)item_base_price(key) == 0) {
                available = 1;
            } else if ((*(s32 *)(game_progress + 0x34c) /
                        (u16)item_base_price(key)) == 0) {
                available = 1;
            } else if ((s8)inventory_owned_count(key) == 0x63) {
                available = 1;
            } else {
                available = 0;
            }
            entry_count++;
            self->output[offset + 8] = available;
        } else {
            invalid = -1;
            self->output[offset + 9] = invalid;
            *(s16 *)(self->output + offset + 0xa) = invalid;
            self->output[offset + 8] = invalid;
        }

        table = (s16 *)((u8 *)table + 2);
    }

    ((u16 *)self->output)[3] = entry_count;
    page_count = entry_count / 6 + ((entry_count % 6) != 0);
    ((u16 *)self->output)[2] = page_count;
}
