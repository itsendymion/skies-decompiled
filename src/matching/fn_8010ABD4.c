typedef unsigned int u32;
typedef int s32;

typedef struct MotscptCallback13Obj {
    char pad_00[0x24];
    struct MotscptCallback13Record *record_24;
} MotscptCallback13Obj;

typedef struct MotscptCallback13Record {
    char pad_00[0xe8];
    u32 word_e8;
    char pad_ec[0xa0];
    float value_18c;
    float value_190;
} MotscptCallback13Record;

/*
 * Route callback 13 installed by motscpt_route_task ("motscpt"): copy the motion frame,
 * rate and motion pointer from src (same body as modifi_callback13).
 */
s32 motscpt_callback13(MotscptCallback13Obj *obj, MotscptCallback13Record *src) {
    obj->record_24->value_18c = src->value_18c;
    obj->record_24->value_190 = src->value_190;
    obj->record_24->word_e8 = src->word_e8;
    return 0;
}
