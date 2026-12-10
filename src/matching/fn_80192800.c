extern void* lbl_80347114;
extern void task_release(void* object);

/* Releases the menu system root task lbl_80347114 and clears it. */
void field_menu_release_root_task(void) {
    task_release(lbl_80347114);
    lbl_80347114 = 0;
}
