typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn801B995CSlot {
    u8 pad_00[0x0A];
    s16 weapon_0A;
    s16 armor_0C;
    s16 accessory_0E;
    u8 pad_10[0x14];
} Fn801B995CSlot;

typedef struct Fn801B995CPart {
    s16 id_00;
    u8 pad_02[8];
} Fn801B995CPart;

typedef struct Fn801B995CTable {
    u8 pad_00[0x35];
    u8 count_35;
    u8 pad_36[2];
    Fn801B995CSlot slots_38[4];
    u8 pad_C8[0x10];
    Fn801B995CPart parts_D8[4];
    u8 pad_100[0x0A];
    s16 ships_10A[3];
} Fn801B995CTable;

typedef struct Fn801B995COwner {
    u8 pad_00[0x24];
    Fn801B995CTable *table_24;
} Fn801B995COwner;

extern Fn801B995COwner *shop_screen_task;

extern s32 item_category(s32 id);

u16 shop_equipped_count(s32 id)
{
    s32 count;
    u32 i;

    switch (item_category(id)) {
    case 0:
        count = 0;
        for (i = 0; i < shop_screen_task->table_24->count_35; i++) {
            if (shop_screen_task->table_24->slots_38[i].weapon_0A == (s16)id) {
                count++;
            }
        }
        break;
    case 1:
        count = 0;
        for (i = 0; i < shop_screen_task->table_24->count_35; i++) {
            if (shop_screen_task->table_24->slots_38[i].armor_0C == (s16)id) {
                count++;
            }
        }
        break;
    case 2:
        count = 0;
        for (i = 0; i < shop_screen_task->table_24->count_35; i++) {
            if (shop_screen_task->table_24->slots_38[i].accessory_0E == (s16)id) {
                count++;
            }
        }
        break;
    case 5:
        count = 0;
        for (i = 0; i < 4; i++) {
            if (shop_screen_task->table_24->parts_D8[i].id_00 == (s16)id) {
                count++;
            }
        }
        break;
    case 6:
        count = 0;
        for (i = 0; i < 3; i++) {
            if (shop_screen_task->table_24->ships_10A[i] == (s16)id) {
                count++;
            }
        }
        break;
    default:
        count = 0;
        break;
    }
    return count;
}
