typedef unsigned char u8;
typedef signed char s8;
extern void *field_menu_root;
extern void *lbl_80347154;
extern void moonberry_screen_slide_count_records(s8 unused, s8 selector);
extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern int menu_input_fires(void *, int);
void moonberry_screen_step_count_slide(s8 mode)
{
    u8 *state = **(u8 ***)((u8 *)field_menu_root + 0x24);
    switch (*(int *)(state + 0x70)) {
    case 0:
        moonberry_screen_slide_count_records((s8)*(int *)(state + 0x44), mode);
        (*(int *)(state + 0x70))++;
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            (*(int *)(state + 0x70))++;
        } else if (menu_input_fires(lbl_80347154, 17) || menu_input_fires(lbl_80347154, 16)) {
            field_menu_release_node_boxes();
            (*(int *)(state + 0x70))++;
        }
        break;
    case 2:
        *(int *)(state + 0x70) = 0;
        switch ((s8)mode) {
        case 0: *(int *)(state + 0x6C) = 5; break;
        case 1: *(int *)(state + 0x6C) = 2; break;
        }
        break;
    }
}
