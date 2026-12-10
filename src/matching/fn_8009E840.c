typedef signed int s32;
typedef unsigned char u8;

typedef struct SlotList8009E840 {
    void **slots;
    s32 count;
} SlotList8009E840;

typedef struct Resource8009E840 {
    u8 pad_00[0x19];
    u8 status;
} Resource8009E840;

s32 slot_list_insert(SlotList8009E840 *list, Resource8009E840 *resource, s32 capacity)
{
    s32 i = 0;
    s32 result = -1;
    void **cursor;

    if (list == 0) {
        return -1;
    }

    cursor = list->slots;
    while (i < capacity) {
        if (*cursor == 0) {
            *cursor = resource;
            result = i;
            list->count++;
            break;
        }
        cursor++;
        i++;
    }

    if (result == -1) {
        resource->status = 0xFF;
    }
    return result;
}
