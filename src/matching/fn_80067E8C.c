typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterLoadRecordsFromRegistryEntry {
    s16 type_00;
    s16 subtype_02;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} BattleCharacterLoadRecordsFromRegistryEntry;

typedef struct BattleCharacterLoadRecordsFromRegistryRecord {
    u32 field_00;
    u32 field_04;
    u32 count_08;
    BattleCharacterLoadRecordsFromRegistryEntry *entries_0C;
    s16 state_10;
    s16 state_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
} BattleCharacterLoadRecordsFromRegistryRecord;

typedef struct BattleCharacterLoadRecordsFromRegistryNode {
    u32 field_00;
    s16 state_04;
    s16 field_06;
    void *payload_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    BattleCharacterLoadRecordsFromRegistryRecord *record_30;
} BattleCharacterLoadRecordsFromRegistryNode;

typedef struct BattleCharacterLoadRecordsFromRegistryLookup {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
} BattleCharacterLoadRecordsFromRegistryLookup;

typedef struct BattleCharacterLoadRecordsFromRegistryCall {
    BattleCharacterLoadRecordsFromRegistryNode *node;
    BattleCharacterLoadRecordsFromRegistryLookup *lookup;
} BattleCharacterLoadRecordsFromRegistryCall;

extern BattleCharacterLoadRecordsFromRegistryNode *battle_model_reference_fill(void *arg0, const char *arg1,
                                    BattleCharacterLoadRecordsFromRegistryLookup *buffer, s16 id, u8 mode);
extern int battle_resource_has_single_reference(BattleCharacterLoadRecordsFromRegistryNode *node);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *string);
extern char *fn_8025F0B0(char *destination, const char *source);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void *arena_allocate_tracked(u32 size);
extern void battle_resource_attach_dispatch_pair(void *value, BattleCharacterLoadRecordsFromRegistryRecord *record);
extern void battle_record_dispatch_key_pair(BattleCharacterLoadRecordsFromRegistryRecord *record);

extern void *battle_record_table_find_named_payload(const char *path);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void arena_free_list0_clone(void *p);
extern void battle_resource_load_character_table(char *name, void *out);
__declspec(section ".sdata2") extern const char battle_character_load_records_from_registry_format[];
__declspec(section ".sdata2") extern const char battle_registry_name_suffix[];

void battle_character_load_records_from_registry(s8 *path, const char *suffix)
{
    BattleCharacterLoadRecordsFromRegistryCall call;
    BattleCharacterLoadRecordsFromRegistryLookup result;
    char short_name[0x20];
    char file_path[0x20];

    call.node = battle_model_reference_fill(path, suffix, &result, 0, 3);
    if (call.node == 0) {
        return;
    }

    call.lookup = &result;
    if (battle_resource_has_single_reference(call.node) != 0) {
        char *body;
        char *image;
        void *object;
        BattleCharacterLoadRecordsFromRegistryRecord *record;
        BattleCharacterLoadRecordsFromRegistryEntry *entries;

        fn_8025F120(short_name, suffix);
        battle_string_strip_extension(short_name);

        fn_8025CB24(file_path, battle_character_load_records_from_registry_format, short_name);
        image = battle_record_table_find_named_payload(file_path);
        object = image;
        record = arena_allocate_tracked(0x20);
        memcpy(record, image, 0x10);
        body = image + 0x10;

        entries = arena_allocate_tracked((record->count_08 + 1) * 0x18);
        memcpy(entries, body, record->count_08 * 0x18);
        entries[record->count_08].type_00 = 0x26;
        entries[record->count_08].subtype_02 = 3;
        arena_free_list0_clone(object);

        record->entries_0C = entries;
        record->state_10 = -1;
        record->state_12 = -1;
        record->field_14 = 0;
        record->field_18 = 0;
        record->field_1C = 0;
        battle_resource_attach_dispatch_pair(&call.node, record);
        battle_record_dispatch_key_pair(record);
        call.node->record_30 = record;
        fn_8025F0B0(short_name, battle_registry_name_suffix);
        battle_resource_load_character_table(short_name, &call.node->record_30);
    } else {
        battle_resource_attach_dispatch_pair(&call.node, call.node->record_30);
        battle_record_dispatch_key_pair(call.node->record_30);
    }
}
