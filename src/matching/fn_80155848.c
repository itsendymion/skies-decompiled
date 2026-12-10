typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Fn80155848Entry {
    s32 active;
    s32 firstValue;
    s32 secondValue;
    s32 thirdValue;
    s32 thirdIndex;
} Fn80155848Entry;

extern Fn80155848Entry *ship_associations;

extern void ship_scene_bind_camera_path_ships(u32 first, s32 second);
extern void ship_link_to_route(u16 first, s32 second);

void ship_association_reapply(s32 index)
{
    Fn80155848Entry *entry = &ship_associations[index];

    if (entry->active != 0) {
        ship_link_to_route(0, entry->firstValue);
        ship_link_to_route((u16)entry->thirdIndex, entry->secondValue);
        ship_scene_bind_camera_path_ships(0x7FFFFFFF, entry->thirdValue);
    }
}
