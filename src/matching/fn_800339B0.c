typedef short s16;

typedef struct Fn800339B0Preset {
    s16 values[8];
} Fn800339B0Preset;

extern Fn800339B0Preset battle_rectangle_presets[];

void battle_preset_copy_eight(Fn800339B0Preset *destination, s16 preset_index) {
    Fn800339B0Preset *source;
    int i;

    if (preset_index >= 4) {
        preset_index = 0;
    }

    source = &battle_rectangle_presets[preset_index];
    for (i = 0; i < 8; i++) {
        destination->values[i] = source->values[i];
    }
}
