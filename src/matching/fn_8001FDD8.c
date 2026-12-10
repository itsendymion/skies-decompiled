typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8001FDD8Entry {
    s16 id_00;
    s16 kind_02;
    u8 pad_04[0x08];
    s16 sub_0C;
    u8 pad_0E[0x0A];
} Fn8001FDD8Entry;

typedef struct Fn8001FDD8Table {
    u8 pad_00[0xDC];
    Fn8001FDD8Entry *entries_DC;
} Fn8001FDD8Table;

typedef struct Fn8001FDD8Object {
    u8 pad_00[0x4C];
    Fn8001FDD8Table *table_4C;
} Fn8001FDD8Object;


s32 battle_actor_find_record(Fn8001FDD8Object *object, s16 id, s16 sub)
{
    s32 offset;
    Fn8001FDD8Entry *entry;
    u8 *base;
    s32 i;

    i = 0;
    base = (u8 *)object->table_4C->entries_DC;
    offset = 0;
    entry = (Fn8001FDD8Entry *)base;
    while (entry->kind_02 != 3) {
        Fn8001FDD8Entry *row = (Fn8001FDD8Entry *)(base + offset);
        if (id == row->id_00) {
            if (sub >= 0) {
                if (sub == row->sub_0C) {
                    return i;
                }
            } else {
                return i;
            }
        }
        offset += 0x18;
        entry++;
        i++;
    }
    return -1;
}
