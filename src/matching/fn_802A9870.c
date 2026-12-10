typedef struct RenderRecord {
    void *word0;
    void *word4;
    float value8;
    float valueC;
} RenderRecord;

extern float shape_motion_link_blend;

void shape_select_record(int value);
void shape_setup_record(void *record, float value);

void shape_setup_linked_records(RenderRecord *record, float value) {
    shape_select_record(1);
    shape_setup_record(record->word4, record->valueC);
    shape_select_record(0);
    shape_setup_record(record->word0, record->value8);
    shape_motion_link_blend = value;
}
