typedef signed int s32;

extern s32 fn_80264A94(s32 chan, s32 dev, s32 *out);

typedef struct ProbeOut {
    s32 pad;
    s32 out;
} ProbeOut;

#pragma scheduling off
s32 fn_80264A6C(s32 chan) {
    ProbeOut probe;

    return fn_80264A94(chan, 0, &probe.out);
}
#pragma scheduling reset
