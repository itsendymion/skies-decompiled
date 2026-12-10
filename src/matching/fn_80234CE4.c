typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void fn_80234CE4(u8* source, u8* destination) {
    int i;
    int link;
    int backReferenceOffset;
    int codeOffset;
    int destinationOffset;
    int linkOffset;
    int literalOffset;
    int count;
    int outputSize;
    unsigned int bitsRemaining;
    unsigned int code;

    outputSize = *(int*)(source + 0x4);
    linkOffset = *(int*)(source + 0x8);
    literalOffset = *(int*)(source + 0xC);

    destinationOffset = 0;
    bitsRemaining = 0;
    codeOffset = 16;

    do {
        if (bitsRemaining == 0) {
            code = *(u32*)(source + codeOffset);
            codeOffset += sizeof(u32);
            bitsRemaining = sizeof(u32) * 8;
        }

        if (code & 0x80000000) {
            destination[destinationOffset++] = source[literalOffset++];
        } else {
            link = source[linkOffset] << 8 | source[linkOffset + 1];
            linkOffset += sizeof(u16);

            backReferenceOffset = destinationOffset - (link & 0x0FFF);
            count = link >> 12;
            if (count == 0) {
                count = source[literalOffset++] + 0x12;
            } else {
                count += 2;
            }

            for (i = 0; i < count; i++, destinationOffset++, backReferenceOffset++) {
                destination[destinationOffset] = destination[backReferenceOffset - 1];
            }
        }

        code <<= 1;
        bitsRemaining--;
    } while (destinationOffset < outputSize);
}
