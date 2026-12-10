extern void fn_802393A4(void* first, void* second, void* third);

void vector_add_in_place(void* first, void* second) {
    fn_802393A4(first, second, first);
}
