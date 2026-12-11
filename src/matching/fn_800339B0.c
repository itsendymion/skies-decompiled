typedef short s16;

typedef struct BattlePresetCopyEightPreset {
    s16 values[8];
} BattlePresetCopyEightPreset;

extern BattlePresetCopyEightPreset battle_rectangle_presets[];

void battle_preset_copy_eight(BattlePresetCopyEightPreset *destination, s16 preset_index) {
    BattlePresetCopyEightPreset *source;
    int i;

    if (preset_index >= 4) {
        preset_index = 0;
    }

    source = &battle_rectangle_presets[preset_index];
    for (i = 0; i < 8; i++) {
        destination->values[i] = source->values[i];
    }
}
