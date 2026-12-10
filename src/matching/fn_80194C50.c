typedef signed char s8;
typedef unsigned int u32;

typedef struct Fn80194C50Record {
    u32 words[9];
} Fn80194C50Record;

extern Fn80194C50Record crew_records[];

Fn80194C50Record* crew_member_record(s8 index) {
    return &crew_records[index];
}
