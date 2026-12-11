typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct OverlayStepTextureTableEntry {
    s16 frame;
    s16 resource;
    u32 word_04;
} OverlayStepTextureTableEntry;

typedef struct OverlayStepTextureTableTable {
    u16 mode;
    s16 count;
    OverlayStepTextureTableEntry entries[1];
} OverlayStepTextureTableTable;

typedef struct OverlayStepTextureTableResource {
    u8 pad_00[0x0C];
    s32 *value;
} OverlayStepTextureTableResource;

typedef struct OverlayStepTextureTableSlot {
    u8 pad_00[8];
    OverlayStepTextureTableResource *resource;
} OverlayStepTextureTableSlot;

typedef struct OverlayStepTextureTableState {
    u8 pad_000[0x100];
    OverlayStepTextureTableSlot **root;
    u8 pad_104[0xFC];
    s16 index;
    s16 frame;
    u8 pad_204[0x38];
    s32 value;
    u8 pad_240[0x20];
    OverlayStepTextureTableTable *table;
} OverlayStepTextureTableState;

u8 overlay_step_texture_table(OverlayStepTextureTableState *state)
{
    OverlayStepTextureTableEntry *entry;
    u8 result = 0;

    if (state->frame <= 1) {
        OverlayStepTextureTableEntry *resourceEntry;

        entry = state->table->entries;
        state->index = state->index + 1;
        if (state->table->count <= state->index) {
            result = (u8)state->table->mode;
            switch (result) {
            case 1:
                state->index = state->table->count - 1;
                break;
            case 2:
                state->index = 0;
                break;
            case 3:
                state->index = state->table->count - 1;
                break;
            }
        }

        state->frame = entry[state->index].frame;
        resourceEntry = state->table->entries;
        resourceEntry += state->index;
        if (resourceEntry->resource >= 0) {
            s16 resource = resourceEntry->resource;
            u8 *root = (u8 *)*state->root;
            OverlayStepTextureTableResource *object =
                *(OverlayStepTextureTableResource **)(root + resource * 12 + 8);
            state->value = *object->value;
        } else {
            state->value = -1;
        }
    } else {
        state->frame = state->frame - 1;
    }

    return result;
}
