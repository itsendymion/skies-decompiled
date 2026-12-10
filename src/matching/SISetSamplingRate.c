typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct SamplingCoordinates {
    u16 line;
    u8 count;
} SamplingCoordinates;

extern u32 SamplingRate_80347C58;
static SamplingCoordinates XYNTSC_802FC808[12] = {
    {246, 2}, {15, 18}, {30, 9}, {44, 6}, {52, 5}, {65, 4},
    {87, 3},  {87, 3},  {87, 3}, {131, 2}, {131, 2}, {131, 2},
};
static SamplingCoordinates XYPAL[12] = {
    {296, 2}, {15, 21}, {29, 11}, {45, 7}, {52, 6},  {63, 5},
    {78, 4},  {104, 3}, {104, 3}, {104, 3}, {104, 3}, {156, 2},
};
static char SISetSamplingRateMessage[] =
    "SISetSamplingRate: unknown TV format. Use default.";

extern volatile u16 __VIRegs[64] : 0xCC002000;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern int VIGetTvFormat(void);
extern void OSReport(const char *format, ...);
extern u32 SISetXY(u32 x, u32 y);

void SISetSamplingRate(u32 milliseconds)
{
    SamplingCoordinates *coordinates;
    BOOL enabled;

    if (milliseconds > 11) {
        milliseconds = 11;
    }
    enabled = OSDisableInterrupts();
    SamplingRate_80347C58 = milliseconds;

    switch (VIGetTvFormat()) {
    case 0:
    case 2:
    case 5:
        coordinates = XYNTSC_802FC808;
        break;
    case 1:
        coordinates = XYPAL;
        break;
    default:
        OSReport(SISetSamplingRateMessage);
        milliseconds = 0;
        coordinates = XYNTSC_802FC808;
        break;
    }
    SISetXY(((__VIRegs[54] & 1) ? 2u : 1u) *
                coordinates[milliseconds].line,
            coordinates[milliseconds].count);
    OSRestoreInterrupts(enabled);
}
