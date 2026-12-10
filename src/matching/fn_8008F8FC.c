typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RouteObject RouteObject;
typedef struct RouteObjectGroup RouteObjectGroup;
typedef struct RouteModelList RouteModelList;

struct RouteObject {
    u8 pad_000[0x1C8];
    RouteObjectGroup* group_1C8;
    u8 pad_1CC[4];
    RouteObject* next_1D0;
};

struct RouteObjectGroup {
    u8 pad_00[0x1C];
    RouteModelList* list_1C;
};

struct RouteModelList {
    s32 count_00;
    u32 entries_04[1];
};

/* Returns the first nonzero word at `index` in the +0x1C lists along the
   route chain (next at +0x1D0), or 0. */
u32 route_chain_list_word(RouteObject* route, s32 index) {
    RouteModelList* list;
    u32 value;

    list = route->group_1C8->list_1C;
    if (list->count_00 > index) {
        value = list->entries_04[index];
    } else {
        value = 0;
    }

    if (value != 0) {
        return value;
    }

    route = route->next_1D0;
    while (route != 0) {
        list = route->group_1C8->list_1C;
        if (list->count_00 > index) {
            list = (RouteModelList*)((u8*)list + (index * 4));
            value = list->entries_04[0];
        } else {
            value = 0;
        }

        if (value != 0) {
            return value;
        }
        route = route->next_1D0;
    }

    return 0;
}
