typedef signed char s8;
typedef unsigned char u8;

typedef struct CrewRoleNameRecordEntry {
    u8 bytes[9];
} CrewRoleNameRecordEntry;

extern CrewRoleNameRecordEntry crew_role_names[];

CrewRoleNameRecordEntry* crew_role_name_record(int index) {
    return &crew_role_names[(s8)index];
}
