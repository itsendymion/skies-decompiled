typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

extern void DCFlushRange(void *address, u32 length);

static inline u32 fn_802990BC_spread(u32 value)
{
    return (value & 1) | ((value & 2) << 1) | ((value & 4) << 2) | ((value & 8) << 3) |
           ((value & 0x10) << 4) | ((value & 0x20) << 5) | ((value & 0x40) << 6) |
           ((value & 0x80) << 7) | ((value & 0x100) << 8);
}

void render_texture_twiddle_16bit(u16 *destination, s16 *source, s32 size)
{
    s32 y;
    s32 x;
    s16 *line;
    u32 spreadY;

    for (y = 0; y < size; y++) {
        spreadY = fn_802990BC_spread(y) | ((y & 0x200) << 9);
        line = &source[y * size];
        for (x = 0; x < size; x++) {
            destination[spreadY | ((fn_802990BC_spread(x) | ((x & 0x200) << 9)) << 1)] = line[x];
        }
    }
    DCFlushRange(destination, size);
}
