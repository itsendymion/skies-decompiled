typedef unsigned int u32;

extern int texture_heap;
extern void *heap_allocate_zeroed(int heap_index, u32 size);

int render_texture_allocate_image(void *arg0, u32 size, void **out) {
    int result;

    *out = heap_allocate_zeroed(texture_heap, size);
    result = 3;
    if (*out != 0) {
        result = 0;
    }
    return result;
}
