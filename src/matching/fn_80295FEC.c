typedef signed int s32;
typedef unsigned int u32;

extern u32 *vertex_stream_work_area;

/* Records `buffer` as the current work area, then stores zero to its first
 * word size / 16 times (retail never advances the pointer). */
void vertex_stream_set_work_area(u32 *buffer, s32 size)
{
    s32 i;

    vertex_stream_work_area = buffer;
    size = (u32)size >> 4;
    for (i = 0; i < size; i++) {
        *buffer = 0;
    }
}
