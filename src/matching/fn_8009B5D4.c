typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8009B5D4Record {
    s16 flags;
    s16 count;
} Fn8009B5D4Record;

int light_effect_attach_second_keys(void *unused, u8 *object, Fn8009B5D4Record *record,
                 s16 index) {
    int result = 0;
    int expected = ((record->count - 1) * 8 + 0x10) / 4;

    if (expected == index) {
        *(u32 *)(object + 0x188) |= record->flags & 0x10000;
        *(Fn8009B5D4Record **)(object + 0x264) = record;
        result = 1;
    }

    return result;
}
