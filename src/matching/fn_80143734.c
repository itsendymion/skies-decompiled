typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipEnemyFillPlayRecordBlock {
    u32 words_00[4];
} ShipEnemyFillPlayRecordBlock;

typedef struct ShipEnemyFillPlayRecordResult {
    s16 kind_00;
    s16 owner_02;
    s16 skill_04;
    s16 target_06;
} ShipEnemyFillPlayRecordResult;

typedef struct ShipEnemyFillPlayRecordGame { u8 pad_00[0x24]; u8 *table_24; s8 count_28; } ShipEnemyFillPlayRecordGame;
extern ShipEnemyFillPlayRecordGame *ship_battle_table;
extern s32 ship_rule_turn;
extern u8 magic_records[];

extern ShipEnemyFillPlayRecordResult *ship_ai_evaluate_rule(s32 index);
extern void words_clear_block(void *block, s32 size);

void ship_enemy_fill_play_record(s8 *card, s32 slot)
{
    ShipEnemyFillPlayRecordResult *result;
    u8 *scores;
    s32 i;
    s32 count;
    u8 *dst;
    u8 *src;

    result = ship_ai_evaluate_rule(ship_rule_turn);
    switch (result->kind_00) {
    case 0:
        card[0] = 4;
        break;
    case 1:
        card[0] = 5;
        break;
    case 2:
        card[0] = 6;
        break;
    case 3:
        card[0] = 3;
        break;
    default:
        card[0] = -1;
        break;
    }
    *(s16 *)(card + 6) = result->owner_02;
    *(s16 *)(card + 0x0C) = result->skill_04;
    count = ship_battle_table->count_28;
    card[8] = result->target_06 + slot;
    card[1] = 1;
    card[3] = ship_battle_table->table_24[0x11];
    card[5] = ship_battle_table->table_24[*(s16 *)(card + 6) * 0x22 + 0x74];
    card[4] = 0;
    *(s16 *)(card + 0x14) = 0;
    scores = (u8 *)ship_battle_table + slot * 0x90 + 0x124;
    dst = scores;
    for (i = 0; i < count; i++) {
        src = scores + (i + count) * 0x10;
        *(ShipEnemyFillPlayRecordBlock *)(dst + 0x10) = *(ShipEnemyFillPlayRecordBlock *)(src + 0x10);
        words_clear_block(src + 0x10, 0x10);
        dst += 0x10;
    }
    switch (card[0]) {
    case 0:
    case 3:
        break;
    case 4:
        card[9] = ship_battle_table->table_24[*(s16 *)(card + 6) * 0x22 + 0x75];
        *(s16 *)(card + 0x14) = 0x6B;
        break;
    case 5:
        card[9] = magic_records[*(s16 *)(card + 0x0C) * 0x30 + 0x11];
        *(s16 *)(card + 0x14) = *(s16 *)(magic_records + *(s16 *)(card + 0x0C) * 0x30 + 0x26);
        break;
    default:
        card[9] = 6;
        break;
    }
}
