typedef unsigned short u16;
typedef int s32;

typedef struct DVDCommandBlock {
    unsigned char padding[0xC];
    s32 state;
} DVDCommandBlock;

typedef struct DVDDriveInfo {
    u16 revisionLevel;
    u16 deviceCode;
    unsigned char padding[0x1C];
} DVDDriveInfo;

extern DVDDriveInfo DriveInfo_803171E0;

#pragma peephole off
void InquiryCallback_80231C20(s32 result, DVDCommandBlock *block) {
    switch (block->state) {
    case 0: {
        u16 deviceCode = DriveInfo_803171E0.deviceCode;
        *(volatile u16 *)0x800030E6 = deviceCode | 0x8000;
        break;
    }
    default:
        *(volatile u16 *)0x800030E6 = 1;
        break;
    }
}
