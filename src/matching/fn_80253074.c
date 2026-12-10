typedef unsigned char u8;
typedef unsigned short u16;

typedef void (*NodeCallback)(void *arg);

typedef struct Node {
    void *field_0;
    struct Node *next;
    NodeCallback callback;
    void *field_C;
    void *field_10;
    u16 field_14;
} Node;

extern int heap_current_index;

extern void heap_free(int heap_index, void *ptr);

void fn_80253074(Node **out) {
    Node *node = *out;

    if (node != 0) {
        if (node->callback != 0) {
            node->callback(&node->field_10);
        }

        heap_free(heap_current_index, (*out)->field_C);
        heap_free(heap_current_index, *out);
        *out = 0;
    }
}
