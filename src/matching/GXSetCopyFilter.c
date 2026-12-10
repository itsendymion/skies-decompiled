typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u16 vertexCountNot;
    u16 bpSentNot;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
             ((u32)(value) << (shift)))
#define WRITE_BP(reg)       \
    do {                    \
        GXWGFifo.u8 = 0x61; \
        GXWGFifo.u32 = reg; \
    } while (0)

void fn_8024EF50(u8 antialias, u8 sample_pattern[12][2],
                 u8 vertical_filter, u8 filter[7])
{
    u32 sample_locations[4];
    u32 coefficients0;
    u32 coefficients1;

    if (antialias) {
        sample_locations[0] = 0;
        SET_REG_FIELD(sample_locations[0], 4, 0, sample_pattern[0][0]);
        SET_REG_FIELD(sample_locations[0], 4, 4, sample_pattern[0][1]);
        SET_REG_FIELD(sample_locations[0], 4, 8, sample_pattern[1][0]);
        SET_REG_FIELD(sample_locations[0], 4, 12, sample_pattern[1][1]);
        SET_REG_FIELD(sample_locations[0], 4, 16, sample_pattern[2][0]);
        SET_REG_FIELD(sample_locations[0], 4, 20, sample_pattern[2][1]);
        SET_REG_FIELD(sample_locations[0], 8, 24, 1);

        sample_locations[1] = 0;
        SET_REG_FIELD(sample_locations[1], 4, 0, sample_pattern[3][0]);
        SET_REG_FIELD(sample_locations[1], 4, 4, sample_pattern[3][1]);
        SET_REG_FIELD(sample_locations[1], 4, 8, sample_pattern[4][0]);
        SET_REG_FIELD(sample_locations[1], 4, 12, sample_pattern[4][1]);
        SET_REG_FIELD(sample_locations[1], 4, 16, sample_pattern[5][0]);
        SET_REG_FIELD(sample_locations[1], 4, 20, sample_pattern[5][1]);
        SET_REG_FIELD(sample_locations[1], 8, 24, 2);

        sample_locations[2] = 0;
        SET_REG_FIELD(sample_locations[2], 4, 0, sample_pattern[6][0]);
        SET_REG_FIELD(sample_locations[2], 4, 4, sample_pattern[6][1]);
        SET_REG_FIELD(sample_locations[2], 4, 8, sample_pattern[7][0]);
        SET_REG_FIELD(sample_locations[2], 4, 12, sample_pattern[7][1]);
        SET_REG_FIELD(sample_locations[2], 4, 16, sample_pattern[8][0]);
        SET_REG_FIELD(sample_locations[2], 4, 20, sample_pattern[8][1]);
        SET_REG_FIELD(sample_locations[2], 8, 24, 3);

        sample_locations[3] = 0;
        SET_REG_FIELD(sample_locations[3], 4, 0, sample_pattern[9][0]);
        SET_REG_FIELD(sample_locations[3], 4, 4, sample_pattern[9][1]);
        SET_REG_FIELD(sample_locations[3], 4, 8, sample_pattern[10][0]);
        SET_REG_FIELD(sample_locations[3], 4, 12, sample_pattern[10][1]);
        SET_REG_FIELD(sample_locations[3], 4, 16, sample_pattern[11][0]);
        SET_REG_FIELD(sample_locations[3], 4, 20, sample_pattern[11][1]);
        SET_REG_FIELD(sample_locations[3], 8, 24, 4);
    } else {
        sample_locations[0] = 0x01666666;
        sample_locations[1] = 0x02666666;
        sample_locations[2] = 0x03666666;
        sample_locations[3] = 0x04666666;
    }

    WRITE_BP(sample_locations[0]);
    WRITE_BP(sample_locations[1]);
    WRITE_BP(sample_locations[2]);
    WRITE_BP(sample_locations[3]);

    coefficients0 = 0x53000000;
    coefficients1 = 0x54000000;
    if (vertical_filter) {
        SET_REG_FIELD(coefficients0, 6, 0, filter[0]);
        SET_REG_FIELD(coefficients0, 6, 6, filter[1]);
        SET_REG_FIELD(coefficients0, 6, 12, filter[2]);
        SET_REG_FIELD(coefficients0, 6, 18, filter[3]);
        SET_REG_FIELD(coefficients1, 6, 0, filter[4]);
        SET_REG_FIELD(coefficients1, 6, 6, filter[5]);
        SET_REG_FIELD(coefficients1, 6, 12, filter[6]);
    } else {
        SET_REG_FIELD(coefficients0, 6, 0, 0);
        SET_REG_FIELD(coefficients0, 6, 6, 0);
        SET_REG_FIELD(coefficients0, 6, 12, 21);
        SET_REG_FIELD(coefficients0, 6, 18, 22);
        SET_REG_FIELD(coefficients1, 6, 0, 21);
        SET_REG_FIELD(coefficients1, 6, 6, 0);
        SET_REG_FIELD(coefficients1, 6, 12, 0);
    }

    WRITE_BP(coefficients0);
    WRITE_BP(coefficients1);
    gx->bpSentNot = 0;
}
