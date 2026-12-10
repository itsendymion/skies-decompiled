typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s16 field_0;
    s16 field_2;
    char pad4[0xa];
    s16 flags;
    char pad10[4];
    s32 value_14;
    s32 limit_18;
    u32 flags2;
    char pad20[0x68];
    s16 field_88;
    char pad8a[8];
    s16 field_92;
    s16 field_94;
    s16 field_96;
    char pad98[8];
    s16 field_a0;
    s16 field_a2;
    char pad_a4[0x4c];
    s16 field_f0;
    s16 field_f2;
    s16 field_f4;
} Fn8002C6B8Object;

typedef struct {
    s16 state;
    s16 timer;
    char pad4[4];
    s32 amount;
} Fn8002C6B8Input;

extern Fn8002C6B8Object *battle_members[];
extern void battle_record_zero_modifiers(Fn8002C6B8Object *obj);
extern void battle_slot_update_low_value_flag(s16 index);

void battle_member_reset_transient_flags(Fn8002C6B8Input *input, s16 index) {
    s32 value;
    Fn8002C6B8Object *record;
    s32 limit;
    Fn8002C6B8Object *obj;
    int offset;

    offset = index * 4;
    obj = *(Fn8002C6B8Object **)((char *)battle_members + offset);
    if (obj->flags2 & 0x00000800u) {
        obj->flags2 |= 0x02000000u;
    }
    (*(Fn8002C6B8Object **)((char *)battle_members + offset))->flags2 &= ~0x00000100u;
    (*(Fn8002C6B8Object **)((char *)battle_members + offset))->flags2 &= ~0x00085E80u;
    obj->flags &= ~0x100;

    battle_record_zero_modifiers(obj);

    if (obj->flags & 0x4) {
        obj->field_92 += obj->field_f0 / 2;
        obj->field_88 += obj->field_92;
    }
    if (obj->flags & 0x8) {
        obj->field_a0 += obj->field_f2 / 4;
        obj->field_94 += obj->field_a0;
        obj->field_a2 += obj->field_f4 / 4;
        obj->field_96 += obj->field_a2;
    }

    record = *(Fn8002C6B8Object **)((char *)battle_members + offset);
    value = record->value_14;
    value += input->amount;
    limit = record->limit_18;
    if (limit < value) {
        value = limit;
    }
    record->value_14 = value;
    battle_slot_update_low_value_flag(index);
    input->timer = 30;
}
