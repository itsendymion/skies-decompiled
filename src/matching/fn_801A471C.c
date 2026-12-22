typedef struct {
    unsigned char pad_0[0xC];
    int field_C;
    int field_10;
    unsigned char pad_14[0x3C];
} MemoryCardClearTransferCountersRecord;

extern MemoryCardClearTransferCountersRecord card_channel_records[];

void memory_card_clear_transfer_counters(int index) {
    MemoryCardClearTransferCountersRecord *record = &card_channel_records[index];

    record->field_C = 0;
    record->field_10 = 0;
}
