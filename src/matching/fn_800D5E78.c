typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;

typedef struct OverlayStepAlphaTableTable {
    u16 mode;
    u8 pad_02;
    u8 count;
    u8 entries[1];
} OverlayStepAlphaTableTable;

typedef struct OverlayStepAlphaTableState {
    u8 pad_00[0x1C];
    float current_1C;
    u8 pad_20[0x1DC];
    s16 index_1FC;
    s16 frame_1FE;
    u8 pad_200[0x4C];
    float target_24C;
    u8 pad_250[0x0C];
    OverlayStepAlphaTableTable* table_25C;
} OverlayStepAlphaTableState;

u8 overlay_step_alpha_table(OverlayStepAlphaTableState* state) {
    u8* entry;
    u8 result = 0;

    if (state->frame_1FE <= 1) {
        state->current_1C = state->target_24C;
        entry = state->table_25C->entries;
        state->index_1FC = state->index_1FC + 1;
        if (state->index_1FC >= (s16)state->table_25C->count) {
            result = (u8)state->table_25C->mode;
            switch (result) {
            case 1:
                state->index_1FC = state->table_25C->count - 1;
                break;
            case 2:
                state->index_1FC = 0;
                break;
            case 3:
                state->index_1FC = state->table_25C->count - 1;
                break;
            }
        }

        entry += state->index_1FC << 2;
        state->target_24C = (float)(*(s16*)(entry + 2) & 0xFF);
        state->frame_1FE = *(s16*)entry;
    } else {
        state->current_1C +=
            (state->target_24C - state->current_1C) / (float)state->frame_1FE;
        state->frame_1FE = state->frame_1FE - 1;
    }

    return result;
}
