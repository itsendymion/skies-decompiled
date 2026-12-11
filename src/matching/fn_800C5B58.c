typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MapObjectTakeTexturesRecord {
    s16 first;
    s16 second;
} MapObjectTakeTexturesRecord;

extern void texcoord_clear_tree_flags(void *object);

void map_object_take_textures(u8 *object, MapObjectTakeTexturesRecord *record)
{
    if (*(void **)(object + 0x1B0) != 0) {
        return;
    }

    if (record->first == 0 && record->second == 0) {
        return;
    }

    texcoord_clear_tree_flags(*(void **)(object + 0xE4));

    if (record->first != 0 && record->second != 0) {
        *(s16 *)(object + 0x204) = 2;
    } else if (record->first != 0) {
        *(s16 *)(object + 0x204) = 0;
    } else {
        *(s16 *)(object + 0x204) = 1;
    }

    *(s16 *)(object + 0x206) = record->first;
    *(s16 *)(object + 0x208) = record->second;
    *(u32 *)(object + 0x188) |= 8;
}
