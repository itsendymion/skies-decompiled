typedef signed int s32;

typedef struct HeapCell {
    struct HeapCell *previous;
    struct HeapCell *next;
    s32 size;
} HeapCell;

typedef struct HeapDescriptor {
    s32 size;
    HeapCell *free;
    HeapCell *allocated;
} HeapDescriptor;

extern HeapDescriptor *heap_descriptors;

extern HeapCell *heap_insert_free_cell(HeapCell *list, HeapCell *cell);

static inline HeapCell *ExtractCell(HeapCell *list, HeapCell *cell)
{
    if (cell->next != 0) {
        cell->next->previous = cell->previous;
    }
    if (cell->previous == 0) {
        return cell->next;
    }
    cell->previous->next = cell->next;
    return list;
}

void heap_free(s32 heapIndex, void *allocation)
{
    HeapDescriptor *heap;
    HeapCell *cell;

    cell = (HeapCell *)((char *)allocation - 0x20);
    heap = &heap_descriptors[heapIndex];

    heap->allocated = ExtractCell(heap->allocated, cell);
    heap->free = heap_insert_free_cell(heap->free, cell);
}
