typedef struct DVDCommandBlock {
    char _00[8];
    unsigned int status;
} DVDCommandBlock;

extern DVDCommandBlock* executing_80347A00;
extern unsigned int lbl_80347A30;
extern int lbl_80347A34;

unsigned int fn_8023AFDC(unsigned int result) {
    unsigned int masked;

    if (result - 0x20000U == 0x400U) {
        lbl_80347A30 = result;
        return 1;
    }

    masked = result & 0xFFFFFFU;
    if (masked == 0x62800U || masked == 0x23A00U || masked == 0xB5A01U) {
        return 0;
    }

    lbl_80347A34++;
    if (lbl_80347A34 == 2) {
        if (masked == lbl_80347A30) {
            lbl_80347A30 = masked;
            return 1;
        }
        lbl_80347A30 = masked;
        return 2;
    }

    lbl_80347A30 = masked;
    if (masked == 0x31100U || executing_80347A00->status == 5) {
        return 2;
    }

    return 3;
}
