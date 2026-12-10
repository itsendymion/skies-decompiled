typedef struct Fn800BF7ACResource {
    char nested_00[1];
} Fn800BF7ACResource;

typedef struct Fn800BF7ACOwner {
    char pad_000[0x25C];
    Fn800BF7ACResource *first_25C;
    Fn800BF7ACResource *second_260;
} Fn800BF7ACOwner;

extern void arena_free_list0(void *resource);

void emitter_free_two_lists(Fn800BF7ACOwner *owner) {
    Fn800BF7ACResource *first = owner->first_25C;
    Fn800BF7ACResource *second = owner->second_260;

    if (first != 0 && first->nested_00 != 0) {
        arena_free_list0(first->nested_00);
    }
    if (second != 0 && second->nested_00 != 0) {
        arena_free_list0(second->nested_00);
    }
}
