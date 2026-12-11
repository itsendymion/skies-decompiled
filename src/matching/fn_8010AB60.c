typedef unsigned int u32;
typedef int s32;

typedef struct AttachedModelCopyRouteStateObj {
    char pad_00[0x24];
    struct AttachedModelCopyRouteStateRecord *record_24;
} AttachedModelCopyRouteStateObj;

typedef struct AttachedModelCopyRouteStateRecord {
    char pad_00[0x38];
    float src_38;
    float src_3c;
    float src_40;
    u32 src_44;
    u32 src_48;
    u32 src_4c;
    char pad_50[0x98];
    u32 word_e8;
    char pad_ec[0xa0];
    float value_18c;
    float value_190;
    char pad_194[0x78];
    u32 word_20c;
    u32 word_210;
    u32 word_214;
    char pad_218[0x34];
    float value_24c;
    float value_250;
    float value_254;
} AttachedModelCopyRouteStateRecord;

s32 attached_model_copy_route_state(AttachedModelCopyRouteStateObj *obj, AttachedModelCopyRouteStateRecord *src) {
    obj->record_24->value_18c = src->value_18c;
    obj->record_24->value_190 = src->value_190;
    obj->record_24->word_e8 = src->word_e8;
    obj->record_24->value_24c = src->src_38;
    obj->record_24->value_250 = src->src_3c;
    obj->record_24->value_254 = src->src_40;
    obj->record_24->word_20c = src->src_44;
    obj->record_24->word_210 = src->src_48;
    obj->record_24->word_214 = src->src_4c;
    return 0;
}
