typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct ValueTable {
    u32 unk0;
    s16 *mode1[81];
    s16 *mode2[81];
    s16 *mode3[81];
    s16 *mode0[81];
    s16 *mode4[81];
} ValueTable;

typedef struct GlobalOwner {
    u8 pad0[0x30];
    ValueTable *table;
} GlobalOwner;

extern GlobalOwner *shop_screen_task;

s32 shop_transaction_cursor_item(void *object)
{
    u8 *owner;
    u8 *descriptor;
    ValueTable *table;
    s16 *value;
    u16 index;
    u16 mode;
    s32 result = -1;

    owner = *(u8 **)((u8 *)object + 0x24);
    owner = *(u8 **)(owner + 0x218);
    descriptor = *(u8 **)(owner + 0x30);
    mode = *(u16 *)(descriptor + 0x1C);
    index = (u16)(*(u16 *)(descriptor + 0x18) * 6 +
                  *(u16 *)(descriptor + 0x1A));

    switch (mode) {
    case 0:
        table = shop_screen_task->table;
        value = table->mode0[index];
        if (value != 0) {
            result = *value;
        }
        break;
    case 1:
        table = shop_screen_task->table;
        value = table->mode1[index];
        if (value != 0) {
            result = *value;
        }
        break;
    case 2:
        table = shop_screen_task->table;
        value = table->mode2[index];
        if (value != 0) {
            result = *value;
        }
        break;
    case 3:
        table = shop_screen_task->table;
        value = table->mode3[index];
        if (value != 0) {
            result = *value;
        }
        break;
    case 4:
        table = shop_screen_task->table;
        value = table->mode4[index];
        if (value != 0) {
            result = *value;
        }
        break;
    default:
        break;
    }

    return result;
}
