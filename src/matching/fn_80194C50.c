typedef signed char s8;
typedef unsigned int u32;

typedef struct CrewMemberRecordRecord {
    u32 words[9];
} CrewMemberRecordRecord;

extern CrewMemberRecordRecord crew_records[];

CrewMemberRecordRecord* crew_member_record(s8 index) {
    return &crew_records[index];
}
