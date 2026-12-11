typedef signed short s16;
typedef unsigned char u8;

typedef struct {
    char pad0[0x10];
    float value_10;
    float value_14;
} TableEntry;

typedef struct {
    u8 id;
    char pad1[0xdb];
    TableEntry *table_dc;
    char pade0[0x48];
    float field_128;
    float field_12c;
    float field_130;
    char pad134[0x28];
    char field_15c[1];
} BattleCharacterSeedMotionScalarsState;

typedef struct {
    char pad0[0x4c];
    BattleCharacterSeedMotionScalarsState *state;
} BattleCharacterSeedMotionScalarsInner;

typedef struct {
    char pad0[0x24];
    BattleCharacterSeedMotionScalarsInner *inner;
} BattleCharacterSeedMotionScalarsObj;

extern u8 battle_state[];
extern float lbl_80348294;

extern s16 battle_record_table_first_type0(TableEntry *table);
extern s16 battle_actor_find_record_with_callback(BattleCharacterSeedMotionScalarsInner *inner, int arg1, int arg2, int arg3);
extern void battle_character_record_size(u8 id, void *arg);
extern void battle_character_set_scale_from_record(u8 id);

/* Seeds actor timing scalars: +0x128/+0x12C from the first type-0 record,
   +0x130 from the kind-1 action record (scaled by battle_state + 0xEC),
   then refreshes +0x15C and the inner vector via battle_character_record_size/fn_80017018. */
void battle_character_seed_motion_scalars(BattleCharacterSeedMotionScalarsObj *obj) {
    BattleCharacterSeedMotionScalarsInner *inner = obj->inner;
    BattleCharacterSeedMotionScalarsState *state = inner->state;
    TableEntry *table = state->table_dc;
    TableEntry *entry = table + battle_record_table_first_type0(table);

    state->field_128 = entry->value_14;
    /* battle_state + 0xEC: battle scale (1.5f after battle_field_state_reset) */
    state->field_12c = *(float *)(battle_state + 0xec) * entry->value_10;

    entry = table + battle_actor_find_record_with_callback(inner, 1, -1, 1);
    if (entry->value_10 != lbl_80348294) {
        state->field_130 = *(float *)(battle_state + 0xec) * entry->value_10;
    } else {
        state->field_130 = state->field_12c;
    }

    battle_character_record_size(state->id, state->field_15c);
    battle_character_set_scale_from_record(state->id);
}
