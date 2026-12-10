typedef signed int s32;
typedef unsigned short u16;
typedef void (*CardCallback)(s32 channel, s32 result);
extern u16 fn_80245804(void);
extern s32 fn_802491F8(s32 channel, u16 encoding, CardCallback callback);
s32 fn_80249850(s32 channel, CardCallback callback) {
  return fn_802491F8(channel, fn_80245804(), callback);
}
