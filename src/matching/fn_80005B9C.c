typedef signed int s32;
typedef unsigned int u32;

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

extern u32 heap_best_fit;
extern HeapDescriptor *heap_descriptors;

static inline HeapCell *AddCellToFront(HeapCell *list, HeapCell *cell)
{
    cell->next = list;
    cell->previous = 0;
    if (list != 0) {
        list->previous = cell;
    }
    return cell;
}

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

void *heap_allocate(s32 heapIndex, u32 size)
{
    HeapDescriptor *heap;
    HeapCell *cell;
    HeapCell *newCell;
    s32 leftoverSize;

    heap = &heap_descriptors[heapIndex];
    size = (size + 0x3F) & ~0x1F;

    if (heap_best_fit != 0) {
        HeapCell *bestCell = 0;
        s32 bestLeftover = 0x7FFFFFFF;

        for (cell = heap->free; cell != 0; cell = cell->next) {
            if ((s32)size <= cell->size) {
                leftoverSize = cell->size - size;
                if (bestLeftover > leftoverSize) {
                    bestLeftover = leftoverSize;
                    bestCell = cell;
                }
            }
        }
        cell = bestCell;
    } else {
        for (cell = heap->free; cell != 0; cell = cell->next) {
            if ((s32)size <= cell->size) {
                break;
            }
        }
    }

    if (cell == 0) {
        return 0;
    }

    leftoverSize = cell->size - size;
    if ((u32)leftoverSize < 0x60) {
        heap->free = ExtractCell(heap->free, cell);
    } else {
        cell->size = size;
        newCell = (HeapCell *)((char *)cell + size);
        newCell->size = leftoverSize;
        newCell->previous = cell->previous;
        newCell->next = cell->next;
        if (newCell->next != 0) {
            newCell->next->previous = newCell;
        }
        if (newCell->previous != 0) {
            newCell->previous->next = newCell;
        } else {
            heap->free = newCell;
        }
    }

    heap->allocated = AddCellToFront(heap->allocated, cell);
    return (char *)cell + 0x20;
}
