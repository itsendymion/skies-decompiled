typedef struct EmitterFreeTwoListsResource {
    char nested_00[1];
} EmitterFreeTwoListsResource;

typedef struct EmitterFreeTwoListsOwner {
    char pad_000[0x25C];
    EmitterFreeTwoListsResource *first_25C;
    EmitterFreeTwoListsResource *second_260;
} EmitterFreeTwoListsOwner;

extern void arena_free_list0(void *resource);

void emitter_free_two_lists(EmitterFreeTwoListsOwner *owner) {
    EmitterFreeTwoListsResource *first = owner->first_25C;
    EmitterFreeTwoListsResource *second = owner->second_260;

    if (first != 0 && first->nested_00 != 0) {
        arena_free_list0(first->nested_00);
    }
    if (second != 0 && second->nested_00 != 0) {
        arena_free_list0(second->nested_00);
    }
}
