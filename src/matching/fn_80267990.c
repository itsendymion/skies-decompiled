typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Node { struct Node *next; unsigned char pad[6]; u16 key; void *payload; } Node;
extern Node *lbl_80347C7C;
extern Node *lbl_80347C78;
extern void fn_80267684(void *);
void fn_80267990(u32 value)
{
    {
        u16 key = value;
        Node *node = lbl_80347C7C;
        while (node != 0) {
            if (node->key == key) fn_80267684(node->payload);
            node = node->next;
        }
    }
    {
        Node *node = lbl_80347C78;
        u16 key = value;
        while (node != 0) {
            if (node->key == key) fn_80267684(node->payload);
            node = node->next;
        }
    }
}
