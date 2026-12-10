typedef struct SlotList {
    void** slots;
    int count;
} SlotList;

/* Clears slot `index` of a slot list and decrements its count; negative
 * indices, a null list and empty slots are ignored. */
void slot_list_clear_slot(SlotList* list, int index) {
    void** slots;

    if (index < 0) {
        return;
    }
    if (list == 0) {
        return;
    }

    slots = list->slots;
    if (slots[index] == 0) {
        return;
    }

    slots[index] = 0;
    list->count--;
}
