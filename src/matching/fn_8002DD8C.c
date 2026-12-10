typedef signed char s8;
typedef unsigned char u8;
typedef short s16;

typedef struct {
    char pad0[0x3c];
    int field_3c;
    int field_40;
} Obj8002DD8CInner;

typedef struct {
    char pad0[0x24];
    Obj8002DD8CInner* inner;
} Obj8002DD8COuter;

typedef struct {
    char pad0[0x14];
    int field_14;
} Obj8002DD8CState;

typedef struct {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
    int field_8;
    int field_c;
} Obj8002DD8CCmd;

extern Obj8002DD8COuter* battle_piece_tasks[];
extern Obj8002DD8CState* battle_members[];
extern u8 acting_battle_slot;

extern void battle_effect_apply(Obj8002DD8CCmd* cmd);
extern void arena_free_list0_clone(Obj8002DD8CCmd* cmd);
extern Obj8002DD8CCmd* arena_allocate_tracked(int size);

/* Builds a 0x10-byte effect record for actor `index` (kind = arg2, amount and
   other from the actor's +0x24->+0x3C/+0x40), applies it with battle_effect_apply and
   frees it. Kind 0x2C, and kinds 0x3D/0x3E on the current actor, then apply a
   second record to the current actor (acting_battle_slot). */
void battle_effect_apply_to_slot(s16 index, s16 arg1, s16 arg2) {
    Obj8002DD8CInner* inner;
    Obj8002DD8CCmd* cmd;
    Obj8002DD8CCmd* cmd2;

    inner = battle_piece_tasks[index]->inner;
    /* Zero-filled; field_6 is the effect kind read by battle_effect_apply. */
    cmd = arena_allocate_tracked(0x10);
    cmd->field_0 = index;
    cmd->field_8 = inner->field_3c;
    cmd->field_c = inner->field_40;
    cmd->field_2 = arg1;
    cmd->field_4 = 0xf;
    cmd->field_6 = arg2;
    battle_effect_apply(cmd);
    /* Frees the record; the field_6 stores below write to freed memory. */
    arena_free_list0_clone(cmd);

    /* Kinds 0x3D/0x3E (current actor only) and 0x2C add a follow-up. */
    if (arg2 >= 0x3d) {
        goto upper_range;
    }
    if (arg2 == 0x2c) {
        goto player_case;
    }
    goto done;

upper_range:
    if (arg2 >= 0x3f) {
        goto done;
    }
    if (index != (s8)acting_battle_slot) {
        goto done;
    }
    cmd->field_6 = 0;
    cmd2 = arena_allocate_tracked(0x10);
    cmd2->field_0 = (s8)acting_battle_slot;
    /* Follow-up kind 0: amount from the current actor slot +0x14. */
    cmd2->field_8 = battle_members[(s8)acting_battle_slot]->field_14;
    cmd2->field_2 = arg1;
    cmd2->field_4 = 0xf;
    cmd2->field_6 = 0;
    battle_effect_apply(cmd2);
    arena_free_list0_clone(cmd2);
    goto done;

player_case:
    cmd->field_6 = 0;
    inner = battle_piece_tasks[(s8)acting_battle_slot]->inner;
    cmd2 = arena_allocate_tracked(0x10);
    cmd2->field_0 = (s8)acting_battle_slot;
    cmd2->field_8 = inner->field_3c;
    cmd2->field_2 = arg1;
    cmd2->field_4 = 0xf;
    /* Follow-up kind 0x1F for the current actor. */
    cmd2->field_6 = 0x1f;
    battle_effect_apply(cmd2);
    arena_free_list0_clone(cmd2);

done:
    return;
}
