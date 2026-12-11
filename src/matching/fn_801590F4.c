typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct ShipGaugePayloadBuildRecordsRecord {
    char pad_00[0x1A];
    s16 state_1A;
    char pad_1C[0x02];
    s16 mode_1E;
    char pad_20[0x02];
    u8 value_22;
} ShipGaugePayloadBuildRecordsRecord;

typedef struct ShipGaugePayloadBuildRecordsPayload {
    char pad_00[0x12];
    s16 state_12;
    char pad_14[0x28];
    u16 flags_3C;
    u16 flags_3E;
    u16 flags_40;
    char pad_42[0x2A];
    s16 value_6C;
    char pad_6E[0x2E];
} ShipGaugePayloadBuildRecordsPayload;

#define EMIT_RECORD(bit) \
    if ((flags & (1 << (bit))) != 0) { \
        record[count].state_1A = (bit); \
        if ((payload->flags_40 & (1 << (bit))) != 0) { \
            record[count].value_22 = (u8)payload->value_6C; \
            record[count].mode_1E = 2; \
        } else { \
            record[count].value_22 = 0xFF; \
            record[count].mode_1E = value; \
        } \
        count++; \
        if (count >= 8) { \
            return 8; \
        } \
    }

u8 ship_gauge_payload_build_records(ShipGaugePayloadBuildRecordsPayload *payload, int mode)
{
    ShipGaugePayloadBuildRecordsRecord *record = (ShipGaugePayloadBuildRecordsRecord *)((char *)payload + 0x9C);
    int value = 0;
    u8 count = 0;
    u16 flags;

    if (mode != 0) {
        if (payload->state_12 != 4 && payload->state_12 != 5) {
            flags = payload->flags_3C;
        } else {
            flags = payload->flags_3E;
            if (flags != 0) {
                value = 1;
            }
        }
        EMIT_RECORD(0)
        EMIT_RECORD(1)
        EMIT_RECORD(2)
        EMIT_RECORD(3)
        EMIT_RECORD(4)
        EMIT_RECORD(5)
        EMIT_RECORD(6)
        EMIT_RECORD(7)
        EMIT_RECORD(8)
        EMIT_RECORD(9)
        EMIT_RECORD(10)
    } else {
        record->state_1A = 11;
        record->value_22 = 0xFF;
        record->mode_1E = 3;
        count = 1;
    }

    {
        u8 i;
        for (i = count; i < 8; i++) {
            record[i].state_1A = -1;
        }
    }

    if (payload->value_6C <= 0) {
        payload->flags_40 = 0;
    }
    return count;
}
