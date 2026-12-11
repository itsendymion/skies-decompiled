typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleResourceAttachDispatchPairRecord {
    s16 status;
    u8 pad2[0x2];
    void* value;
} BattleResourceAttachDispatchPairRecord;

/* Stores `value` in the record unless it is the negative-status
   terminator. */
void battle_resource_attach_dispatch_pair(void* value, BattleResourceAttachDispatchPairRecord* record) {
    if (record->status < 0) {
        return;
    }

    record->value = value;
}
