typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void fn_80285544(void);
extern void fn_8028550C(void);
extern void fn_80267CC8(u8 volume, u16 time, u32 sequenceId, u8 mode);

void fn_8026DCE4(u8 volume, u16 time, u32 sequenceId, u8 mode)
{
    fn_80285544();
    fn_80267CC8(volume, time, sequenceId, mode);
    fn_8028550C();
}
