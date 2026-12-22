typedef struct OutputRecord {
    unsigned char active;
    signed char index;
    unsigned char value;
    unsigned char pad;
    float amount;
    void* descriptor;
} OutputRecord;

extern unsigned char item_stat_rows[][0x2C];

/*
 * Initialises a 0xC-byte menu output record: three bytes, a float and
 * the descriptor row &item_stat_rows[index] (0x2C-byte rows).
 */
void menu_output_record_init(OutputRecord* output, unsigned char value, signed char index,
                 unsigned char active, float amount) {
    output->active = active;
    output->index = index;
    output->value = value;
    output->amount = amount;
    output->descriptor = item_stat_rows[index];
}
