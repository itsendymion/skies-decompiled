typedef signed int s32;
typedef unsigned char u8;

typedef struct DispatchTable {
    u8 fields[0x48];
} DispatchTable;

extern DispatchTable motion_dispatch_records[];
extern DispatchTable * motion_dispatch;

void motion_select_dispatch_record(s32 index) {
    index *= sizeof(DispatchTable);
    motion_dispatch = (DispatchTable *)((u8 *)motion_dispatch_records + index);
}
