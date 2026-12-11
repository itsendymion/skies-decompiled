typedef signed short s16;
typedef unsigned long size_t;

typedef struct {
    char pad0[0x12];
    s16 state_12;
    char pad14[0xd0];
    s16 field_e4;
    char pade6[0x12];
    float vec_f8[3];
    char pad104[0x30];
    int flag_134;
} BattleCharacterHandlerOriginThenDrawState;

typedef struct {
    char pad0[0x1c];
    float vec_1c[3];
    char pad28[0x24];
    BattleCharacterHandlerOriginThenDrawState *state;
} BattleCharacterHandlerOriginThenDrawInner;

typedef struct {
    char pad0[0x24];
    BattleCharacterHandlerOriginThenDrawInner *inner;
} BattleCharacterHandlerOriginThenDrawObj;

extern void *memset(void *dest, int value, size_t count);
extern void battle_vector_copy(float *src, float *dst);
extern void battle_character_restart_looping_motion(BattleCharacterHandlerOriginThenDrawObj *obj);
extern void battle_character_draw_for_record(BattleCharacterHandlerOriginThenDrawObj *obj, s16 value);

/* Handler 19 of battle_kind_task_callbacks: phase 0 zeroes the inner position, copies it
   to state +0xF8 and starts the current transition; phase 1 marks +0x134.
   Every phase then draws the actor for its current record (battle_character_draw_for_record). */
void battle_character_handler_origin_then_draw(BattleCharacterHandlerOriginThenDrawObj *obj) {
    BattleCharacterHandlerOriginThenDrawInner *inner = obj->inner;
    BattleCharacterHandlerOriginThenDrawState *state = inner->state;

    switch (state->state_12) {
    /* state_12: handler phase */
    case 0:
        memset(inner->vec_1c, 0, 0xc);
        battle_vector_copy(inner->vec_1c, state->vec_f8);
        battle_character_restart_looping_motion(obj);
        state->state_12 = 1;
    case 1:
        state->flag_134 = 1;
    }

    battle_character_draw_for_record(obj, state->field_e4);
}
