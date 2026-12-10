typedef unsigned char u8;

typedef struct Owner Owner;
typedef struct Inner Inner;

extern void collision_list_unlink(void *);
extern void arena_free_list0(void *);
extern void task_flag_finished_set(Owner *);

static inline Inner *OwnerInner(Owner *owner)
{
    return *(Inner **)((u8 *)owner + 0x24);
}

static inline void *InnerHandle(Inner *inner)
{
    return *(void **)((u8 *)inner + 0x1BC);
}

static inline void SetInnerHandle(Inner *inner, void *handle)
{
    *(void **)((u8 *)inner + 0x1BC) = handle;
}

void field_object_release_model(Owner *owner)
{
    void *handle = InnerHandle(OwnerInner(owner));

    if (handle != 0) {
        collision_list_unlink(handle);
        arena_free_list0(InnerHandle(OwnerInner(owner)));
        SetInnerHandle(OwnerInner(owner), 0);
    }

    task_flag_finished_set(owner);
}
