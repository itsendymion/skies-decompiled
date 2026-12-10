typedef unsigned char u8;
typedef unsigned int u32;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#define GX_WRITE_U8(value) (GXWGFifo.u8 = (u8)(value))
#define GX_WRITE_U32(value) (GXWGFifo.u32 = (u32)(value))

void __GXSetTmemConfig(u32 config)
{
    switch (config) {
    case 1:
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8C0D8000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x900DC000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8D0D8800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x910DC800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8E0D9000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x920DD000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8F0D9800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x930DD800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAC0DA000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB00DE000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAD0DA800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB10DE800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAE0DB000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB20DF000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAF0DB800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB30DF800);
        break;
    case 0:
    default:
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8C0D8000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x900DC000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8D0D8400);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x910DC400);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8E0D8800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x920DC800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x8F0D8C00);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0x930DCC00);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAC0D9000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB00DD000);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAD0D9400);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB10DD400);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAE0D9800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB20DD800);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xAF0D9C00);
        GX_WRITE_U8(0x61);
        GX_WRITE_U32(0xB30DDC00);
        break;
    }
}
