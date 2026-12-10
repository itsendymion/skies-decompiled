typedef unsigned short u16;

void ship_record_set_value_48(char *records, int index, u16 value) {
    records += index * 0xA8;
    *(u16 *)(records + 0x48) = value;
    *(u16 *)(records + 0x4A) = 0;
}
