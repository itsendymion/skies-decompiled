typedef signed int s32;
extern s32 fn_8024A324(s32 *handle, s32 arg1, s32 arg2, s32 arg3,
                       void (*callback)(void));
extern void fn_802448E8(void);
extern s32 fn_80245AE0(s32 handle);
s32 fn_8024A46C(s32 *handle, s32 arg1, s32 arg2, s32 arg3)
{
    s32 status = fn_8024A324(handle, arg1, arg2, arg3, fn_802448E8);
    if (status < 0) return status;
    return fn_80245AE0(*handle);
}
