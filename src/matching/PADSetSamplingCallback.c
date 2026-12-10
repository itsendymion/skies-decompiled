typedef void (*PADSamplingCallback)(void);
typedef void (*SIPollingHandler)(int interrupt, void *context);

__declspec(section ".sdata") extern PADSamplingCallback lbl_80347AD4;

void fn_802657B4(SIPollingHandler handler);
void fn_80265880(SIPollingHandler handler);
void fn_80241570(int interrupt, void *context);

PADSamplingCallback fn_802415D0(PADSamplingCallback callback)
{
    PADSamplingCallback previous;

    previous = lbl_80347AD4;
    lbl_80347AD4 = callback;
    if (callback) {
        fn_802657B4(fn_80241570);
    } else {
        fn_80265880(fn_80241570);
    }
    return previous;
}
