typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleCharacterRecordHistoryValueObj {
    u8 slot;
    char pad01[0x1F];
    s16 value_20;
    char pad22[0x1BA];
    void *field_1DC;
} BattleCharacterRecordHistoryValueObj;

extern u8 battle_slots[];

void battle_character_history_push(BattleCharacterRecordHistoryValueObj *obj, s8 value);

/* When the state has +0x1DC, pushes value_20 into the recent-entry history
   and sets byte +0x09 of the actor's 16-byte slot record in battle_slots. */
void battle_character_record_history_value(BattleCharacterRecordHistoryValueObj *obj) {
    if (obj->field_1DC != 0) {
        battle_character_history_push(obj, obj->value_20);
        battle_slots[(s8)obj->slot * 0x10 + 9] = 1;
    }
}
