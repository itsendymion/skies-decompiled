typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleEnemySlotFreeForSummonState {
    u8 pad_00[0x56];
    s16 value_56;
} BattleEnemySlotFreeForSummonState;

typedef struct BattleEnemySlotFreeForSummonRecord {
    u8 pad_00[0x110];
    BattleEnemySlotFreeForSummonState *state_110;
} BattleEnemySlotFreeForSummonRecord;

extern BattleEnemySlotFreeForSummonRecord *battle_members[];
extern void *battle_piece_tasks[];

int battle_enemy_slot_free_for_summon(void) {
    int index;
    BattleEnemySlotFreeForSummonRecord *record;
    s16 total = 0;

    for (index = 4; index < 12; index++) {
        if ((s16)total <= 3000) {
            record = battle_members[index];
            if (record == 0) {
                return 1;
            }

            if (battle_piece_tasks[index] != 0) {
                total = total + record->state_110->value_56;
            }
        } else {
            break;
        }
    }

    return 0;
}
