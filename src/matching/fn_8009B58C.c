typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct LightEffectAttachFirstKeysRecord {
    s16 flags;
    s16 count;
} LightEffectAttachFirstKeysRecord;

int light_effect_attach_first_keys(void *unused, u8 *object, LightEffectAttachFirstKeysRecord *record,
                 s16 index) {
    int result = 0;
    int expected = ((record->count - 1) * 8 + 0x10) / 4;

    if (expected == index) {
        *(u32 *)(object + 0x188) |= record->flags & 0x10000;
        *(LightEffectAttachFirstKeysRecord **)(object + 0x260) = record;
        result = 1;
    }

    return result;
}
