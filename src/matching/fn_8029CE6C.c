extern int alpha_compare_0;
extern int alpha_compare_1;
extern int alpha_compare_0_no_alpha;
extern int alpha_compare_1_no_alpha;
extern unsigned char alpha_ref_0;
extern int alpha_compare_op;
extern unsigned char alpha_ref_1;
extern unsigned char alpha_ref_0_no_alpha;
extern int alpha_compare_op_no_alpha;
extern unsigned char alpha_ref_1_no_alpha;

void material_set_draw_parameters(int a, unsigned char b, int c, int d, unsigned char e, int slot) {
    if (slot != 0) {
        alpha_compare_0 = a;
        alpha_ref_0 = b;
        alpha_compare_op = c;
        alpha_compare_1 = d;
        alpha_ref_1 = e;
        return;
    }

    alpha_compare_0_no_alpha = a;
    alpha_ref_0_no_alpha = b;
    alpha_compare_op_no_alpha = c;
    alpha_compare_1_no_alpha = d;
    alpha_ref_1_no_alpha = e;
}
