typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct LobbedFragmentSetupRoute LobbedFragmentSetupRoute;

struct LobbedFragmentSetupRoute {
    u8 pad_000[0x1C];
    f32 field_01C;
    u8 pad_020[0x18];
    f32 position_038[3];
    s32 field_044;
    s32 field_048;
    s32 field_04C;
    f32 field_050;
    f32 field_054;
    f32 field_058;
    f32 field_05C;
    f32 field_060;
    f32 field_064;
    u8 pad_068[0x08];
    s32 field_070;
    u8 pad_074[0x70];
    void *field_0E4;
    u8 pad_0E8[0x18];
    void *field_100;
    u8 pad_104[0x18];
    f32 field_11C;
    f32 field_120;
    f32 field_124;
    u8 pad_128[0x34];
    f32 field_15C;
    u8 pad_160[0x0E];
    s16 field_16E;
    u8 pad_170[0x10];
    s32 field_180;
    u8 pad_184[0x28];
    void *field_1AC;
    void *field_1B0;
    u8 pad_1B4[0x52];
    s16 field_206;
    u8 pad_208[0x04];
    s32 field_20C;
    u8 pad_210[0x3C];
    f32 field_24C;
};

__declspec(section ".sdata2") extern const double lbl_803492B8;
__declspec(section ".sdata2") extern const f32 lbl_803492C0;
__declspec(section ".sdata2") extern const f32 lbl_803492C4;
__declspec(section ".sdata2") extern const f32 lbl_803492C8;
__declspec(section ".sdata2") extern const f32 lbl_803492CC;
__declspec(section ".sdata2") extern const f32 lbl_803492D0;
__declspec(section ".sdata2") extern const f32 lbl_803492D4;
__declspec(section ".sdata2") extern const f32 lbl_803492D8;
__declspec(section ".sdata2") extern const f32 lbl_803492DC;
__declspec(section ".sdata2") extern const f32 lbl_803492E0;
__declspec(section ".sdata2") extern const f32 lbl_803492E4;
__declspec(section ".sdata") extern u8 uv_manager[];

extern s32 game_rand(void);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *vector);
extern void rotation_scaled_fixed_vector(Vec3 *destination, const s32 rotation[2], s32 z,
                        f32 scale);
extern void field_object_select_model(LobbedFragmentSetupRoute *route, int index);
extern int object_textures_register(LobbedFragmentSetupRoute *route);
extern void *texture_slot_acquire(void *manager, void *key, void *resource,
                         void *other, void *point);
extern void *texture_slot_allocate_placeholder(void);

void lobbed_fragment_setup(LobbedFragmentSetupRoute *route) {
    s32 rotation[3];
    s16 point[2];
    f32 random;
    f32 duration;

    duration = lbl_803492C0 +
               lbl_803492C4 * (lbl_803492C8 * (f32)game_rand());
    route->field_24C = duration;
    angle_pitch_and_yaw_of_vector(rotation, (const Vec3 *)((u8 *)route + 0xCC));
    rotation_scaled_fixed_vector((Vec3 *)((u8 *)route + 0x5C), rotation, route->field_20C,
                duration);

    route->position_038[0] +=
        route->field_05C * (lbl_803492CC / duration);
    route->position_038[1] +=
        route->field_060 * (lbl_803492CC / duration);
    route->position_038[2] +=
        route->field_064 * (lbl_803492CC / duration);

    random = (f32)game_rand();
    route->field_050 = lbl_803492C8 * random;
    random = (f32)game_rand();
    route->field_054 = lbl_803492C8 * random;
    random = (f32)game_rand();
    route->field_058 = lbl_803492C8 * random;
    route->field_11C = (lbl_803492D0 - route->field_050) / lbl_803492D4;
    route->field_120 = (lbl_803492D0 - route->field_054) / lbl_803492D4;
    route->field_124 = (lbl_803492D0 - route->field_058) / lbl_803492D4;

    route->field_04C =
        (s32)(((f32)game_rand() * lbl_803492C8) * lbl_803492D8);

    if (lbl_803492DC < route->field_060) {
        field_object_select_model(route, 8);
        if (object_textures_register(route) != 0) {
            point[1] = 0x20;
            point[0] = 0x20;
            route->field_1AC = texture_slot_acquire(
                uv_manager, route->field_0E4, route->field_100,
                route->field_100, point);
            route->field_1B0 = texture_slot_allocate_placeholder();
        }
        route->field_180 = 10;
        route->field_16E = 1;
        route->field_15C = lbl_803492DC;
        route->field_070 = 0;
        random = route->field_050;
        route->field_058 = random;
        route->field_054 = random;
    } else {
        field_object_select_model(route, route->field_206 % 3 + 9);
        object_textures_register(route);
        route->field_15C = lbl_803492E0;
        route->field_070 =
            (s32)(((f32)game_rand() * lbl_803492C8) * lbl_803492E4);
        if (0x8000 < route->field_04C) {
            route->field_070 = -route->field_070;
        }
    }

    route->field_16E = 5;
    route->field_180 = 30;
}
