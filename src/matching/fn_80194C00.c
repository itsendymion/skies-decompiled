typedef signed char s8;
typedef unsigned char u8;

typedef struct CrewRoleNameRecordEntry {
    u8 bytes[9];
} CrewRoleNameRecordEntry;

extern CrewRoleNameRecordEntry lbl_802E98A0[];

CrewRoleNameRecordEntry* crew_role_name_record(int index) {
    return &lbl_802E98A0[(s8)index];
}
