typedef unsigned short u16;

extern int ninja_vertex_stride_words(int kind);

int ninja_count_vertices(u16 *node)
{
    int zero;
    int kind;
    int step;
    int size;
    u16 count;
    u16 *payload;
    int total;

    if (node == 0) {
        return 0;
    }
    total = zero = 0;
    do {
        kind = node[1] & 0xFF;
        size = node[0];
        payload = node + 2;
        step = ninja_vertex_stride_words(kind);
        if (step >= 0) {
            count = payload[0];
        }
        if (!(zero <= step)) {
            size = step & 0xFFFF;
        }
        if (step > 0) {
            total += count;
        }
        node = (u16 *)((char *)payload + (size << 2));
    } while (kind != 0xFF);
    return total;
}
