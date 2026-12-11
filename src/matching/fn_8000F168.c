typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleMaModelCopyTextureWordCopySourceInner {
    char pad_0[0x8];
    u32 value;
} BattleMaModelCopyTextureWordCopySourceInner;

typedef struct BattleMaModelCopyTextureWordCopySource {
    BattleMaModelCopyTextureWordCopySourceInner *inner;
} BattleMaModelCopyTextureWordCopySource;

typedef struct BattleMaModelCopyTextureWordMatchData {
    char pad_0[0xC];
} BattleMaModelCopyTextureWordMatchData;

typedef struct BattleMaModelCopyTextureWordMiddle {
    char pad_0[0x8];
    BattleMaModelCopyTextureWordCopySource *copy_source;
    char pad_C[0x4];
    BattleMaModelCopyTextureWordMatchData *match_data;
} BattleMaModelCopyTextureWordMiddle;

typedef struct BattleMaModelCopyTextureWordEntry {
    char pad_0[0x24];
    BattleMaModelCopyTextureWordMiddle *middle;
} BattleMaModelCopyTextureWordEntry;

typedef struct BattleMaModelCopyTextureWordDestInner {
    char pad_0[0x8];
    u32 value;
} BattleMaModelCopyTextureWordDestInner;

typedef struct BattleMaModelCopyTextureWordArg {
    BattleMaModelCopyTextureWordDestInner *dest;
} BattleMaModelCopyTextureWordArg;

typedef struct BattleMaModelCopyTextureWordLoopState {
    u8 index;
    BattleMaModelCopyTextureWordEntry *current_entry;
    BattleMaModelCopyTextureWordEntry *found_entry;
} BattleMaModelCopyTextureWordLoopState;

extern BattleMaModelCopyTextureWordEntry *battle_character_tasks[];
int name_is_ma1_or_ma2(void *);

void battle_ma_model_copy_texture_word(BattleMaModelCopyTextureWordArg *arg0) {
    BattleMaModelCopyTextureWordLoopState state;
    int found;

    for (state.index = 0; state.index < 14; state.index++) {
        state.current_entry = battle_character_tasks[state.index];

        if (state.current_entry != 0 &&
            name_is_ma1_or_ma2(state.current_entry->middle->match_data + 1) != 0) {
            state.found_entry = state.current_entry;
            found = 1;
            goto done;
        }
    }
    found = 0;

done:
    if (found != 0) {
        arg0->dest->value =
            state.found_entry->middle->copy_source->inner->value;
    }
}
