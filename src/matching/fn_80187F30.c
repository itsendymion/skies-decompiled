typedef signed char s8;
typedef signed int s32;

typedef struct CommandRowBindSelectionRecordObject {
    unsigned char pad00[0x1C];
    s32 firstIndex;
    s32 secondIndex;
} CommandRowBindSelectionRecordObject;

typedef struct CommandRowBindSelectionRecordState {
    CommandRowBindSelectionRecordObject *object;
    s8 index;
} CommandRowBindSelectionRecordState;

extern s8 moon_stones_owned_mask(void);

void command_row_bind_selection_record(CommandRowBindSelectionRecordState *state, CommandRowBindSelectionRecordObject *object) {
    state->index = moon_stones_owned_mask();
    state->object = object;
    state->object->firstIndex = state->index;
    state->object->secondIndex = state->index;
}
