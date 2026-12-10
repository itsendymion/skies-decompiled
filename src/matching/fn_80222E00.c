typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef s32 (*NodeCallback80222E00)(void *self, void *other);

static inline NodeCallback80222E00 GetCallback(void *node)
{
    return *(NodeCallback80222E00 *)((u8 *)node + 0x00);
}

static inline u16 GetMask(void *node)
{
    return *(u16 *)((u8 *)node + 0x10);
}

static inline s16 *GetStatus(void *node)
{
    return (s16 *)((u8 *)node + 0x14);
}

static inline void *GetNext(void *node)
{
    return *(void **)((u8 *)node + 0x30);
}

extern void *collision_volume_list;
extern s32 collision_lists_touch(void *source, void *candidate);

void *collision_list_find_touching(u16 mask, void *source)
{
    void *candidate = collision_volume_list;

    while (candidate != 0) {
        if (candidate != source && *GetStatus(candidate) >= 0 &&
            mask == (mask & GetMask(candidate)) &&
            collision_lists_touch(source, candidate) == 1) {
            NodeCallback80222E00 callback = GetCallback(source);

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
