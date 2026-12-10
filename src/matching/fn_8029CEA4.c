extern void *z_compare_before_texture_no_alpha;
extern void *z_compare_before_texture;

void material_set_pointer(void *value, int flag) {
    if (flag != 0) {
        z_compare_before_texture = value;
    }

    if (flag != 0) {
        return;
    }

    z_compare_before_texture_no_alpha = value;
}
