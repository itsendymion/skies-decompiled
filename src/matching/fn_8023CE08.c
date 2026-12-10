typedef signed int s32;

extern s32 autoInvalidation_803468B4;

s32 fn_8023CE08(s32 arg0) {
    s32 old = autoInvalidation_803468B4;
    autoInvalidation_803468B4 = arg0;
    return old;
}
