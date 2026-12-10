typedef unsigned int u32;

typedef struct DVDCommandBlock DVDCommandBlock;

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void* FSTAddress;
} DVDBB2;

extern u32 lbl_80347A50;
extern DVDBB2* bb2_80347A54;
extern void* idTmp_80347A58;

extern int fn_8023CA58(
    DVDCommandBlock* block,
    void* addr,
    long length,
    long offset,
    void (*callback)(long, DVDCommandBlock*));
extern void DVDReset(void);
extern int DVDReadDiskID(
    DVDCommandBlock* block,
    void* diskID,
    void (*callback)(long, DVDCommandBlock*));

void cb_8023D818(long result, DVDCommandBlock* block) {
    if (result > 0) {
        switch (lbl_80347A50) {
        case 0:
            lbl_80347A50 = 1;
            fn_8023CA58(block, bb2_80347A54, 0x20, 0x420, cb_8023D818);
            return;
        case 1:
            lbl_80347A50 = 2;
            fn_8023CA58(
                block,
                bb2_80347A54->FSTAddress,
                (bb2_80347A54->FSTLength + 0x1F) & 0xFFFFFFE0,
                bb2_80347A54->FSTPosition,
                cb_8023D818);
        default:
            return;
        }
    }

    if (result == -1) {
        return;
    } else if (result == -4) {
        lbl_80347A50 = 0;
        DVDReset();
        DVDReadDiskID(block, idTmp_80347A58, cb_8023D818);
    }
}
