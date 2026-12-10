typedef signed int s32;

typedef void (*TRKCallback)(s32, void *);
typedef void (*DBInitComm)(void *, TRKCallback);

extern DBInitComm gDBCommTable[];
extern void TRKEXICallBack(s32 interrupt, void *context);

s32 TRKInitializeIntDrivenUART(s32 arg0, s32 arg1, s32 arg2,
                               void *input_pending_ptr) {
    gDBCommTable[0](input_pending_ptr, TRKEXICallBack);
    return 0;
}
