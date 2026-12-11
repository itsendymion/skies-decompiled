typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptCommandParseLink {
    u32 field_00;
    u32 recordIndex;
} ScriptCommandParseLink;

typedef struct ScriptCommandParseRecord {
    s32 active;
    s32 flags;
    u32 field_08;
    ScriptCommandParseLink *link;
    s16 recordIndex;
    u16 field_12;
    u32 field_14;
    u32 type;
    u32 *cursor;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
} ScriptCommandParseRecord;

typedef s16 (*Fn80211298Decoder)(s32 mode, ScriptCommandParseRecord *record);

typedef struct ScriptCommandParseDescriptor {
    s32 flags;
    u16 field_04;
    u16 field_06;
    Fn80211298Decoder decode;
} ScriptCommandParseDescriptor;

typedef struct ScriptCommandParseGlobal {
    u8 unknown_00[0xA];
    s16 recordCount;
    u8 unknown_0C[4];
    ScriptCommandParseRecord *records;
} ScriptCommandParseGlobal;

extern ScriptCommandParseGlobal field_script_state;
extern ScriptCommandParseDescriptor script_opcode_table[];

static inline void InsertRecord(ScriptCommandParseRecord *source)
{
    s32 index;

    for (index = 0; index < 0x180; index++) {
        if (field_script_state.records[index].active == 0) {
            field_script_state.records[index] = *source;
            field_script_state.records[index].field_14 = index;
            field_script_state.recordCount++;
            if (source->link != 0) {
                source->link->recordIndex = index;
            }
            break;
        }
    }
}

s32 script_command_parse(u32 **cursor, s32 continueParsing)
{
    ScriptCommandParseRecord record;
    s16 decoded;

    if (field_script_state.recordCount > 0x180) {
        return 1;
    }

    record.cursor = *cursor;
    record.field_30 = 0;
    record.flags = 0;
    record.field_08 = 0;
    record.link = 0;
    record.field_28 = 0;
    record.field_20 = 0;

    if (**cursor == 0xD) {
        (*cursor)++;
        record.cursor = *cursor;
        record.flags = 1;
    }

    if (**cursor > 0x10000) {
        u32 value = **cursor;
        **cursor = ((value >> 24) & 0xFF) |
                   ((value >> 8) & 0xFF00) |
                   ((value << 8) & 0xFF0000) |
                   ((value << 24) & 0xFF000000);
    }

    record.type = **cursor;
    record.flags |= script_opcode_table[record.type].flags;
    record.field_12 = script_opcode_table[record.type].field_04;
    decoded = script_opcode_table[record.type].decode(1, &record);
    *cursor = record.cursor;

    if (decoded == 1) {
        record.active = 1;
        record.recordIndex = 0;
        InsertRecord(&record);
    }

    if (continueParsing == 0 && record.flags != 0) {
        script_command_parse(cursor, continueParsing);
    }
    return 1;
}
