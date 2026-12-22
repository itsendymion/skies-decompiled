typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct FieldShipBridgeScriptStartEntry {
    f32 value_00;
    int field_04;
    unsigned int flags_08;
    int field_0C;
    void *objects_10[4];
} FieldShipBridgeScriptStartEntry;

typedef struct FieldShipBridgeScriptStartContext {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[4];
    unsigned int angle_48;
} FieldShipBridgeScriptStartContext;

extern u8 script_byte_variables[];
extern u8 party_route[];
extern u8 game_progress[];
extern u8 field_script_state[];
extern FieldShipBridgeScriptStartContext *player_actor;
extern f32 lbl_803492F8;
extern f32 lbl_803492FC;
extern f32 lbl_80349300;

extern char lbl_802B14D8[];
extern char lbl_802B14E4[];
extern char lbl_802B14F0[];
extern char lbl_802B14FC[];
extern char lbl_802B1508[];
extern char lbl_802B1514[];
extern char lbl_802B1520[];
extern char field_ship_actor_setup_message1[];
extern char field_ship_actor_setup_message2[];

static f32 ship_push_velocity[3] = { 0.0f, 0.0f, 0.0f };
static f32 ship_collision_offset[3] = { 0.0f, 0.0f, 0.0f };
static f32 lbl_802E1130[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static FieldShipBridgeScriptStartEntry bridge_ship_records[17] = {
    { 3.0f, 0x00, 0xFFFFFFFF, 0x46, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x47, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x49, { 0, 0, 0, 0 } },
    { 3.0f, 0x00, 0xFFFFFFFF, 0x4B, { 0, 0, 0, 0 } },
    { 4.0f, 0x00, 0x00050005, 0x40, { lbl_802B14D8, 0, 0, 0 } },
    { 4.0f, 0x00, 0x00050005, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x00, 0x0005000A, 0x42, { lbl_802B14F0, 0, 0, 0 } },
    { 4.0f, 0x04, 0x00050005, 0x41, { lbl_802B14E4, 0, 0, 0 } },
    { 4.0f, 0x05, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x0D, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x46, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x00, 0xFFFFFFFF, 0x42, { 0, 0, 0, 0 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B1520, 0, 0, 0 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
    { 4.0f, 0x3F, 0x0005000A, 0x42, { lbl_802B14FC, lbl_802B1508, lbl_802B1514, lbl_802B1520 } },
};
static f32 lbl_802E1374[8][3] = {
    { 16.0f, 16.0f, 0.0f },
    { 16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 32.0f },
    { -16.0f, 16.0f, 0.0f },
    { 16.0f, -16.0f, 0.0f },
    { 16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 32.0f },
    { -16.0f, -16.0f, 0.0f },
};


extern int ship_stats_active_selectors(void *arg0);
extern int ship_stats_maximum_hp(void *arg0, void *arg1);
extern int game_rand(void);
extern void warp_request_stage(void *arg0);
extern void script_set_variable15(int arg0);
extern void selection_screen_dispatch(int arg0);

void field_ship_bridge_script_start(void)
{
    u8 local[0x14];
    FieldShipBridgeScriptStartEntry *entry = &bridge_ship_records[(s8)script_byte_variables[6]];
    int kind = 0;
    int result;
    int count;
    int route;
    int total;
    f32 ratio;
    f32 denominator;

    if (entry->objects_10[1] != 0) {
        route = *(int *)(party_route + 4);
        if ((route == 0x7A && (int)party_route[8] == 0x61) ||
            (route == 0x7D && ((s8)party_route[8] == 0x61 ||
                               (s8)party_route[8] == 0x62 ||
                               (s8)party_route[8] == 0x64)) ||
            (route == 0x7F && ((s8)party_route[8] == 0x61 ||
                               (s8)party_route[8] == 0x62))) {
            kind = 3;
        } else {
            result = ship_stats_active_selectors(local);
            count = ship_stats_maximum_hp(game_progress + 0x1568, local);
            total = *(int *)(game_progress + 0x157C);
            if (count > 0) {
                ratio = (f32)total / (f32)count;
            } else {
                ratio = lbl_803492FC;
            }
            if (lbl_803492F8 >= ratio) {
                kind = 2;
            } else if (result >= 10) {
                if (game_rand() & 1) {
                    kind = 0;
                } else {
                    kind = 1;
                }
            } else {
                kind = 0;
            }
        }
    }

    *(f32 *)(field_script_state + 0x1774) = player_actor->x_38;
    *(f32 *)(field_script_state + 0x1778) = player_actor->y_3C;
    *(f32 *)(field_script_state + 0x177C) = player_actor->z_40;
    *(f32 *)(field_script_state + 0x1780) = lbl_80349300 * (f32)(int)(player_actor->angle_48 & 0xFFFF);
    warp_request_stage(entry->objects_10[kind]);
    script_set_variable15(30000);
    selection_screen_dispatch(3);
}
