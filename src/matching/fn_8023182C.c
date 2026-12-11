typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ChunkDrawLightsBehindCameraColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ChunkDrawLightsBehindCameraColor;

extern u32 chunk_draw_back_lights[];
extern f32 back_light_params[8];

extern void fn_8024F82C(u32 *light, ChunkDrawLightsBehindCameraColor color);
extern void fn_8024F74C(u32 *light, f32 x, f32 y, f32 z);
extern void fn_8024F4EC(u32 *light, f32 cutoff, u32 spot_func);
extern void fn_8024F67C(u32 *light, f32 ref_dist, f32 ref_brightness, s32 dist_func);
extern void fn_8024F4D0(const u32 *light, f32 *out_x, f32 *out_y, f32 *out_z);
extern void fn_8024F4C0(u32 *light, f32 x, f32 y, f32 z);
extern void fn_8024F838(u32 *light, u32 id);

void chunk_draw_lights_behind_camera(void)
{
    ChunkDrawLightsBehindCameraColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    f32 x;
    f32 y;
    f32 z;
    u32 *light;
    f32 *params;

    fn_8024F82C(chunk_draw_back_lights, color);
    fn_8024F74C(chunk_draw_back_lights, 0.0f, 0.0f, back_light_params[0]);
    fn_8024F4EC(chunk_draw_back_lights, 0.0f, 0);
    fn_8024F67C(chunk_draw_back_lights, back_light_params[1], back_light_params[2], 3);
    fn_8024F4D0(chunk_draw_back_lights, &x, &y, &z);
    x /= back_light_params[3];
    y /= back_light_params[3];
    z /= back_light_params[3];
    fn_8024F4C0(chunk_draw_back_lights, x, y, z);
    fn_8024F838(chunk_draw_back_lights, 0x80);

    light = chunk_draw_back_lights + 0x10;
    params = back_light_params + 4;
    fn_8024F82C(light, color);
    fn_8024F74C(light, 0.0f, 0.0f, params[0]);
    fn_8024F4EC(light, 0.0f, 0);
    fn_8024F67C(light, params[1], params[2], 3);
    fn_8024F4D0(light, &x, &y, &z);
    x /= params[3];
    y /= params[3];
    z /= params[3];
    fn_8024F4C0(light, x, y, z);
    fn_8024F838(light, 0x40);
}
