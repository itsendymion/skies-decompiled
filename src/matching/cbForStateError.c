typedef unsigned int u32;
typedef int s32;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    unsigned char pad_00[0x0C];
    s32 state;
    unsigned char pad_10[0x18];
    DVDCallback callback;
};

extern DVDCommandBlock *executing_80347A00;
extern DVDCommandBlock DummyCommandBlock_803180E0;
extern s32 FatalErrorFlag_80347A18;
extern u32 lbl_80347A20;
extern DVDCallback lbl_80347A24;

extern void fn_8023AF80(void);
extern void fn_8023D7E8(void);
extern void stateReady(void);

void cbForStateError(u32 interruptType)
{
    DVDCommandBlock *finished;

    if (interruptType == 0x10) {
        executing_80347A00->state = -1;
        fn_8023AF80();
        return;
    }

    fn_8023D7E8();
    finished = executing_80347A00;
    FatalErrorFlag_80347A18 = 1;
    executing_80347A00 = &DummyCommandBlock_803180E0;

    if (finished->callback != 0) {
        finished->callback(-1, finished);
    }

    if (lbl_80347A20 != 0) {
        lbl_80347A20 = 0;
        if (lbl_80347A24 != 0) {
            lbl_80347A24(0, finished);
        }
    }

    stateReady();
}
