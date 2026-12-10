typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Input80143FA4 {
    u8 byte_00;
    u8 byte_01;
    u8 byte_02;
    u8 byte_03;
    u8 pad_04;
    s8 type_05;
    s16 index_06;
    u8 pad_08[1];
    u8 byte_09;
    u8 pad_0A[2];
    s16 value_0C;
    u8 pad_0E[6];
    s16 value_14;
} Input80143FA4;

typedef struct Output80143FA4 {
    u8 byte_00;
    u8 byte_01;
    u8 byte_02;
    u8 byte_03;
    u8 byte_04;
    u8 byte_05;
    u8 byte_06;
    u8 state_07;
    s16 value_08;
    s16 value_0A;
} Output80143FA4;

typedef struct Source80143FA4 {
    u8 pad_00[0x34];
    float value_34;
    float value_38;
} Source80143FA4;

typedef struct RecordEntry80143FA4 {
    u8 pad_00[0x2C];
    s16 state_2C;
    u8 pad_2E[0x10];
} RecordEntry80143FA4;

extern u8 *ship_battle_table;
extern Source80143FA4 *ship_route_entry;
extern s32 ship_roll_card_miss(Output80143FA4 *output, s32 index);
extern void ship_roll_table_percentage(Output80143FA4 *output, s32 index);

void ship_record_party_attack(Input80143FA4 *input, s32 outer, s32 inner)
{
    Output80143FA4 *output;
    u8 *state;
    s32 outer_offset;
    s32 value;
    s32 limit;
    s16 *state_words;
    RecordEntry80143FA4 *records;

    outer_offset = outer * 0x90;
    output = (Output80143FA4 *)(ship_battle_table + outer_offset + inner * 0x10 + 0x5B4);

    output->byte_00 = input->byte_00;
    output->byte_01 = input->byte_01;
    output->byte_02 = input->byte_02;
    output->byte_03 = input->byte_03;
    output->byte_04 = input->type_05;
    output->value_08 = input->value_0C;
    output->byte_06 = input->byte_09;
    output->byte_05 = input->index_06;
    output->value_0A = input->value_14;

    state = (u8 *)ship_battle_table;
    state_words = (s16 *)ship_battle_table;
    value = -((s8) *(*(u8 **)(state + 0x20) + input->index_06 * 0x22 + 0x7F));
    if (input->type_05 == 2) {
        state_words[inner * 0x48 + 0x93] += value;
    } else {
        state_words[outer * 0x48 + 0x93] += value;
    }

    records = (RecordEntry80143FA4 *)ship_battle_table;
    if (records[inner].state_2C == 1) {
        limit = (s32)ship_route_entry->value_34;
    } else {
        limit = (s32)ship_route_entry->value_38;
    }

    switch (input->type_05) {
    case 1:
        if (limit & 1) {
            output->state_07 = 4;
        } else if (ship_roll_card_miss(output, outer) != 0) {
            ship_roll_table_percentage(output, outer);
        }
        break;
    case 0:
        if (limit & 2) {
            output->state_07 = 4;
        } else if (ship_roll_card_miss(output, outer) != 0) {
            ship_roll_table_percentage(output, outer);
        }
        break;
    case 2:
        if (ship_roll_card_miss(output, outer) != 0) {
            ship_roll_table_percentage(output, outer);
        }
        break;
    case 3:
        output->state_07 = 1;
        break;
    }
}
