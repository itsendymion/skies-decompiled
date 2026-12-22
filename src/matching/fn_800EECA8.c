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

extern RoutePoint camera_panel0_group0;
extern RoutePoint camera_panel0_group1;
extern RoutePoint camera_panel0_group2;
extern RoutePoint camera_panel0_group3;
extern RoutePoint camera_panel0_group4;
extern CameraState *worldmap_screen_state;

/* Mode 0: loads x/y of the five world-map point records into worldmap_screen_state's
   arrays x[5] (+0x4C) and y[5] (+0x60); any other mode stores them back. */
void worldmap_points_copy(short mode) {
    if (mode == 0) {
        RoutePoint *p0 = &camera_panel0_group0;
        RoutePoint *p1 = &camera_panel0_group1;
        RoutePoint *p2 = &camera_panel0_group2;
        RoutePoint *p3 = &camera_panel0_group3;
        RoutePoint *p4 = &camera_panel0_group4;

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
        RoutePoint *p0 = &camera_panel0_group0;
        RoutePoint *p1 = &camera_panel0_group1;
        RoutePoint *p2 = &camera_panel0_group2;
        RoutePoint *p3 = &camera_panel0_group3;
        RoutePoint *p4 = &camera_panel0_group4;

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
