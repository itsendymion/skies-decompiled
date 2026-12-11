typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LightEffectAttachSecondKeysRecord {
    s16 flags;
    s16 count;
} LightEffectAttachSecondKeysRecord;

int light_effect_attach_second_keys(void *unused, u8 *object, LightEffectAttachSecondKeysRecord *record,
                 s16 index) {
    int result = 0;
    int expected = ((record->count - 1) * 8 + 0x10) / 4;

    if (expected == index) {
        *(u32 *)(object + 0x188) |= record->flags & 0x10000;
        *(LightEffectAttachSecondKeysRecord **)(object + 0x264) = record;
        result = 1;
    }

    return result;
}
