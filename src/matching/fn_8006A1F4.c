typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef enum Bool8006A1F4 {
    BOOL_8006A1F4_FALSE,
    BOOL_8006A1F4_TRUE
} Bool8006A1F4;

typedef struct State8006A1F4 {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} State8006A1F4;

typedef struct Object8006A1F4 {
    unsigned char pad_00[0x24];
    State8006A1F4 *state;
} Object8006A1F4;

typedef struct Source8006A1F4 {
    unsigned char pad_00[0x0E];
    s16 codeMask;
    unsigned char pad_10[0x0C];
    u32 flags;
} Source8006A1F4;

extern Object8006A1F4 *battle_piece_tasks[];
extern Source8006A1F4 *battle_members[];

extern void battle_action_status_roll(int arg0, s16 index, int arg2, s8 value);

void battle_action_effect_codes_from_12(int arg0, s16 index, int arg2, s8 value)
{
    Source8006A1F4 *source = battle_members[index];

    if (!(source->flags & 0x6100)) {
        Bool8006A1F4 codeBlocked =
            (source->codeMask & (1 << (value - 0x12))) != 0;

        if (!codeBlocked) {
            switch (value) {
            case 0x14:
            case 0x15:
                if (!(source->codeMask & 0x100)) {
                    battle_piece_tasks[index]->state->value = value;
                    battle_piece_tasks[index]->state->position = -1;
                    return;
                }
                break;
            default:
                battle_action_status_roll(arg0, index, arg2, value);
                return;
            }
        }
    }

    battle_piece_tasks[index]->state->value = -1;
    battle_piece_tasks[index]->state->position = -1;
}
