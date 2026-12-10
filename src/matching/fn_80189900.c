typedef signed char s8;
typedef unsigned char u8;

typedef struct Descriptor {
    u8 byte_00;
    s8 byte_01;
    s8 byte_02;
    s8 byte_03;
} Descriptor;

extern void command_list_entry_fill(Descriptor* descriptor, void* work, s8 byte_02,
                        int byte_01, u8 byte_00, int variant);

void command_list_entry_init(Descriptor* descriptor, s8 byte_02, s8 byte_01, s8 byte_00,
                 s8 variant)
{
    unsigned char work[0x80];

    descriptor->byte_00 = byte_00;
    descriptor->byte_02 = byte_02;
    descriptor->byte_01 = byte_01;

    if (byte_01 == -1) {
        descriptor->byte_03 = 0;
    } else {
        command_list_entry_fill(descriptor, work, byte_02, byte_01, descriptor->byte_00,
                    variant);
    }
}
