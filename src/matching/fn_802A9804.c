void shape_morph_model_blended(void *object, unsigned int *output);
void shape_select_record(int value);
void shape_step_past_node(void);

void shape_morph_and_step_blended(void *object, unsigned int *output) {
    shape_morph_model_blended(object, output);
    shape_select_record(1);
    shape_step_past_node();
    shape_select_record(0);
    shape_step_past_node();
}
