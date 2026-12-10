typedef struct RoutePoint {
    char pad0[0x14];
    float x;
    float y;
} RoutePoint;

typedef struct CameraState {
    char pad0[0x4c];
    float x0;
    char pad50[0x10];
    float y0;
    char pad64[0xc];
} CameraState;

extern RoutePoint lbl_802E725C;
extern RoutePoint lbl_802E72AC;
extern RoutePoint lbl_802E72FC;
extern RoutePoint lbl_802E734C;
extern RoutePoint lbl_802E739C;
extern CameraState *worldmap_screen_state;

/* Mode 0: loads x/y of the five world-map point records into worldmap_screen_state's
   arrays x[5] (+0x4C) and y[5] (+0x60); any other mode stores them back. */
void worldmap_points_copy(short mode) {
    if (mode == 0) {
        RoutePoint *p0 = &lbl_802E725C;
        RoutePoint *p1 = &lbl_802E72AC;
        RoutePoint *p2 = &lbl_802E72FC;
        RoutePoint *p3 = &lbl_802E734C;
        RoutePoint *p4 = &lbl_802E739C;

        worldmap_screen_state->x0 = p0->x;
        worldmap_screen_state->y0 = p0->y;
        *(float *)((char *)worldmap_screen_state + 0x50) = p1->x;
        *(float *)((char *)worldmap_screen_state + 0x64) = p1->y;
        *(float *)((char *)worldmap_screen_state + 0x54) = p2->x;
        *(float *)((char *)worldmap_screen_state + 0x68) = p2->y;
        *(float *)((char *)worldmap_screen_state + 0x58) = p3->x;
        *(float *)((char *)worldmap_screen_state + 0x6c) = p3->y;
        *(float *)((char *)worldmap_screen_state + 0x5c) = p4->x;
        *(float *)((char *)worldmap_screen_state + 0x70) = p4->y;
    } else {
        RoutePoint *p0 = &lbl_802E725C;
        RoutePoint *p1 = &lbl_802E72AC;
        RoutePoint *p2 = &lbl_802E72FC;
        RoutePoint *p3 = &lbl_802E734C;
        RoutePoint *p4 = &lbl_802E739C;

        p0->x = worldmap_screen_state->x0;
        p0->y = worldmap_screen_state->y0;
        p1->x = *(float *)((char *)worldmap_screen_state + 0x50);
        p1->y = *(float *)((char *)worldmap_screen_state + 0x64);
        p2->x = *(float *)((char *)worldmap_screen_state + 0x54);
        p2->y = *(float *)((char *)worldmap_screen_state + 0x68);
        p3->x = *(float *)((char *)worldmap_screen_state + 0x58);
        p3->y = *(float *)((char *)worldmap_screen_state + 0x6c);
        p4->x = *(float *)((char *)worldmap_screen_state + 0x5c);
        p4->y = *(float *)((char *)worldmap_screen_state + 0x70);
    }
}
