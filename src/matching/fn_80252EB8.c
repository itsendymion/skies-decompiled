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

extern u8 fn_80252F48(Node **out, void *name);
extern void fn_802532AC(void *dst, void *src);
extern void fn_802531B0(void *list, u32 mode, Node *node);

Node *fn_80252EB8(void *arg0, void *arg1, void *arg2, void *arg3) {
    Node *node = 0;

    if (!fn_80252F48(&node, arg1)) {
        return 0;
    }

    fn_802532AC(node->field_C, arg1);
    node->field_10 = arg2;
    node->field_8 = arg3;
    node->field_14 = 0;
    fn_802531B0((u8 *)arg0 + 4, 0, node);
    return node;
}
