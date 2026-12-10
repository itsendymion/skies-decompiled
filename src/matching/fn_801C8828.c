typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

void model_chunk_apply_pof0(u8 *chunk)
{
    u8 *base;
    u8 *end;
    u32 byte;
    u8 *command;
    u32 offset;
    u8 *current;
    u32 *target;
    u8 *section;

    current = chunk + 8;
    base = current;
    section = base + *(u32 *)(chunk + 4);
    command = section + 8;
    end = command + *(u32 *)(section + 4);

    while (end > command) {
        byte = *command;
        switch (byte & 0xC0) {
        case 0x00:
            command++;
            continue;
        case 0x40:
            offset = (byte & ~0xC0) << 2;
            *command = 0;
            command += 1;
            break;
        case 0x80:
            *command = 0;
            offset = (byte & ~0xC0) << 8;
            offset += command[1];
            command[1] = 0;
            offset <<= 2;
            command += 2;
            break;
        case 0xC0:
            *command = 0;
            offset = (byte & ~0xC0) << 24;
            offset += command[1] << 16;
            command[1] = 0;
            offset += command[2] << 8;
            command[2] = 0;
            offset += command[3];
            command[3] = 0;
            offset <<= 2;
            command += 4;
            break;
        }
        target = (u32 *)(current + offset);
        if (*target != 0) {
            *target = (u32)base + *target;
        }
        current = (u8 *)target;
    }
}
