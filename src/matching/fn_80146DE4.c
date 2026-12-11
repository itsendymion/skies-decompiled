typedef signed short s16;
typedef unsigned char u8;

extern u8 *ship_battle_table;
extern u8 *ship_party_record(void);

typedef struct ShipRecordApplyExtentDeltaRecord {
    u8 pad_00[6];
    s16 field_06;
    u8 pad_08[0x88];
} ShipRecordApplyExtentDeltaRecord;

void ship_record_apply_extent_delta(void *unused, int index) {
    u8 *values = ship_party_record();
    ShipRecordApplyExtentDeltaRecord *records = (ShipRecordApplyExtentDeltaRecord *)ship_battle_table;

    records[index + 2].field_06 +=
        *(s16 *)(values + 6) - *(s16 *)(values + 8);
}
