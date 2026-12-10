typedef unsigned char u8;

void *model_chunk_vertex_data_offset(int token, u8 *base) {
    int kind = (u8)token;

    switch (kind) {
    case 0x29:
        return base + 0x18;
    case 0x22:
        return base + 0x0C;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x30:
        return base + 0x10;
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
        return base + 0x1C;
    case 0x31:
    case 0x32:
        return base + 0x14;
    default:
        return (void *)token;
    }
}
