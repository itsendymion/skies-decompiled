typedef unsigned int u32;
typedef float f32;

typedef struct StateRecord {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
    u32 word10;
    f32 value14;
    u32 word18;
    u32 word1C;
    u32 field20;
} StateRecord;

extern StateRecord shape_dispatch_records[];
extern StateRecord * shape_dispatch;

void shape_select_record(u32 index) {
    index *= sizeof(StateRecord);
    shape_dispatch = (StateRecord *)((char *)shape_dispatch_records + index);
}
