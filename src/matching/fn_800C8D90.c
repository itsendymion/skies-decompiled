typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    s8 route_letter_08;
    u8 pad_09[0xB];
} RouteWarpMenuState;

extern RouteWarpMenuState party_route;

s32 stage_is_open_sky(void)
{
    if (party_route.route_id_04 == 0x63 ||
        (party_route.route_id_04 == 0x7A &&
         party_route.route_letter_08 == 'a') ||
        (party_route.route_id_04 == 0x7D &&
         party_route.route_letter_08 == 'a') ||
        (party_route.route_id_04 == 0x7D &&
         party_route.route_letter_08 == 'b') ||
        (party_route.route_id_04 == 0x7D &&
         party_route.route_letter_08 == 'd') ||
        (party_route.route_id_04 == 0x7F &&
         (party_route.route_letter_08 == 'a' ||
          party_route.route_letter_08 == 'b'))) {
        return 1;
    }

    return 0;
}
