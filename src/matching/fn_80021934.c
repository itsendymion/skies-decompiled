typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterAttachRecordsEntry {
    s16 type_00;
    s16 subtype_02;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} BattleCharacterAttachRecordsEntry;

typedef struct BattleCharacterAttachRecordsRecord {
    u32 field_00;
    u32 field_04;
    u32 count_08;
    BattleCharacterAttachRecordsEntry *entries_0C;
    s16 state_10;
    s16 state_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
} BattleCharacterAttachRecordsRecord;

typedef struct BattleCharacterAttachRecordsNode {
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
    BattleCharacterAttachRecordsRecord *record_30;
} BattleCharacterAttachRecordsNode;

typedef struct BattleCharacterAttachRecordsLookup {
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
} BattleCharacterAttachRecordsLookup;

typedef struct BattleCharacterAttachRecordsCall {
    BattleCharacterAttachRecordsNode *node;
    BattleCharacterAttachRecordsLookup *lookup;
} BattleCharacterAttachRecordsCall;


extern BattleCharacterAttachRecordsNode *battle_model_reference_fill(void *arg0, const char *arg1,
                                    BattleCharacterAttachRecordsLookup *buffer, int arg3, int arg4);
extern int battle_resource_has_single_reference(BattleCharacterAttachRecordsNode *node);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *string);
extern char *fn_8025F0B0(char *destination, const char *source);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void *arena_allocate_tracked(int size);
extern void battle_resource_attach_dispatch_pair(void *value, BattleCharacterAttachRecordsRecord *record);
extern void battle_record_dispatch_unless_negative(BattleCharacterAttachRecordsRecord *record);

extern void *battle_record_table_find_named_payload(const char *path);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void arena_free_list0_clone(void *p);
extern void battle_resource_load_character_table(char *name, void *out);
__declspec(section ".sdata2") extern const char battle_character_attach_records_format[];
__declspec(section ".sdata2") extern const char battle_character_name_suffix[];

extern char battle_state[];

void battle_character_attach_records(s8 *path, const char *suffix)
{
    BattleCharacterAttachRecordsCall call;
    BattleCharacterAttachRecordsLookup result;
    char short_name[0x20];
    char file_path[0x20];

    call.node = battle_model_reference_fill(path, suffix, &result, 0, 3);
    if (call.node == 0) {
        return;
    }

    call.lookup = &result;
    if (battle_resource_has_single_reference(call.node) != 0) {
        void *cached;
        BattleCharacterAttachRecordsEntry *entries;
        char *cursor;
        void *object;
        BattleCharacterAttachRecordsRecord *record;

        fn_8025F120(short_name, suffix);
        battle_string_strip_extension(short_name);

        fn_8025CB24(file_path, battle_character_attach_records_format, short_name);
        cached = *(void **)(battle_state + 0xFC);
        if (cached != 0) {
            object = cached;
            *(void **)(battle_state + 0xFC) = 0;
        } else {
            object = battle_record_table_find_named_payload(file_path);
        }
        record = arena_allocate_tracked(0x20);
        memcpy(record, object, 0x10);
        cursor = (char *)object + 0x10;

        entries = arena_allocate_tracked((record->count_08 + 1) * 0x18);
        memcpy(entries, cursor, record->count_08 * 0x18);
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
        battle_record_dispatch_unless_negative(record);
        call.node->record_30 = record;
        fn_8025F0B0(short_name, battle_character_name_suffix);
        battle_resource_load_character_table(short_name, &call.node->record_30);
    } else {
        battle_resource_attach_dispatch_pair(&call.node, call.node->record_30);
        battle_record_dispatch_unless_negative(call.node->record_30);
    }
}
