typedef unsigned int u32;

typedef struct DVDCommandBlock {
    struct DVDCommandBlock* next;
    struct DVDCommandBlock* prev;
    u32 command;
    int state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    void (*callback)(int result, struct DVDCommandBlock* block);
    void* userData;
} DVDCommandBlock;

volatile u32 __DIRegs[] : 0xCC006000;

extern DVDCommandBlock DummyCommandBlock_803180E0;
extern DVDCommandBlock* executing_80347A00;
extern int lbl_80347A14;
extern void (*lbl_80347A44)(DVDCommandBlock* block);
extern void (*lbl_803468B8)(DVDCommandBlock* block, void (*callback)(u32));

extern void stateReady_8023BD48(void);
extern void fn_8023C344(u32 intType);
extern int fn_80239BDC(void* addr, u32 length, u32 offset, void (*callback)(u32));
extern int fn_80239E74(u32 offset, void (*callback)(u32));
extern int fn_80239F34(void* addr, void (*callback)(u32));
extern int DVDLowStopMotor(void (*callback)(u32));
extern int fn_8023A0F0(void* addr, void (*callback)(u32));
extern int fn_8023A18C(u32 subcmd, u32 length, u32 offset, void (*callback)(u32));
extern int fn_8023A224(u32 subcmd, void (*callback)(u32));
extern int fn_8023A2B0(u32 enable, u32 size, void (*callback)(u32));

void stateBusy_8023C024(DVDCommandBlock* block) {
    lbl_80347A44 = stateBusy_8023C024;
    switch (block->command) {
    case 5:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_80239F34(block->addr, fn_8023C344);
        return;
    case 1:
    case 4:
        if (block->length == 0) {
            DVDCommandBlock* finished = executing_80347A00;
            executing_80347A00 = &DummyCommandBlock_803180E0;
            finished->state = 0;
            if (finished->callback != 0) {
                finished->callback(0, finished);
            }
            stateReady_8023BD48();
            return;
        }
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize =
            (block->length - block->transferredSize > 0x80000)
                ? 0x80000
                : (block->length - block->transferredSize);
        fn_80239BDC((char*)block->addr + block->transferredSize,
                    block->currTransferSize,
                    block->offset + block->transferredSize,
                    fn_8023C344);
        return;
    case 2:
        __DIRegs[1] = __DIRegs[1];
        fn_80239E74(block->offset, fn_8023C344);
        return;
    case 3:
        DVDLowStopMotor(fn_8023C344);
        return;
    case 15:
        DVDLowStopMotor(fn_8023C344);
        return;
    case 6:
        __DIRegs[1] = __DIRegs[1];
        if (lbl_80347A14 != 0) {
            executing_80347A00->currTransferSize = 0;
            fn_8023A224(0, fn_8023C344);
            return;
        }
        executing_80347A00->currTransferSize = 1;
        fn_8023A18C(0, block->length, block->offset, fn_8023C344);
        return;
    case 7:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A18C(0x10000, 0, 0, fn_8023C344);
        return;
    case 8:
        __DIRegs[1] = __DIRegs[1];
        lbl_80347A14 = 1;
        fn_8023A18C(0, 0, 0, fn_8023C344);
        return;
    case 9:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A224(0, fn_8023C344);
        return;
    case 10:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A224(0x10000, fn_8023C344);
        return;
    case 11:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A224(0x20000, fn_8023C344);
        return;
    case 12:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A224(0x30000, fn_8023C344);
        return;
    case 13:
        __DIRegs[1] = __DIRegs[1];
        fn_8023A2B0(block->offset, block->length, fn_8023C344);
        return;
    case 14:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_8023A0F0(block->addr, fn_8023C344);
        return;
    }
    lbl_803468B8(block, fn_8023C344);
}
