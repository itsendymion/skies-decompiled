typedef unsigned int u32;

typedef struct Link802531B0 {
    void *next;
    void *prev;
} Link802531B0;

typedef struct List802531B0 {
    u32 link_offset;
    void *tail;
    void *head;
} List802531B0;

void fn_802531B0(List802531B0 *list, void *prev, void *item) {
    void *tail = list->tail;
    u32 offset = list->link_offset;
    Link802531B0 *item_link = (Link802531B0 *)((char *)item + offset);

    if (tail != 0) {
        if (prev == 0) {
            ((Link802531B0 *)((char *)list->head + offset))->prev = item;
            item_link->next = list->head;
            item_link->prev = 0;
            list->head = item;
            return;
        }

        {
            Link802531B0 *prev_link = (Link802531B0 *)((char *)prev + offset);

            if (prev == tail) {
                list->tail = item;
                item_link->prev = prev;
                prev_link->next = item;
                return;
            } else {
                Link802531B0 *next_link = (Link802531B0 *)((char *)prev_link->next + offset);

                item_link->prev = prev;
                item_link->next = prev_link->next;
                prev_link->next = item;
                next_link->prev = item;
                return;
            }
        }
    }

    list->head = item;
    list->tail = item;
    item_link->next = 0;
    item_link->prev = 0;
}
