typedef struct {
    char pad[0x268];
    int value;
} MemoryCardClearSavePhaseUnkInner;

typedef struct {
    char pad[0x24];
    MemoryCardClearSavePhaseUnkInner *inner;
} MemoryCardClearSavePhaseUnk;

/* Clears the save state record's phase word (+0x268, see memory_card_write_save). */
void memory_card_clear_save_phase(MemoryCardClearSavePhaseUnk *arg0) {
    arg0->inner->value = 0;
}
