typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801B8E68FlagState {
    u8 pad_00[8];
    u32 flags_08;
} Fn801B8E68FlagState;

typedef struct Fn801B8E68State {
    u8 pad_000[0x11C];
    s32 pending_11C;
    u8 pad_120[4];
    u32 limit_124;
} Fn801B8E68State;

typedef struct Fn801B8E68Object {
    u8 pad_00[0x24];
    Fn801B8E68State *state_24;
} Fn801B8E68Object;

extern Fn801B8E68FlagState *pad_record_table[];
extern u8 game_progress[];

static inline u32 get_pending(Fn801B8E68State *state)
{
    return state->pending_11C;
}

void shop_pay_out_pending_gold(Fn801B8E68Object *object)
{
    u32 pending;
    u32 limit;
    s32 threshold = 0x05F5E0FF;

    pending = get_pending(object->state_24);
    if (pending == 0) {
        return;
    }

    if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
        *(s32 *)(game_progress + 0x34C) += pending;
        object->state_24->pending_11C = 0;
        if (*(s32 *)(game_progress + 0x34C) >= threshold) {
            *(s32 *)(game_progress + 0x34C) = threshold;
        }
        return;
    }

    limit = object->state_24->limit_124;
    if (pending <= limit) {
        *(s32 *)(game_progress + 0x34C) += pending;
        object->state_24->pending_11C = 0;
        if (*(s32 *)(game_progress + 0x34C) >= threshold) {
            *(s32 *)(game_progress + 0x34C) = threshold;
        }
        return;
    }

    object->state_24->pending_11C = pending - limit;
    *(s32 *)(game_progress + 0x34C) += object->state_24->limit_124;
    if (*(s32 *)(game_progress + 0x34C) >= threshold) {
        *(s32 *)(game_progress + 0x34C) = threshold;
    }
}
