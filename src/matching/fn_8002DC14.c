typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    int field_0;
    s8 field_4;
    char pad5;
    s16 field_6;
    s8 field_8;
    char pad9[0x17];
} BattleEffectDamageMemberObjRow;

typedef struct {
    s16 field_0;
    s16 field_2;
    char pad4[0xa];
    s16 flags;
    u32 field_10;
    int field_14;
    char pad18[4];
    u32 flags2;
} BattleEffectDamageMemberObjObj;

typedef struct {
    char pad0[2];
    s16 field_2;
    char pad4[4];
    int field_8;
} BattleEffectDamageMemberObjInput;

extern BattleEffectDamageMemberObjRow battle_command_records[];
extern BattleEffectDamageMemberObjObj* battle_members[];
extern u8 acting_battle_slot;

extern void battle_slot_advance_accumulator(s16 index);
extern void battle_member_retire_defeated(s16 index);
extern void battle_slot_update_low_value_flag(s16 index);

void battle_effect_damage_member(BattleEffectDamageMemberObjInput* input, s16 index) {
    BattleEffectDamageMemberObjObj* obj;
    int value;
    int input_delta;
    s16 signed_index;

    battle_slot_advance_accumulator(index);
    signed_index = index;
    obj = battle_members[signed_index];
    value = obj->field_14;

    if (battle_command_records[signed_index].field_8 != 0) {
        u32 flags2;

        flags2 = obj->flags2;
        if (flags2 & 0x800) {
            battle_members[signed_index]->flags2 |= 0x02000000U;
        }
        obj->flags2 &= ~0xc00U;
        if (obj->flags2 & 0x01000000U) {
            obj->flags2 &= ~0x01000000U;
            obj->flags2 &= ~0x00040000U;
            obj->flags &= ~0x200;
            obj->field_2 = 0;
            obj->field_0 = 0;
        }
    }

    input_delta = input->field_8;
    if (obj->flags2 & 0x800) {
        battle_command_records[signed_index].field_0 = 3;
        battle_command_records[signed_index].field_4 = -1;
        battle_command_records[signed_index].field_6 = 0;
    }

    value -= input_delta;
    if (value < 0) {
        value = 0;
    }
    obj->field_14 = value;
    battle_member_retire_defeated(index);
    battle_slot_update_low_value_flag(index);
    input->field_2 = 0;
    battle_members[signed_index]->field_10 |= 1;
    if (battle_command_records[(s8)acting_battle_slot].field_0 == 1) {
        battle_members[signed_index]->field_10 |= 2;
    }
}
