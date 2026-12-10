typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8009B3F4Entry {
    s32 duration;
    f32 value;
} Fn8009B3F4Entry;

typedef struct Fn8009B3F4Table {
    s16 flags;
    s16 count;
} Fn8009B3F4Table;

int effect_value_track_step(u8 *object)
{
    u8 *value = *(u8 **)(object + 0x25C);
    Fn8009B3F4Table *table;
    Fn8009B3F4Entry *entry;
    s16 index;
    int active = 1;

    *(f32 *)(value + 0x24) = *(f32 *)(value + 0x24) +
                   (*(f32 *)(object + 0x24C) - *(f32 *)(value + 0x24)) /
                       *(s32 *)(object + 0x20C);
    *(s32 *)(object + 0x20C) -= 1;

    if (*(s32 *)(object + 0x20C) <= 0) {
        index = *(s16 *)(object + 0x202);
        table = *(Fn8009B3F4Table **)(object + 0x260);
        index += 1;
        *(s16 *)(object + 0x202) = index;
        entry = (Fn8009B3F4Entry *)((u8 *)table + 8);

        if (table->count <= *(s16 *)(object + 0x202)) {
            if ((table->flags & 1) == 0) {
                active = 0;
                *(s16 *)(object + 0x202) = table->count - 1;
            } else {
                *(s16 *)(object + 0x202) = 0;
            }
        }

        entry += *(s16 *)(object + 0x202);
        *(s32 *)(object + 0x20C) = entry->duration;
        *(f32 *)(object + 0x24C) = entry->value;
    }

    return active;
}
