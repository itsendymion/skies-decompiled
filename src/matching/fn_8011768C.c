typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct RouteMenuState {
    u8 pad_00[0x4];
    s32 route_id_04;
    u8 pad_08[0xC];
} RouteMenuState;

typedef struct RouteState {
    u8 pad_000[0x170];
    u16 field_170;
} RouteState;

extern s32 player_footprint_points;
extern RouteMenuState party_route;
extern RouteState *player_actor;

s32 player_action_class(void)
{
    RouteState *state;
    u16 value;
    s32 result;

    if (player_footprint_points == 1 || party_route.route_id_04 >= 500) {
        return 0;
    }
    result = -1;
    state = player_actor;

    if (state != 0) {
        value = state->field_170;
        if ((value >= 1 && value <= 4) ||
            (value >= 0x16 && value <= 0x19)) {
            result = 0;
        } else if (value >= 5 && value <= 9) {
            result = 1;
        } else if (value >= 0xA && value <= 0xE) {
            result = 2;
        } else if (value >= 0xF && value <= 0x14) {
            result = 3;
        } else if (value == 0x15) {
            result = 4;
        }
    }
    return result;
}
