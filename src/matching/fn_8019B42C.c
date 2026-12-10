typedef struct {
    void *value_0;
    void *table_4;
    int field_8;
} Fn8019B42CObject;

extern unsigned char lbl_8030741C[];

void sequence_panel_init_header(Fn8019B42CObject *object, void *value) {
    object->value_0 = value;
    object->table_4 = lbl_8030741C + 8;
    object->field_8 = 0;
}
