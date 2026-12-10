void shape_select_record(int value);
void shape_step_past_node(void);

void shape_step_both_past_node(void) {
    shape_select_record(1);
    shape_step_past_node();
    shape_select_record(0);
    shape_step_past_node();
}
