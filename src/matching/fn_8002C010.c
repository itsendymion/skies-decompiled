typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    s16 field_0;
    s16 field_2;
    char pad4[0xa];
    s16 flags;
    char pad10[0xc];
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
} BattleMemberStartDeltasObject;

typedef struct {
    char pad0[0x24];
    void *sub;
} BattleMemberStartDeltasEntry;

typedef struct {
    char pad0[0x3c];
    int value_3c;
} BattleMemberStartDeltasSub;

extern BattleMemberStartDeltasEntry *battle_piece_tasks[];
extern BattleMemberStartDeltasObject *battle_members[];

void battle_member_start_deltas(void *unused, s16 index) {
    BattleMemberStartDeltasObject *obj;
    int offset;

    (void)unused;

    offset = index * 4;
    obj = *(BattleMemberStartDeltasObject **)((char *)battle_members + offset);
    obj->flags |= 0x200;
    obj->flags2 |= 0x00040000u;
    obj->field_2 = ((BattleMemberStartDeltasSub *)
        (*(BattleMemberStartDeltasEntry **)((char *)battle_piece_tasks + offset))->sub)->value_3c;
    obj->field_0 = obj->field_2;

    obj = *(BattleMemberStartDeltasObject **)((char *)battle_members + offset);
    obj->flags |= 0x8;
    obj->flags2 |= 0x00100000u;
    obj->field_a0 = obj->field_f2 / 4;
    obj->field_94 += obj->field_a0;
    obj->field_a2 = obj->field_f4 / 4;
    obj->field_96 += obj->field_a2;

    obj = *(BattleMemberStartDeltasObject **)((char *)battle_members + offset);
    obj->flags |= 0x4;
    obj->flags2 |= 0x00200000u;
    obj->field_92 = obj->field_f0 / 2;
    obj->field_88 += obj->field_92;
}
