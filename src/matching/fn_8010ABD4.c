typedef unsigned int u32;
typedef int s32;

typedef struct Obj8010ABD4 {
    char pad_00[0x24];
    struct Record8010ABD4 *record_24;
} Obj8010ABD4;

typedef struct Record8010ABD4 {
    char pad_00[0xe8];
    u32 word_e8;
    char pad_ec[0xa0];
    float value_18c;
    float value_190;
} Record8010ABD4;

/*
 * Route callback 13 installed by motscpt_route_task ("motscpt"): copy the motion frame,
 * rate and motion pointer from src (same body as modifi_callback13).
 */
s32 motscpt_callback13(Obj8010ABD4 *obj, Record8010ABD4 *src) {
    obj->record_24->value_18c = src->value_18c;
    obj->record_24->value_190 = src->value_190;
    obj->record_24->word_e8 = src->word_e8;
    return 0;
}
