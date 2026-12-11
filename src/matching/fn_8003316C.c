typedef signed short s16;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x34];
    s16 field_34;
    u8 pad36[0x26];
    void *field_5c;
} BattleRibbonSubmitSegmentObj;

extern void battle_draw_source_quad(void *arg0, s16 arg1, void **arg2, int arg3);

/* Submits a draw record's four points (+0x04) and colours (+0x3C) to
   battle_draw_source_quad with its resource (+0x5C) and value (+0x34). */
void battle_ribbon_submit_segment(BattleRibbonSubmitSegmentObj *obj) {
    void *range[4];

    /* Only the first two slots are written. */
    range[0] = (u8 *)obj + 4;
    range[1] = (u8 *)obj + 0x3C;
    battle_draw_source_quad(obj->field_5c, obj->field_34, range, 0);
}
