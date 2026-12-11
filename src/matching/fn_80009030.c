typedef signed short s16;

typedef struct BattleMatchTableCountPayload {
    s16 first;
    s16 pad02;
    s16 second;
} BattleMatchTableCountPayload;

typedef struct BattleMatchTableCountRecord {
    s16 first;
    s16 second;
    char pad04[8];
    BattleMatchTableCountPayload* payload;
} BattleMatchTableCountRecord;

extern int battle_kind_sub_match(s16, s16, int, int);

int battle_match_table_count(
    BattleMatchTableCountRecord* records,
    int first,
    int second,
    s16 filterFirst,
    s16 filterSecond
) {
    BattleMatchTableCountRecord* record;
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
