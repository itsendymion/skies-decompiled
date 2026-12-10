typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn800AB834Input {
    u8 pad_00[0x48];
    s32 count_48;
    u8 pad_4C[0x0C];
    s32 value_58;
} Fn800AB834Input;

typedef struct Fn800AB834Mid {
    u8 pad_00[0x10];
    Fn800AB834Input *input_10;
} Fn800AB834Mid;

typedef struct Fn800AB834Owner {
    u8 pad_000[0x178];
    u16 value_178;
    u8 pad_17A[0x1C8 - 0x17A];
    Fn800AB834Mid *mid_1C8;
    u8 pad_1CC[0x204 - 0x1CC];
    s16 value_204;
    u16 value_206;
    u8 pad_208[0x234 - 0x208];
    u16 value_234;
    u16 value_236;
    u16 value_238;
    u8 pad_23A[0x260 - 0x23A];
    void *storage_260;
    void *children_264;
} Fn800AB834Owner;

typedef struct Fn800AB834Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800AB834Owner *owner_24;
} Fn800AB834Object;

typedef struct Fn800AB834Child {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800AB834Owner *owner_24;
} Fn800AB834Child;

extern Fn800AB834Child *slot_list_find_finished(void *children, s32 count);
extern Fn800AB834Child *effect_child_spawn(Fn800AB834Object *self,
                                    void (*callback)(void), u16 value,
                                    Fn800AB834Mid *mid);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern s32 slot_list_insert(void *children, Fn800AB834Child *child, u16 count);
extern void spark_trail_child_task(void);

void spark_trail_child_acquire(Fn800AB834Object *self) {
    Fn800AB834Child *child;
    Fn800AB834Owner *owner;
    s32 count;
    void *storage;

    owner = self->owner_24;
    child = slot_list_find_finished(owner->children_264, owner->value_236);
    if (child != 0) {
        child->state_19 = 6;
    } else {
        count = owner->mid_1C8->input_10->count_48;
        if (count <= 0) {
            count = 1;
        }

        child = effect_child_spawn(self, spark_trail_child_task, owner->value_178,
                            owner->mid_1C8);
        storage = arena_allocate_counted_list0(1, count << 7);
        child->owner_24->storage_260 = storage;
        child->owner_24->value_238 =
            slot_list_insert(owner->children_264, child, owner->value_236);
        child->owner_24->value_206 = count;
    }

    child->owner_24->value_234 = owner->value_234;
    child->owner_24->value_204 = owner->mid_1C8->input_10->value_58;
    if (child->owner_24->value_204 < 0) {
        child->owner_24->value_204 = 0;
    }
}
