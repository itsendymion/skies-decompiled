typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8009B4C0Entry {
    s32 duration;
    f32 value;
} Fn8009B4C0Entry;

typedef struct Fn8009B4C0Table {
    s16 flags;
    s16 count;
} Fn8009B4C0Table;

int effect_value_track_step_twin(u8 *object)
{
    u8 *value = *(u8 **)(object + 0x25C);
    Fn8009B4C0Table *table;
    Fn8009B4C0Entry *entry;
    s16 index;
    int active = 1;

    *(f32 *)(value + 0x28) = *(f32 *)(value + 0x28) +
                   (*(f32 *)(object + 0x250) - *(f32 *)(value + 0x28)) /
                       *(s32 *)(object + 0x210);
    *(s32 *)(object + 0x210) -= 1;

    if (*(s32 *)(object + 0x210) <= 0) {
        index = *(s16 *)(object + 0x204);
        table = *(Fn8009B4C0Table **)(object + 0x264);
        index += 1;
        *(s16 *)(object + 0x204) = index;
        entry = (Fn8009B4C0Entry *)((u8 *)table + 8);

        if (table->count <= *(s16 *)(object + 0x204)) {
            if ((table->flags & 1) == 0) {
                active = 0;
                *(s16 *)(object + 0x204) = table->count - 1;
            } else {
                *(s16 *)(object + 0x204) = 0;
            }
        }

        entry += *(s16 *)(object + 0x204);
        *(s32 *)(object + 0x210) = entry->duration;
        *(f32 *)(object + 0x250) = entry->value;
    }

    return active;
}
