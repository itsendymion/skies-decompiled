typedef struct Node {
    struct Node *next;
    unsigned char pad[8];
    void *payload;
} Node;
extern Node *lbl_80347C7C;
extern Node *lbl_80347C78;
extern void fn_80267684(void *);
void fn_80267934(void)
{
    Node *node;
    node = lbl_80347C7C;
    while (node != 0) {
        fn_80267684(node->payload);
        node = node->next;
    }
    node = lbl_80347C78;
    while (node != 0) {
        fn_80267684(node->payload);
        node = node->next;
    }
}
