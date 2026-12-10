typedef signed int s32;

extern volatile s32 RunQueueHint_80347984;

extern void SelectThread(s32 yield);

void __OSReschedule(void)
{
    if (RunQueueHint_80347984 != 0) {
        SelectThread(0);
    }
}
