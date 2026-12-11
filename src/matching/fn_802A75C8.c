typedef float f32;
typedef unsigned int u32;

typedef struct SimpleLight2SetDirectionPosition {
    f32 x;
    f32 y;
    f32 z;
} SimpleLight2SetDirectionPosition;

extern SimpleLight2SetDirectionPosition simple_light2_drawer;
extern u32 simple_light2_gx_light1[];
extern u32 simple_light2_gx_light0[];
extern const f32 lbl_8034D3E8;

extern void fn_8024F74C(u32 *light, f32 x, f32 y, f32 z);
extern void fn_8024F75C(u32 *light, f32 x, f32 y, f32 z);

/* The direction components pass through a double parameter before the
 * negation (retail narrows each component with frsp before fneg). */
static inline f32 fn_802A75C8_negate(double value)
{
    return -(f32)value;
}

void simple_light2_set_direction(f32 x, f32 y, f32 z)
{
    simple_light2_drawer.x = x;
    simple_light2_drawer.y = y;
    simple_light2_drawer.z = z;
    fn_8024F74C(simple_light2_gx_light1, lbl_8034D3E8 * fn_802A75C8_negate(x), lbl_8034D3E8 * fn_802A75C8_negate(y), lbl_8034D3E8 * fn_802A75C8_negate(z));
    fn_8024F75C(simple_light2_gx_light0, x, y, z);
}
