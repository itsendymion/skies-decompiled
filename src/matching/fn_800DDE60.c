typedef unsigned char u8;

typedef struct Fn800DDE60Data {
    u8 padding_000[0x104];
    u8 destination_104[0x0C];
    u8 padding_110[0xC8];
    u8 *source_1D8;
} Fn800DDE60Data;

typedef struct Fn800DDE60Object {
    u8 padding_00[0x24];
    Fn800DDE60Data *data_24;
} Fn800DDE60Object;

extern void *memcpy(void *destination, const void *source, unsigned long length);

int object_take_entry_position(Fn800DDE60Object *object) {
    Fn800DDE60Data *data = object->data_24;

    memcpy(data->destination_104, data->source_1D8 + 0x30, 0x0C);
    return 1;
}
