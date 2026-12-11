typedef unsigned int u32;
typedef int s32;

typedef struct ModifiCallback13Obj {
    char pad_00[0x24];
    struct ModifiCallback13Record *record_24;
} ModifiCallback13Obj;

typedef struct ModifiCallback13Record {
    char pad_00[0xe8];
    u32 word_e8;
    char pad_ec[0xa0];
    float value_18c;
    float value_190;
} ModifiCallback13Record;

/*
 * Route callback 13 installed by the "modifi"/"modifi2" handlers: copy the motion
 * frame (+0x18C), rate (+0x190) and motion pointer (+0xE8) from src.
 */
s32 modifi_callback13(ModifiCallback13Obj *obj, ModifiCallback13Record *src) {
    obj->record_24->value_18c = src->value_18c;
    obj->record_24->value_190 = src->value_190;
    obj->record_24->word_e8 = src->word_e8;
    return 0;
}
