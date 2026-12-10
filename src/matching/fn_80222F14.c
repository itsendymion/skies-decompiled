typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef s32 (*NodeCallback80222F14)(void *self, void *other);

extern s32 collision_lists_touch(void *source, void *candidate);

static inline NodeCallback80222F14 GetCallback(void *node)
{
    return *(NodeCallback80222F14 *)((u8 *)node + 0x00);
}

static inline s16 *GetStatus(void *node)
{
    return (s16 *)((u8 *)node + 0x14);
}

static inline void *GetNext(void *node)
{
    return *(void **)((u8 *)node + 0x30);
}

void *collision_list_notify_next(void *source, void *after)
{
    void *candidate = GetNext(after);

    while (candidate != 0) {
        if (candidate != source && *GetStatus(candidate) >= 0 &&
            collision_lists_touch(source, candidate) == 1) {
            NodeCallback80222F14 callback = GetCallback(source);

            if (callback != 0) {
                if (callback(source, candidate) != 0) {
                    *GetStatus(source) |= 0x4000;
                }
            } else {
                *GetStatus(source) |= 0x4000;
            }

            callback = GetCallback(candidate);
            if (callback != 0) {
                if (callback(candidate, source) != 0) {
                    *GetStatus(candidate) |= 0x4000;
                }
            } else {
                *GetStatus(candidate) |= 0x4000;
            }
            return candidate;
        }
        candidate = GetNext(candidate);
    }
    return 0;
}
