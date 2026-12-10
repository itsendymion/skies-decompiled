typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct LinkedState {
    unsigned char pad_00[0x3C];
    s32 position;
    unsigned char pad_40[4];
    s16 value;
} LinkedState;

typedef struct LinkedStateObject {
    unsigned char pad_00[0x24];
    LinkedState *state;
} LinkedStateObject;

typedef struct LinkedStateSource {
    unsigned char pad_00[0x0C];
    s16 linkedValue;
    unsigned char pad_0E[0x0E];
    u32 flags;
    unsigned char pad_20[0x62];
    s16 sourceValue;
} LinkedStateSource;

extern LinkedStateObject *battle_piece_tasks[];
extern LinkedStateSource *battle_members[];

extern void battle_action_status_roll(int sourceIndex, s16 index, int arg2, s8 value);

void LINKED_STATE_HANDLER_NAME(
    int sourceIndex, s16 index, int arg2, s8 value)
{
    LinkedStateSource *source = battle_members[index];

    if (source->flags & 0x6950) {
        battle_piece_tasks[index]->state->value = -1;
        battle_piece_tasks[index]->state->position = -1;
    } else {
        battle_action_status_roll(sourceIndex, index, arg2, value);
    }

    if (value == battle_piece_tasks[index]->state->value) {
        source->linkedValue =
            battle_members[(s16)sourceIndex]->sourceValue;
    }
}
