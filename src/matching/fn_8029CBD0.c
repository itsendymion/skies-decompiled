extern int primitive_preset_current;
extern int loaded_position_matrix;
extern int primitive_preset_enabled;

extern void fn_8024D294(int group, int item, int enabled, int kind, int value);

void render_reset_vertex_formats(void) {
    primitive_preset_current = -1;
    loaded_position_matrix = -1;
    primitive_preset_enabled = -1;

    fn_8024D294(0, 9, 1, 4, 0);
    fn_8024D294(0, 10, 0, 4, 0);
    fn_8024D294(0, 11, 1, 5, 0);
    fn_8024D294(0, 12, 1, 5, 0);
    fn_8024D294(0, 13, 1, 4, 0);
    fn_8024D294(0, 14, 1, 4, 0);

    fn_8024D294(2, 9, 1, 4, 0);
    fn_8024D294(2, 10, 0, 4, 0);
    fn_8024D294(2, 11, 1, 5, 0);
    fn_8024D294(2, 12, 1, 5, 0);
    fn_8024D294(2, 13, 1, 3, 8);

    fn_8024D294(3, 9, 1, 4, 0);
    fn_8024D294(3, 10, 0, 4, 0);
    fn_8024D294(3, 11, 1, 5, 0);
    fn_8024D294(3, 12, 1, 5, 0);
    fn_8024D294(3, 13, 1, 3, 10);

    fn_8024D294(4, 9, 1, 4, 0);
    fn_8024D294(4, 10, 0, 4, 0);
    fn_8024D294(4, 13, 1, 3, 8);
    fn_8024D294(4, 14, 1, 3, 8);
    fn_8024D294(4, 15, 1, 3, 8);

    fn_8024D294(5, 9, 1, 4, 0);
    fn_8024D294(5, 10, 0, 4, 0);
    fn_8024D294(5, 13, 1, 3, 10);
    fn_8024D294(5, 14, 1, 3, 8);
    fn_8024D294(5, 15, 1, 3, 8);
}
