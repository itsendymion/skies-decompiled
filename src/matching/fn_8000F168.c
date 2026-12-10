typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8000F168CopySourceInner {
    char pad_0[0x8];
    u32 value;
} Fn8000F168CopySourceInner;

typedef struct Fn8000F168CopySource {
    Fn8000F168CopySourceInner *inner;
} Fn8000F168CopySource;

typedef struct Fn8000F168MatchData {
    char pad_0[0xC];
} Fn8000F168MatchData;

typedef struct Fn8000F168Middle {
    char pad_0[0x8];
    Fn8000F168CopySource *copy_source;
    char pad_C[0x4];
    Fn8000F168MatchData *match_data;
} Fn8000F168Middle;

typedef struct Fn8000F168Entry {
    char pad_0[0x24];
    Fn8000F168Middle *middle;
} Fn8000F168Entry;

typedef struct Fn8000F168DestInner {
    char pad_0[0x8];
    u32 value;
} Fn8000F168DestInner;

typedef struct Fn8000F168Arg {
    Fn8000F168DestInner *dest;
} Fn8000F168Arg;

typedef struct Fn8000F168LoopState {
    u8 index;
    Fn8000F168Entry *current_entry;
    Fn8000F168Entry *found_entry;
} Fn8000F168LoopState;

extern Fn8000F168Entry *battle_character_tasks[];
int name_is_ma1_or_ma2(void *);

void battle_ma_model_copy_texture_word(Fn8000F168Arg *arg0) {
    Fn8000F168LoopState state;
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
