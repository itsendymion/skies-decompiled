typedef signed int s32;

typedef struct {
    char pad[0x1c];
    s32 offset;
} OffsetEntry;

/*
 * Returns a pointer to the data of archive directory record arg1
 * (archive + record offset at +0x14).
 */
void *archive_member_data(s32 arg0, s32 arg1) {
    OffsetEntry *entry = (OffsetEntry *)arg0;
    s32 offset = entry[arg1].offset;
    return (void *)(offset + arg0);
}
