typedef signed short s16;

typedef struct Fn80009030Payload {
    s16 first;
    s16 pad02;
    s16 second;
} Fn80009030Payload;

typedef struct Fn80009030Record {
    s16 first;
    s16 second;
    char pad04[8];
    Fn80009030Payload* payload;
} Fn80009030Record;

extern int battle_kind_sub_match(s16, s16, int, int);

int battle_match_table_count(
    Fn80009030Record* records,
    int first,
    int second,
    s16 filterFirst,
    s16 filterSecond
) {
    Fn80009030Record* record;
    unsigned int filterKey;
    int count = 0;
    int filterEnabled = 0;

    if (filterFirst >= 0) {
        if (filterSecond >= 0) {
            filterEnabled = 1;
        }
    }

    if (records != 0) {
        record = records;
        filterKey = (filterSecond << 16) | (s16)filterFirst;

        while (1) {
            s16 recordFirst = record->first;
            s16 recordSecond = record->second;

            if (recordFirst < 0) {
                break;
            }

            if (battle_kind_sub_match(
                    record->payload->first,
                    record->payload->second,
                    first,
                    second
                ) != 0) {
                unsigned int key = (recordSecond << 16) | recordFirst;

                switch (key) {
                case 0x30041:
                    break;
                default:
                    if (filterEnabled == 0 || key == filterKey) {
                        count++;
                    }
                    break;
                }
            }

            record++;
        }
    }

    return count;
}
