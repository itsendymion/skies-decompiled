typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct PadRowsUpdateInput {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    s16 unk14;
    s16 unk16;
} PadRowsUpdateInput;

typedef struct PadRowsUpdateState {
    u32 current;
    u32 previous;
    u32 fallback;
    u32 output;
    u32 hold_count;
    u32 repeat_limit;
    u32 repeat_row;
    s16 unk1C;
    s16 unk1E;
    u32 unk20;
} PadRowsUpdateState;

typedef struct PadRowsUpdateLoopBases {
    PadRowsUpdateInput** input;
    PadRowsUpdateState* state;
} PadRowsUpdateLoopBases;

extern PadRowsUpdateState lbl_8030A6D4[];
extern PadRowsUpdateInput* pad_record_table[];

void pad_rows_update(void) {
    PadRowsUpdateLoopBases bases;
    s8 i;

    bases.input = pad_record_table;
    bases.state = lbl_8030A6D4;
    i = 0;

    while (i < 4) {
        PadRowsUpdateInput* row = *bases.input;

        bases.state->fallback = row->unk8;
        bases.state->previous = bases.state->current;
        bases.state->current = row->unk0;
        bases.state->unk1C = row->unk14;
        bases.state->unk1E = row->unk16;

        if (bases.state->previous == bases.state->current &&
            bases.state->current != 0) {
            bases.state->hold_count++;
        } else {
            bases.state->hold_count = 0;
            bases.state->repeat_row = 0;
        }

        if (bases.state->repeat_row >= bases.state->repeat_limit) {
            bases.state->hold_count++;
            if (bases.state->hold_count > (bases.state->repeat_limit >> 1)) {
                bases.state->output = bases.state->current;
                bases.state->hold_count = 0;
                if (bases.state->repeat_limit != 0) {
                    bases.state->hold_count = 0;
                }
            } else {
                bases.state->output = 0;
            }
        } else if (bases.state->hold_count >= bases.state->repeat_limit) {
            bases.state->output = bases.state->current;
            bases.state->hold_count = 0;
            bases.state->repeat_row++;
        } else {
            bases.state->output = bases.state->fallback;
        }

        bases.input++;
        bases.state++;
        i++;
    }
}
