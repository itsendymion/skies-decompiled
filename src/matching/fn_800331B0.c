typedef unsigned int u32;

typedef struct {
    u32 field_0;
    u32 field_4;
} BattleDrawRecordInitConstantsObj;

void battle_draw_record_init_constants(BattleDrawRecordInitConstantsObj *obj) {
    obj->field_0 = 0x00F00F00;
    obj->field_4 = 0x94062000;
}
