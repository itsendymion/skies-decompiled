typedef unsigned char u8;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 pad_0A[0x16];
} DVDDiskID;

extern int fn_8025EF48(const char *left, const char *right,
                       unsigned int length);

int fn_8023D6F0(const DVDDiskID *left, const DVDDiskID *right)
{
    if (left->gameName[0] != '\0' && right->gameName[0] != '\0' &&
        fn_8025EF48(left->gameName, right->gameName, 4) != 0) {
        return 0;
    }

    if (left->company[0] == '\0' || right->company[0] == '\0' ||
        fn_8025EF48(left->company, right->company, 2) != 0) {
        return 0;
    }

    if (left->diskNumber != 0xFF && right->diskNumber != 0xFF &&
        left->diskNumber != right->diskNumber) {
        return 0;
    }

    if (left->gameVersion != 0xFF && right->gameVersion != 0xFF &&
        left->gameVersion != right->gameVersion) {
        return 0;
    }

    return 1;
}
