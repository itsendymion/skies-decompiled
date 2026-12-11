typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipSummaryMemberCopyOutput {
    u8 pad_00[0x0B];
    s8 record_index;
    u8 fields_0C[0x0C];
    s16 value_18;
    s16 value_1A;
} ShipSummaryMemberCopyOutput;

extern u8 game_progress[];
extern u8 party_derived_stats[];
extern void words_copy_block(void *dst, const void *src, s32 size);

void ship_summary_member_copy(ShipSummaryMemberCopyOutput *output, s32 index, s32 value)
{
    s32 record_index;
    u8 *record;
    u8 *base;
    u8 *cursor;
    s16 table_value;

    record = 0;
    if (output == 0 || index < 0 || index >= 4) {
        return;
    }

    base = game_progress;
    cursor = base + index;
    record_index = *(s8 *)(cursor + 0x328);
    if (record_index >= 0) {
        record = base + record_index * 0x5C;
    }
    output->record_index = record_index;
    if (record == 0) {
        return;
    }

    words_copy_block(output, record, 0x0B);
    output->fields_0C[0] = record[0x0B];
    output->fields_0C[1] = record[0x0E];
    output->fields_0C[2] = record[0x0D];
    output->fields_0C[3] = record[0x2C];
    output->fields_0C[4] = record[0x2D];
    output->fields_0C[5] = record[0x2E];
    output->fields_0C[6] = record[0x2F];
    output->fields_0C[7] = record[0x30];
    output->fields_0C[8] = record[0x31];
    output->fields_0C[9] = record[0x32];
    output->fields_0C[10] = record[0x33];
    table_value = *(s16 *)(party_derived_stats + record_index * 0x78 + 0x4A);
    output->value_18 = table_value + value;
    output->value_1A = 0;
}
