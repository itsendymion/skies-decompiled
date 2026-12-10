typedef unsigned char u8;
typedef float f32;

typedef struct Fn8009E578Node Fn8009E578Node;
typedef void (*Fn8009E578Callback)(Fn8009E578Node *);

extern const f32 lbl_80348D70;

extern void task_queue_by_priority(Fn8009E578Node *node);
extern void arena_free_list0_clone(void *allocation);

static inline Fn8009E578Callback *callback_slot(Fn8009E578Node *node) {
    return (Fn8009E578Callback *)node;
}

static inline Fn8009E578Node **next_slot(Fn8009E578Node *node) {
    return (Fn8009E578Node **)((u8 *)node + 0x04);
}

static inline void **owner_slot(Fn8009E578Node *node) {
    return (void **)((u8 *)node + 0x0C);
}

static inline f32 *remaining_value(Fn8009E578Node *node) {
    return (f32 *)((u8 *)node + 0x20);
}

void effect_particles_run(Fn8009E578Node *first) {
    Fn8009E578Node *node = first;

    while (node != 0) {
        Fn8009E578Callback callback = *callback_slot(node);
        Fn8009E578Node *removed = node;

        if (callback != 0) {
            if (*remaining_value(node) < lbl_80348D70) {
                task_queue_by_priority(node);
            } else {
                callback(node);
            }
        }

        node = *next_slot(node);
        if (*callback_slot(removed) == 0) {
            void *owner = *owner_slot(removed);

            if (*((u8 *)owner + 0x1B) == 0xFB) {
                *(Fn8009E578Node **)((u8 *)owner + 0x04) = node;
            } else {
                *(Fn8009E578Node **)((u8 *)owner + 0x0C) = node;
            }

            if (node != 0) {
                *owner_slot(node) = *owner_slot(removed);
            }
            arena_free_list0_clone(removed);
        }
    }
}
