typedef unsigned char u8;

extern int fn_80237204(void *buffer, int length, int offset);

void fn_80234EB0(void *buffer, int length, int offset)
{
    int chunk_length;

    while (length > 0) {
        chunk_length = length <= 0x100 ? length : 0x100;
        length -= chunk_length;

        while (!fn_80237204(buffer, chunk_length, offset)) {
        }

        offset += chunk_length;
        buffer = (u8*)buffer + chunk_length;
    }
}
