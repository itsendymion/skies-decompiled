typedef unsigned char u8;

typedef struct SlotList {
    void** slots;
    int count;
} SlotList;

typedef struct Resource Resource;
typedef struct ResourceOwner ResourceOwner;

struct Resource {
    void (*release)(Resource*);
    Resource* next;
    u8 pad8[4];
    ResourceOwner* owner;
    u8 pad10[9];
    u8 status;
};

struct ResourceOwner {
    u8 pad0[4];
    Resource* field_04;
    u8 pad8[4];
    Resource* field_0C;
    u8 pad10[0xB];
    u8 status;
};

extern void arena_free_list0_clone(void* resource);
extern void arena_free_list0(void* block);

/* Same child release loop as slot_list_release_children, but frees the slot list itself
 * instead of resetting its count. */
void slot_list_free(SlotList* list, int count) {
    int i = 0;
    Resource** cursor;

    if (list != 0) {
        cursor = (Resource**)list->slots;
        while (i < count) {
            if (*cursor != 0) {
                (*cursor)->status = 0xFF;
                (*cursor)->release(*cursor);

                /* Previous node is a sibling particle (kind 0xFB): fix its next link;
                 * otherwise it is the parent: fix its first-child link. */
                if ((*cursor)->owner->status == 0xFB) {
                    (*cursor)->owner->field_04 = (*cursor)->next;
                } else {
                    (*cursor)->owner->field_0C = (*cursor)->next;
                }

                if ((*cursor)->next != 0) {
                    (*cursor)->next->owner = (*cursor)->owner;
                }

                arena_free_list0_clone(*cursor);
                *cursor = 0;
            }
            cursor++;
            i++;
        }

        if ((unsigned int)list > 0U) {
            arena_free_list0(list);
        }
    }
}
