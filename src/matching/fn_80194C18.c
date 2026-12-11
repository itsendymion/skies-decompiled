typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct {
    u8 pad[0x11];
    u8 field_11;
    u8 pad_12[0x12];
} CrewMemberRoleEntry;

/* 22 crew records of 0x24 bytes; the name string is at +0. */
extern CrewMemberRoleEntry crew_records[];

/*
 * Returns crew member [index]'s role index (record byte +0x11), used to
 * select the role name (Helmsman, Engineer, ...) via crew_role_name_record.
 */
s32 crew_member_role(s8 index) {
    s32 value = (s8)crew_records[index].field_11;

    return value;
}
