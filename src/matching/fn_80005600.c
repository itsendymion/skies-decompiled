typedef signed int s32;
typedef unsigned int u32;

typedef struct HeapCheckCell {
    struct HeapCheckCell* prev;
    struct HeapCheckCell* next;
    u32 size;
} HeapCheckCell;

typedef struct HeapCheckHeap {
    s32 size;
    HeapCheckCell* free;
    HeapCheckCell* allocated;
} HeapCheckHeap;

extern HeapCheckHeap* heap_descriptors;
extern s32 heap_descriptor_count;
extern u32 heap_arena_start_retail;
extern u32 heap_arena_end_retail;
extern char heap_check_messages[];
extern void OSReport(const char*, ...);

s32 heap_check(s32 heap) {
    HeapCheckHeap* handle;
    HeapCheckCell* cell;
    char* error = heap_check_messages;
    s32 total = 0;
    s32 payload = 0;

    if (heap_descriptors == 0) {
        OSReport(error + 0x80, 0x479);
        return -1;
    }

    if ((heap < 0) || (heap >= heap_descriptor_count)) {
        OSReport(error + 0xA4, 0x47A);
        return -1;
    }

    handle = &heap_descriptors[heap];
    if (handle->size < 0) {
        OSReport(error + 0xDC, 0x47D);
        return -1;
    }

    if ((handle->allocated != 0) && (handle->allocated->prev != 0)) {
        OSReport(error + 0x104, 0x47F);
        return -1;
    }

    for (cell = handle->allocated; cell != 0; cell = cell->next) {
        if ((heap_arena_start_retail > (u32)cell) || ((u32)cell >= heap_arena_end_retail)) {
            OSReport(error + 0x154, 0x482);
            return -1;
        }
        if (((u32)cell & 0x1F) != 0) {
            OSReport(error + 0x194, 0x483);
            return -1;
        }
        if ((cell->next != 0) && (cell->next->prev != cell)) {
            OSReport(error + 0x1CC, 0x484);
            return -1;
        }
        if (cell->size < 0x40) {
            OSReport(error + 0x218, 0x485);
            return -1;
        }
        if ((cell->size & 0x1F) != 0) {
            OSReport(error + 0x24C, 0x486);
            return -1;
        }
        total += cell->size;
        if ((total <= 0) || (total > handle->size)) {
            OSReport(error + 0x28C, 0x489);
            return -1;
        }
    }

    if ((handle->free != 0) && (handle->free->prev != 0)) {
        OSReport(error + 0x2C8, 0x491);
        return -1;
    }

    for (cell = handle->free; cell != 0; cell = cell->next) {
        if ((heap_arena_start_retail > (u32)cell) || ((u32)cell >= heap_arena_end_retail)) {
            OSReport(error + 0x154, 0x494);
            return -1;
        }
        if (((u32)cell & 0x1F) != 0) {
            OSReport(error + 0x194, 0x495);
            return -1;
        }
        if ((cell->next != 0) && (cell->next->prev != cell)) {
            OSReport(error + 0x1CC, 0x496);
            return -1;
        }
        if (cell->size < 0x40) {
            OSReport(error + 0x218, 0x497);
            return -1;
        }
        if ((cell->size & 0x1F) != 0) {
            OSReport(error + 0x24C, 0x498);
            return -1;
        }
        if ((cell->next != 0) && ((u32)cell + cell->size >= (u32)cell->next)) {
            OSReport(error + 0x310, 0x499);
            return -1;
        }
        total += cell->size;
        payload += cell->size - 0x20;
        if ((total <= 0) || (total > handle->size)) {
            OSReport(error + 0x28C, 0x49D);
            return -1;
        }
    }

    if (total != handle->size) {
        OSReport(error + 0x370, 0x4A4);
        return -1;
    }

    return payload;
}
