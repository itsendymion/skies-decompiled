typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandParamsApplyToActorItem {
    s16 kind_00;
    s16 slot_02;
    s16 sub_04;
} BattleCommandParamsApplyToActorItem;

typedef struct BattleCommandParamsApplyToActorActor {
    u8 pad_00[6];
    s16 kind_06;
    s16 sub_08;
    u8 pad_0A[0x40];
    s16 alt_kind_4A;
    s16 alt_sub_4C;
    u8 pad_4E[8];
    s16 extra_kind_56;
    s16 extra_sub_58;
    u8 pad_5A[0x92];
    u32 flags_EC;
} BattleCommandParamsApplyToActorActor;

/*
 * Item/actor kind match: same predicate as the standalone battle_kind_sub_match
 * (the next function in retail), auto-inlined at every call here.
 * Kinds 0x18, 0x1D and 0x1E additionally require equal sub values.
 */
static inline s32 fn_8003DCF4_matches(s16 item_kind, s16 item_sub, s16 kind, s16 sub)
{
    if (item_kind == kind) {
        switch (item_kind) {
        case 0x18:
        case 0x1D:
        case 0x1E:
            if (sub == item_sub) {
                return 1;
            }
            break;
        default:
            return 1;
        }
    }
    return 0;
}

s32 battle_command_params_apply_to_actor(BattleCommandParamsApplyToActorItem *item, BattleCommandParamsApplyToActorActor *actor)
{
    s32 result;

    result = 0;
    if (actor->kind_06 == 0x0B || actor->kind_06 == 0x20) {
        if (item->slot_02 != 2) {
            return 0;
        }
        result = fn_8003DCF4_matches(item->kind_00, item->sub_04, actor->alt_kind_4A, actor->alt_sub_4C);
        if (actor->flags_EC & 0x1000) {
            result = fn_8003DCF4_matches(item->kind_00, item->sub_04, 0x20, actor->alt_sub_4C);
        }
    }
    if (!(actor->flags_EC & 0x800)) {
        s16 sub = actor->sub_08;

        if (fn_8003DCF4_matches(item->kind_00, item->sub_04, actor->kind_06, sub)) {
            result = 1;
        }
    }
    if (actor->flags_EC & 0x4000) {
        result = fn_8003DCF4_matches(item->kind_00, item->sub_04, actor->extra_kind_56, actor->extra_sub_58);
    }
    return result;
}
