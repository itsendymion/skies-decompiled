typedef int s32;
typedef unsigned char u8;

typedef struct RouteState {
    s32 field_00;
    s32 route_id_04;
    u8 pad_08[0xC];
} RouteState;

extern RouteState party_route;

int ship_route_id_is_500_or_more(void) {
    return party_route.route_id_04 >= 500;
}
