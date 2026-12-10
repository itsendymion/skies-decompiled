typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

/*
 * Count the triangles described by one model polygon-strip record without
 * decoding it.  Same record layout as battle_fragments_from_strip_list: s16 kind at +0, s16 header
 * at +4 (low 14 bits = strip count, high 2 bits = extra halfwords per vertex
 * after the first two), strips start at +6.  Each strip is a signed s16 vertex
 * count (negative = reversed winding) followed by per-vertex data whose size
 * depends on kind.  A strip of N vertices yields N - 2 triangles.
 */
s32 battle_fragments_count_strip_triangles(s16 *input)
{
    int kind;
    u8 extra;
    s16 count;
    s16 i;
    s16 strips;
    s32 total;
    int header;

    header = input[2];
    strips = header & 0x3fff;
    extra = header >> 14;
    kind = input[0];
    input += 3;
    total = 0;
    while (strips != 0) {
        count = *input++;
        if (count < 0) count *= -1;
        total += count - 2;
        for (i = 0; i < count; i++) {
            input++; /* vertex index */
            switch ((u8)kind) {
            case 0x41: case 0x42: case 0x44: case 0x45: case 0x47: case 0x48:
                input += 2; /* halfword pair */
                break;
            }
            switch ((u8)kind) {
            case 0x43: case 0x44: case 0x45: input += 3; break;
            case 0x46: case 0x47: case 0x48: input += 2; break;
            }
            if (i >= 2) input += extra;
        }
        strips--;
    }
    return total;
}
