typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleCharacterLoadRecordsEntry {
    s16 type_00;
    s16 subtype_02;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} BattleCharacterLoadRecordsEntry;

typedef struct BattleCharacterLoadRecordsRecord {
    u32 field_00;
    u32 field_04;
    u32 count_08;
    BattleCharacterLoadRecordsEntry *entries_0C;
    s16 state_10;
    s16 state_12;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
} BattleCharacterLoadRecordsRecord;

typedef struct BattleCharacterLoadRecordsNode {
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
    BattleCharacterLoadRecordsRecord *record_30;
} BattleCharacterLoadRecordsNode;

typedef struct BattleCharacterLoadRecordsLookup {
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
} BattleCharacterLoadRecordsLookup;

typedef struct BattleCharacterLoadRecordsCall {
    BattleCharacterLoadRecordsNode *node;
    BattleCharacterLoadRecordsLookup *lookup;
} BattleCharacterLoadRecordsCall;

__declspec(section ".sdata2") extern const char battle_character_name_suffix[];
__declspec(section ".sdata2") extern const char battle_character_path_start[];
__declspec(section ".sdata2") extern const char battle_character_path_suffix[];
extern const char battle_character_records_format[];

extern BattleCharacterLoadRecordsNode *battle_model_reference_fill(void *arg0, const char *arg1,
                                    BattleCharacterLoadRecordsLookup *buffer, int arg3, int arg4);
extern int battle_resource_has_single_reference(BattleCharacterLoadRecordsNode *node);
extern char *fn_8025F120(char *destination, const char *source);
extern void battle_string_strip_extension(char *string);
extern char *fn_8025F0B0(char *destination, const char *source);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void *arena_allocate_tracked(int size);
extern void *file_open_forward(const char *path);
extern int file_load_into_buffer_waiting(void *object, void *buffer, int size);
extern void stepped_loader_release_forward(void *object);
extern void battle_resource_attach_dispatch_pair(void *value, BattleCharacterLoadRecordsRecord *record);
extern void battle_record_dispatch_unless_negative(BattleCharacterLoadRecordsRecord *record);
extern void battle_std_table_load(s8 *path, const char *suffix, void *output);

void battle_character_load_records(s8 *path, const char *suffix)
{
    BattleCharacterLoadRecordsCall call;
    BattleCharacterLoadRecordsLookup result;
    char short_name[0x40];
    char file_path[0x80];

    call.node = battle_model_reference_fill(path, suffix, &result, 0, 3);
    if (call.node == 0) {
        return;
    }

    call.lookup = &result;
    if (battle_resource_has_single_reference(call.node) != 0) {
        void *object;
        BattleCharacterLoadRecordsRecord *record;
        BattleCharacterLoadRecordsEntry *entries;

        fn_8025F120(short_name, suffix);
        battle_string_strip_extension(short_name);

        if (path[0] != '/') {
            fn_8025F120(file_path, battle_character_path_start);
            fn_8025F0B0(file_path, (const char *)path);
            fn_8025F0B0(file_path, short_name);
            fn_8025F0B0(file_path, battle_character_path_suffix);
        } else {
            fn_8025CB24(file_path, battle_character_records_format, path, short_name);
        }

        record = arena_allocate_tracked(0x20);
        object = file_open_forward(file_path);
        file_load_into_buffer_waiting(object, record, 0x10);

        entries = arena_allocate_tracked((record->count_08 + 1) * 0x18);
        file_load_into_buffer_waiting(object, entries, record->count_08 * 0x18);
        entries[record->count_08].type_00 = 0x26;
        entries[record->count_08].subtype_02 = 3;
        stepped_loader_release_forward(object);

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
        battle_std_table_load(path, short_name, &call.node->record_30);
    } else {
        battle_resource_attach_dispatch_pair(&call.node, call.node->record_30);
        battle_record_dispatch_unless_negative(call.node->record_30);
    }
}
