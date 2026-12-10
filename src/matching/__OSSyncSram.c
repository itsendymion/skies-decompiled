typedef struct SramControlBlock {
    unsigned char reserved[0x4C];
    int synchronized;
} SramControlBlock;

extern SramControlBlock Scb_80317580;

int __OSSyncSram(void) {
    return Scb_80317580.synchronized;
}
