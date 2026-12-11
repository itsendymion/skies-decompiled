typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct OverlayAttachAlphaTableRecord {
    char pad_00[0x2];
    u8 height_02;
    u8 count_03;
    s16 value_04;
    s16 intensity_06;
} OverlayAttachAlphaTableRecord;

typedef struct OverlayAttachAlphaTableState {
    char pad_000[0x1C];
    f32 height_01C;
    char pad_020[0x168];
    u32 flags_188;
    char pad_18C[0x70];
    s16 active_1FC;
    s16 value_1FE;
    char pad_200[0x4C];
    f32 intensity_24C;
    char pad_250[0xC];
    OverlayAttachAlphaTableRecord *record_25C;
} OverlayAttachAlphaTableState;

int overlay_attach_alpha_table(void *context, OverlayAttachAlphaTableState *state,
                OverlayAttachAlphaTableRecord *record, int index)
{
    s16 requested = index;
    int result = 0;

    index = ((record->count_03 - 1) * 4 + 8) / 4;
    if (index == requested) {
        state->record_25C = record;
        state->active_1FC = 0;
        result = 1;
        state->height_01C = (f32)record->height_02;
        state->intensity_24C = (f32)(record->intensity_06 & 0xFF);
        state->value_1FE = record->value_04;
        state->flags_188 |= 2;
    }

    return result;
}
