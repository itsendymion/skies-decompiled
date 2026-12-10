typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct MatchEntry {
    s16 unk0;
    s16 unk2;
    char pad4[0xC];
} MatchEntry;

typedef struct MatchNode {
    s16 unk0;
    s16 unk2;
    s16 start;
    s16 end;
    struct MatchNode* child;
    struct MatchNode* next;
} MatchNode;

typedef struct ObjectState {
    char pad0[0xF0];
    u32 flags;
} ObjectState;

typedef struct ObjectInner {
    char pad0[0x4C];
    ObjectState* state;
} ObjectInner;

typedef struct MatchContext {
    char pad0[0x24];
    ObjectInner* inner;
} MatchContext;

typedef struct GlobalState {
    char pad0[0xF0];
    s16 filter;
} GlobalState;

extern GlobalState battle_state;

extern s32 battle_command_is_offered(s32 key, MatchContext* context);
extern s32 battle_match_dispatch_group3_handler(s32 key, MatchEntry* entry, MatchContext* context);
extern s32 battle_command_dispatch_group5(s32 key, MatchEntry* entry, MatchContext* context);

/* Walks 16-byte match entries (the whole table or one node's range),
   dispatches each accepted (second << 16 | first) key through the
   availability check and keyed callbacks, and counts nonzero results. */
s32 battle_match_dispatch_entries(MatchContext* context, MatchEntry* entries, MatchNode* node) {
    MatchEntry* entry;
    s32 count;
    s32 index;

    count = 0;
    index = 0;

    if (node != 0) {
        index = node->start;
    }

    if (entries != 0) {
        entry = &entries[(s16)index];

        while (1) {
            s32 first = entry->unk0;
            s32 second = entry->unk2;
            s32 accept;
            s16 filter;
            ObjectState* state;

            if ((s16)first < 0) {
                break;
            }

            /* Group filter set by battle_match_set_group_filter. */
            filter = battle_state.filter;
            state = context->inner->state;

            if (filter != 0 && second != filter) {
                switch (first) {
                case 0x36:
                    accept = 1;
                    break;
                default:
                    accept = 0;
                    break;
                }
            } else {
                s32 filter_key;

                /* With actor flag 0x8000, the keys below are rejected. */
                if ((state->flags & 0x8000) == 0) {
                    goto flag_accept;
                }

                filter_key = (second << 16) | first;

                switch (filter_key) {
                case 0x30009:
                case 0x3001F:
                case 0x3002A:
                case 0x30036:
                case 0x3003B:
                case 0x30042:
                case 0x30058:
                    accept = 0;
                    goto accept_done;
                default:
                    break;
                }

flag_accept:
                accept = 1;
            }

accept_done:
            if (accept != 0) {
                s32 found;
                s32 key = (second << 16) | first;

                found = 0;
                /* battle_command_is_offered: battle command availability. */
                if (battle_command_is_offered(key, context) == 0) {
                    found = 0;
                } else {
                    switch (key) {
                    case 0x30007:
                    case 0x30032:
                    case 0x30041:
                    case 0x3004E:
                        break;
                    default:
                        /* Keyed callback table lookup. */
                        found = battle_match_dispatch_group3_handler(key, entry, context);
                        break;
                    }
                }

                if (found == 0) {
                    found = battle_command_dispatch_group5(key, entry, context);
                }

                if (found != 0) {
                    count++;
                }
            }

            entry++;
            index++;

            if (node != 0) {
                if ((s16)index >= node->end) {
                    break;
                }
            }
        }
    }

    return count;
}
