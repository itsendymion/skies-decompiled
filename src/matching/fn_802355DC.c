extern void **InterruptHandlerTable_80347930;

void *fn_802355DC(int interrupt) {
    return InterruptHandlerTable_80347930[(short)interrupt];
}
