typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Node {
    u8 pad0[8];
    void *field_8;
    void *field_C;
    void *field_10;
    u16 field_14;
} Node;

extern int heap_current_index;

extern void *heap_allocate_zeroed(int heap_index, u32 size);
extern void fn_80253074(Node **out);
extern u32 fn_80253318(void *name);

u8 fn_80252F48(Node **out, void *name) {
    if (*out != 0) {
        fn_80253074(out);
    }

    *out = heap_allocate_zeroed(heap_current_index, 0x18);
    if (*out == 0) {
        return 0;
    }

    (*out)->field_C = heap_allocate_zeroed(heap_current_index, fn_80253318(name) + 1);
    if ((*out)->field_C == 0) {
        return 0;
    }

    return 1;
}
