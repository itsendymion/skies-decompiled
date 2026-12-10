typedef signed short s16;
typedef signed int s32;

typedef struct Fn80068D7CInner {
    char pad_00[0x3c];
    s32 field_3C;
    char pad_40[4];
    s16 field_44;
    s16 field_46;
    s16 field_48;
    s16 field_4A;
} Fn80068D7CInner;

typedef struct Fn80068D7COuter {
    char pad_00[0x24];
    Fn80068D7CInner *inner;
} Fn80068D7COuter;

typedef struct Fn80068D7CRecord {
    char pad_00[0x14];
    s32 field_14;
} Fn80068D7CRecord;

extern Fn80068D7COuter *battle_piece_tasks[];
extern Fn80068D7CRecord *battle_members[];

void battle_action_status_roll(s32 arg0, s16 index, s32 arg2, s32 arg3);
void battle_action_damage(s32 arg0, s16 index, s32 arg2, s32 arg3);

/*
 * Battle action handler for mode 0x44 (battle_action_handlers entry 68): roll
 * the status effect and the damage without a record-flag mask, then
 * clear the effect fields when the hit is lethal.
 */
void battle_action_handler_mode_44(s32 arg0, s16 index, s32 arg2, s32 arg3) {
    s32 slot = index;
    Fn80068D7COuter **table = battle_piece_tasks;
    Fn80068D7CInner *inner = table[slot]->inner;

    /* Status-effect roll; writes value_44 / damage_3C of the result record. */
    battle_action_status_roll(arg0, index, arg2, arg3);
    inner->field_46 = inner->field_44;
    /* Damage roll; writes damage_3C. */
    battle_action_damage(arg0, index, arg2, 0);

    /* Lethal hit (hp +0x14 minus damage): cancel the effect fields. */
    if ((battle_members[slot]->field_14 - table[slot]->inner->field_3C) <= 0) {
        inner->field_44 = 0;
        inner->field_46 = -1;
        inner->field_48 = -1;
        inner->field_4A = -1;
    }
}
