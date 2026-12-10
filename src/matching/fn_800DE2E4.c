typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RoutePayload {
    u8 pad_00[0x1C];
    u32 value_1C;
    u32 value_20;
} RoutePayload;

typedef struct RouteRecord {
    u8 pad_00[0x08];
    u32 packed_08;
    RoutePayload *payload_0C;
} RouteRecord;

void gate_record_decode(RouteRecord *record, s8 *enabled, s8 *value,
                 s8 *secondary_value) {
    RoutePayload *payload;
    u32 type;

    if (record == 0) {
        return;
    }
    if (enabled == 0) {
        return;
    }
    if (value == 0) {
        return;
    }
    if (secondary_value == 0) {
        return;
    }

    payload = record->payload_0C;
    type = record->packed_08 >> 16;
    if (payload == 0) {
        return;
    }

    switch (type) {
    case 0:
        *enabled = 1;
        *value = payload->value_1C;
        *secondary_value = payload->value_20;
        break;
    case 1:
        *enabled = 0;
        *value = payload->value_1C;
        *secondary_value = payload->value_20;
        break;
    case 4:
        *enabled = 1;
        *value = payload->value_1C;
        *secondary_value = -1;
        break;
    }
}
