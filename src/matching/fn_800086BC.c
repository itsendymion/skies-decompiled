typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct MatchEntry MatchEntry;

typedef struct MatchNode {
    s16 unk0;
    s16 unk2;
    s16 start;
    s16 end;
    struct MatchNode *child;
    struct MatchNode *next;
} MatchNode;

typedef struct ObjectState {
    u8 pad0[0x06];
    s16 field_06;
    s16 field_08;
} ObjectState;

typedef struct ObjectInner {
    u8 pad0[0x4C];
    ObjectState *state;
} ObjectInner;

typedef struct MatchContext {
    u8 pad0[0x24];
    ObjectInner *inner;
} MatchContext;

extern s32 battle_match_dispatch_entries(MatchContext *context, MatchEntry *entries, MatchNode *node);
extern MatchNode *battle_match_build_node(MatchEntry *entries, s16 a, s16 b);
extern void arena_free_list0_clone(MatchNode *node);

static inline s32 run_match(MatchContext *context, MatchEntry *entries, MatchNode *node) {
    if (node != 0) {
        return (s16)battle_match_dispatch_entries(context, entries, node);
    } else {
        return battle_match_dispatch_entries(context, entries, 0);
    }
}

s32 battle_match_dispatch_with_selectors(MatchContext *context, s16 a, s16 b, MatchEntry *entries, MatchNode *node, u8 mode) {
    ObjectState *state;
    s16 saved_a;
    s16 saved_b;
    s32 result;
    MatchNode *list;
    MatchNode *cursor;

    if (entries == 0) {
        return 0;
    }
    state = context->inner->state;
    saved_a = state->field_06;
    saved_b = state->field_08;
    state->field_06 = a;
    state->field_08 = b;
    if (node != 0) {
        result = run_match(context, entries, node);
    } else {
        switch (mode) {
        case 1:
            list = battle_match_build_node(entries, a, b);
            if (list != 0) {
                result = run_match(context, entries, list);
                cursor = list;
                while (cursor != 0) {
                    if (cursor->child == 0) {
                        break;
                    }
                    cursor = cursor->child;
                }
                while (cursor != 0) {
                    list = cursor->next;
                    arena_free_list0_clone(cursor);
                    cursor = list;
                }
            } else {
                result = battle_match_dispatch_entries(context, entries, 0);
            }
            break;
        default:
            result = battle_match_dispatch_entries(context, entries, 0);
            break;
        }
    }
    state->field_06 = saved_a;
    state->field_08 = saved_b;
    return result;
}
