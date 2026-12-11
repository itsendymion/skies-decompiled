typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct OverlayStepColourTableEntry {
    u8 pad_00;
    u8 x;
    u8 y;
    u8 z;
    s32 frame;
} OverlayStepColourTableEntry;

typedef struct OverlayStepColourTableTable {
    u8 pad_00[4];
    u16 mode;
    s16 count;
    OverlayStepColourTableEntry entries[1];
} OverlayStepColourTableTable;

typedef struct OverlayStepColourTableState {
    u8 pad_00[0x20];
    float current_x_20;
    float current_y_24;
    float current_z_28;
    u8 pad_2C[0x1D8];
    s16 index_204;
    s16 frame_206;
    u8 pad_208[0x48];
    float target_x_250;
    float target_y_254;
    float target_z_258;
    u8 pad_25C[8];
    OverlayStepColourTableTable* table_264;
} OverlayStepColourTableState;

u8 overlay_step_colour_table(OverlayStepColourTableState* state) {
    OverlayStepColourTableEntry* entry;
    u8 result = 0;

    if (state->frame_206 <= 1) {
        state->current_x_20 = state->target_x_250;
        state->current_y_24 = state->target_y_254;
        state->current_z_28 = state->target_z_258;
        entry = state->table_264->entries;
        state->index_204 = state->index_204 + 1;
        if (state->table_264->count <= state->index_204) {
            result = (u8)state->table_264->mode;
            switch (result) {
            case 1:
                state->index_204 = state->table_264->count - 1;
                break;
            case 2:
                state->index_204 = 0;
                break;
            case 3:
                state->index_204 = state->table_264->count - 1;
                break;
            }
        }

        entry += state->index_204;
        state->target_x_250 = (float)entry->x;
        state->target_y_254 = (float)entry->y;
        state->target_z_258 = (float)entry->z;
        state->frame_206 = entry->frame;
    } else {
        float frame = (float)state->frame_206;
        state->current_x_20 += (state->target_x_250 - state->current_x_20) / frame;
        state->current_y_24 += (state->target_y_254 - state->current_y_24) / frame;
        state->current_z_28 += (state->target_z_258 - state->current_z_28) / frame;
        state->frame_206 = state->frame_206 - 1;
    }

    return result;
}
