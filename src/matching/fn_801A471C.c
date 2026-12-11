typedef struct {
    unsigned char pad_0[0xC];
    int field_C;
    int field_10;
    unsigned char pad_14[0x3C];
} MemoryCardClearTransferCountersRecord;

extern MemoryCardClearTransferCountersRecord lbl_803081CC[];

void memory_card_clear_transfer_counters(int index) {
    MemoryCardClearTransferCountersRecord *record = &lbl_803081CC[index];

    record->field_C = 0;
    record->field_10 = 0;
}
