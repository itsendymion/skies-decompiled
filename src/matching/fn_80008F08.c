typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleMatchTableFindPayload {
    s16 first;
    s16 pad02;
    s16 second;
} BattleMatchTableFindPayload;

typedef struct BattleMatchTableFindRecord {
    s16 first;
    s16 second;
    char pad04[8];
    BattleMatchTableFindPayload* payload;
} BattleMatchTableFindRecord;

extern int battle_kind_sub_match(s16, s16, int, int);

int battle_match_table_find(
    BattleMatchTableFindRecord* records,
    int first,
    int second,
    s16 filterFirst,
    s16 filterSecond,
    s8 mode,
    BattleMatchTableFindRecord** out
) {
    BattleMatchTableFindRecord* record;
    int localMode;
    BattleMatchTableFindPayload* payload;
    u32 filterKey;
    u32 recordKey;
    int matched = 0;
    s16 index;

    if (records != 0) {
        localMode = mode;
        record = records;
        filterKey = (filterSecond << 16) | (s16)filterFirst;
        index = 0;

        while (1) {
            s16 recordFirst = record->first;
            s16 recordSecond = record->second;

            if (recordFirst < 0) {
                break;
            }

            payload = record->payload;
            switch (localMode) {
            case 0:
                if (battle_kind_sub_match(
                        payload->first,
                        payload->second,
                        first,
                        second
                    ) != 0) {
                    matched = 1;
                }
                break;
            case 1:
                recordKey = (recordSecond << 16) | recordFirst;
                if (recordKey == filterKey) {
                    matched = 1;
                }
                break;
            case 2:
                if (battle_kind_sub_match(
                        payload->first,
                        payload->second,
                        first,
                        second
                    ) != 0) {
                    recordKey = (recordSecond << 16) | recordFirst;
                    if (recordKey == filterKey) {
                        matched = 1;
                    }
                }
                break;
            }

            if (matched != 0) {
                *out = records + index;
                return 1;
            }

            record++;
            index++;
        }
    }

    return 0;
}
