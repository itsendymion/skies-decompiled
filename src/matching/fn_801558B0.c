typedef signed int s32;

typedef struct ShipScriptStoreAssociationInput {
    s32 index;
    s32 words[4];
} ShipScriptStoreAssociationInput;

typedef struct ShipScriptStoreAssociationEntry {
    s32 active;
    s32 words[4];
} ShipScriptStoreAssociationEntry;

extern ShipScriptStoreAssociationEntry *ship_associations;

/* Script consumer (script_op_ship_association): stores four words into association record
 * input->index (unchecked, 32 records) and marks it active. */
void ship_script_store_association(ShipScriptStoreAssociationInput *input) {
    ShipScriptStoreAssociationEntry *entry = &ship_associations[input->index];

    entry->words[0] = input->words[0];
    entry->words[1] = input->words[1];
    entry->words[2] = input->words[2];
    entry->words[3] = input->words[3];
    entry->active = 1;
}
