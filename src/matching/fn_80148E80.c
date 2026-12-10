typedef struct LinkOwner {
    char pad0[0x4];
    void *head;
    void *pad8;
    void *tail;
} LinkOwner;

typedef struct LinkNode {
    char pad0[0x8];
    LinkOwner *owner;
    void *padC;
    struct LinkNode *prev;
    struct LinkNode *next;
} LinkNode;

/*
 * Unlinks a node (owner +8, prev +0x10, next +0x14) from its owner's list.
 * Owner +4 tracks the node with no next, +0x0C the node with no prev.
 */
void ship_node_unlink(LinkNode *node) {
    LinkNode *prev = node->prev;
    LinkOwner *owner = node->owner;
    LinkNode *next = node->next;

    if (next != 0) {
        next->prev = prev;
    } else if (owner != 0) {
        /* no next: prev becomes the owner's last node */
        owner->head = prev;
    }

    if (prev != 0) {
        prev->next = next;
    }

    if (owner != 0 && prev == 0) {
        /* no prev: next becomes the owner's first node */
        owner->tail = next;
    }

    node->owner = 0;
    node->prev = 0;
    node->next = 0;
}
