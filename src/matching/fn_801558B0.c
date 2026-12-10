typedef signed int s32;

typedef struct Fn801558B0Input {
    s32 index;
    s32 words[4];
} Fn801558B0Input;

typedef struct Fn801558B0Entry {
    s32 active;
    s32 words[4];
} Fn801558B0Entry;

extern Fn801558B0Entry *ship_associations;

/* Script consumer (script_op_ship_association): stores four words into association record
 * input->index (unchecked, 32 records) and marks it active. */
void ship_script_store_association(Fn801558B0Input *input) {
    Fn801558B0Entry *entry = &ship_associations[input->index];

    entry->words[0] = input->words[0];
    entry->words[1] = input->words[1];
    entry->words[2] = input->words[2];
    entry->words[3] = input->words[3];
    entry->active = 1;
}
