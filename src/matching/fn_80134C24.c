typedef signed short s16;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipDescriptorInitDestination {
    u8 text[0x11];
    s16 status;
    s8 result_a;
    s8 result_b;
    s16 value_a;
    s16 value_b;
    s16 value_c;
    s16 value_d;
    u8 value_e;
    u8 value_f;
    u8 value_g;
} ShipDescriptorInitDestination;

typedef struct ShipDescriptorInitSource {
    s16 value_a;
    s16 value_b;
    s16 value_c;
    s16 value_d;
    s16 value_e;
} ShipDescriptorInitSource;

extern void *memset(void *destination, int value, u32 size);
extern u8 *fn_8025F0DC(u8 *destination, const u8 *source, u32 size);

void ship_descriptor_init(ShipDescriptorInitDestination *destination,
                 const ShipDescriptorInitSource *source,
                 const u8 *text)
{
    if (destination == 0) {
        return;
    }

    if (source == 0) {
        if (destination != 0) {
            memset(destination, 0, 0x11);
            destination->status = -1;
            destination->result_a = -1;
            destination->result_b = -1;
            destination->value_a = 0;
            destination->value_b = 0;
            destination->value_c = 0;
            destination->value_d = 0;
            destination->value_e = 0;
            destination->value_f = 0;
            destination->value_g = 0;
        }
        return;
    }

    if (text == 0) {
        memset(destination, 0, 0x11);
    } else {
        fn_8025F0DC(destination->text, text, 0x10);
        destination->text[0x10] = 0;
    }

    destination->status = -1;
    destination->result_a = source->value_a;
    destination->result_b = source->value_e;
    destination->value_a = source->value_b;
    destination->value_b = 0;
    destination->value_c = source->value_d;
    destination->value_d = 0;
    destination->value_e = source->value_c;
    destination->value_f = 0;
    destination->value_g = 0;
}
