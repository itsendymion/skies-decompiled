typedef signed int s32;
typedef unsigned int u32;

typedef struct RouteObjectRefreshChainWordOwner {
    unsigned char pad000[0xEC];
    u32 currentEC;
    unsigned char pad0F0[4];
    u32 previousF4;
} RouteObjectRefreshChainWordOwner;

extern u32 route_chain_list_word(RouteObjectRefreshChainWordOwner *owner, s32 index);

void route_object_refresh_chain_word(s32 index, RouteObjectRefreshChainWordOwner *owner) {
    u32 current = route_chain_list_word(owner, index);

    if (current != owner->currentEC) {
        owner->previousF4 = owner->currentEC;
        owner->currentEC = current;
    }
}
