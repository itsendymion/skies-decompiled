typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct OverlayAttachColourTableRecord {
    u8 pad_00;
    u8 value_01;
    u8 value_02;
    u8 value_03;
    u16 flags_04;
    short count_06;
    u8 pad_08;
    u8 value_09;
    u8 value_0A;
    u8 value_0B;
    u32 value_0C;
} OverlayAttachColourTableRecord;

typedef struct OverlayAttachColourTableState {
    u8 pad_000[0x20];
    f32 value_020;
    f32 value_024;
    f32 value_028;
    u8 pad_02C[0x8];
    u32 mode_034;
    u8 pad_038[0x150];
    u32 flags_188;
    u8 pad_18C[0x78];
    short active_204;
    u16 value_206;
    u8 pad_208[0x48];
    f32 value_250;
    f32 value_254;
    f32 value_258;
    u8 pad_25C[0x8];
    OverlayAttachColourTableRecord* record_264;
} OverlayAttachColourTableState;

int overlay_attach_colour_table(void* context, OverlayAttachColourTableState* state,
                OverlayAttachColourTableRecord* record, int index) {
    short requested = index;
    int result = 0;
    int mode;

    index = ((record->count_06 - 1) * 8 + 0x10) / 4;
    if (index == requested) {
        state->record_264 = record;
        state->active_204 = 0;
        mode = 6;
        if ((record->flags_04 & 0x8000) != 0) {
            mode = 10;
        }
        state->mode_034 = mode;
        state->value_020 = (f32)record->value_01;
        state->value_024 = (f32)record->value_02;
        state->value_028 = (f32)record->value_03;
        state->value_250 = (f32)record->value_09;
        state->value_254 = (f32)record->value_0A;
        state->value_258 = (f32)record->value_0B;
        state->value_206 = record->value_0C;
        state->flags_188 |= 4;
        result = 1;
    }
    return result;
}
