typedef struct {
    char pad[0x268];
    int value;
} Unk801A4060Inner;

typedef struct {
    char pad[0x24];
    Unk801A4060Inner *inner;
} Unk801A4060;

/* Clears the save state record's phase word (+0x268, see memory_card_write_save). */
void memory_card_clear_save_phase(Unk801A4060 *arg0) {
    arg0->inner->value = 0;
}
