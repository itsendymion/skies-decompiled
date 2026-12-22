typedef signed char s8;
typedef signed int s32;

typedef struct StageClassFromTableRouteState {
    s32 previous_route_id_00;
    s32 route_id_04;
    s8 route_letter_08;
    s8 pad_09[0xB];
} StageClassFromTableRouteState;

typedef struct StageClassFromTableRoutePair {
    s32 route_id;
    s8 route_letter;
    s8 pad_05[3];
} StageClassFromTableRoutePair;

extern StageClassFromTableRouteState party_route;
extern StageClassFromTableRoutePair follower_excluded_route;
extern StageClassFromTableRoutePair follower_stages[];
extern s32 follower_stage_class;

void stage_class_from_table(void) {
    StageClassFromTableRouteState *state;
    StageClassFromTableRoutePair *reference;
    s32 route_id;
    s8 route_letter;
    s32 signed_route_letter;
    s32 i;

    state = &party_route;
    reference = &follower_excluded_route;
    route_id = state->route_id_04;
    route_letter = state->route_letter_08;
    signed_route_letter = route_letter;
    if ((route_id == reference->route_id) &&
        (signed_route_letter == reference->route_letter)) {
        follower_stage_class = 2;
        return;
    }

    for (i = 0; i < 24; i++) {
        if ((route_id == follower_stages[i].route_id) &&
            (route_letter == follower_stages[i].route_letter)) {
            follower_stage_class = 1;
            return;
        }
    }

    follower_stage_class = 0;
}
