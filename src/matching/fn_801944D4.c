extern char menu_page_records[];
extern char field_menu_format_list_selection_format1[];
extern char field_menu_format_list_selection_format2[];

extern int fn_8025CB24(int, char *, ...);

/*
 * Formats the mode's model file name into buffer arg0 with sprintf:
 * mode 0 "ts0007%02d.mld", mode 1 "hakken%02d.mld". Other modes write
 * nothing and return arg0.
 */
int field_menu_format_model_name(int arg0, int arg1) {
    int state = *(int *)(menu_page_records + 0x70c);

    switch (state) {
    case 0:
        return (signed char)fn_8025CB24(arg0, field_menu_format_list_selection_format1, arg1);
    case 1:
        return (signed char)fn_8025CB24(arg0, field_menu_format_list_selection_format2, arg1);
    default:
        return arg0;
    }
}
