typedef struct {
    void *value_0;
    void *table_4;
    int field_8;
} SequencePanelInitHeaderObject;

extern unsigned char lbl_8030741C[];

void sequence_panel_init_header(SequencePanelInitHeaderObject *object, void *value) {
    object->value_0 = value;
    object->table_4 = lbl_8030741C + 8;
    object->field_8 = 0;
}
