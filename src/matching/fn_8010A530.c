typedef unsigned int u32;
typedef int s32;

typedef struct Obj8010A530 {
    char pad_00[0x24];
    struct Record8010A530 *record_24;
} Obj8010A530;

typedef struct Record8010A530 {
    char pad_00[0xe8];
    u32 word_e8;
    char pad_ec[0xa0];
    float value_18c;
    float value_190;
} Record8010A530;

/*
 * Route callback 13 installed by the "modifi"/"modifi2" handlers: copy the motion
 * frame (+0x18C), rate (+0x190) and motion pointer (+0xE8) from src.
 */
s32 modifi_callback13(Obj8010A530 *obj, Record8010A530 *src) {
    obj->record_24->value_18c = src->value_18c;
    obj->record_24->value_190 = src->value_190;
    obj->record_24->word_e8 = src->word_e8;
    return 0;
}
