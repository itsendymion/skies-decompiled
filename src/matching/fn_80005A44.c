extern int heap_current_index;

/* Sets the current heap index and returns the previous one
   (cf. Dolphin OSSetCurrentHeap). */
int heap_set_current(int heap_index) {
    int old = heap_current_index;
    heap_current_index = heap_index;
    return old;
}
