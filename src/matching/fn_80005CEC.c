typedef signed int s32;

typedef struct HeapCell {
    struct HeapCell *previous;
    struct HeapCell *next;
    s32 size;
} HeapCell;

HeapCell *heap_insert_free_cell(HeapCell *list, HeapCell *cell)
{
    HeapCell *previous;
    HeapCell *next;

    for (next = list, previous = 0; next != 0;
         previous = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }

    cell->next = next;
    cell->previous = previous;
    if (next != 0) {
        next->previous = cell;
        if ((char *)cell + cell->size == (char *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != 0) {
                next->previous = cell;
            }
        }
    }

    if (previous != 0) {
        previous->next = cell;
        if ((char *)previous + previous->size == (char *)cell) {
            previous->size += cell->size;
            previous->next = next;
            if (next != 0) {
                next->previous = previous;
            }
        }
        return list;
    }

    return cell;
}
