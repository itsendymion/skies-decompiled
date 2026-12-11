typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipEnemyCannonShotInput {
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
} ShipEnemyCannonShotInput;

typedef struct ShipEnemyCannonShotOutput {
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
} ShipEnemyCannonShotOutput;

typedef struct ShipEnemyCannonShotSource {
    u8 pad_00[0x3C];
    float value_3C;
    float value_40;
} ShipEnemyCannonShotSource;

typedef struct ShipEnemyCannonShotRecordEntry {
    u8 pad_00[0x2C];
    s16 state_2C;
    u8 pad_2E[0x10];
} ShipEnemyCannonShotRecordEntry;

extern u8 *ship_battle_table;
extern ShipEnemyCannonShotSource *ship_route_entry;
extern s32 ship_roll_card_miss(ShipEnemyCannonShotOutput *output, s32 index);
extern void ship_roll_table_percentage(ShipEnemyCannonShotOutput *output, s32 index);

void ship_enemy_cannon_shot(ShipEnemyCannonShotInput *input, s32 outer, s32 inner)
{
    ShipEnemyCannonShotOutput *output;
    s32 outer_offset;
    s32 limit;
    ShipEnemyCannonShotRecordEntry *records;

    outer_offset = outer * 0x90;
    output = (ShipEnemyCannonShotOutput *)(ship_battle_table + outer_offset + inner * 0x10 + 0x134);

    output->byte_00 = input->byte_00;
    output->byte_01 = input->byte_01;
    output->byte_02 = input->byte_02;
    output->byte_03 = input->byte_03;
    output->byte_04 = input->type_05;
    output->byte_05 = input->index_06;
    output->byte_06 = input->byte_09;
    output->value_08 = input->value_0C;
    output->value_0A = input->value_14;

    records = (ShipEnemyCannonShotRecordEntry *)ship_battle_table;
    if (records[inner].state_2C == 2) {
        limit = (s32)ship_route_entry->value_3C;
    } else {
        limit = (s32)ship_route_entry->value_40;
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
    default:
        output->state_07 = 1;
        break;
    }
}
