typedef float f32;
typedef unsigned int u32;

typedef struct SimpleLight1SetDirectionPosition {
    f32 x;
    f32 y;
    f32 z;
} SimpleLight1SetDirectionPosition;

extern SimpleLight1SetDirectionPosition simple_light1_drawer;
extern u32 simple_light1_gx_light1[];
extern u32 simple_light1_gx_light0[];
extern const f32 lbl_8034D380;

extern void fn_8024F74C(u32 *light, f32 x, f32 y, f32 z);
extern void fn_8024F75C(u32 *light, f32 x, f32 y, f32 z);

/* The direction components pass through a double parameter before the
 * negation (retail narrows each component with frsp before fneg). */
static inline f32 fn_802A210C_negate(double value)
{
    return -(f32)value;
}

void simple_light1_set_direction(f32 x, f32 y, f32 z)
{
    simple_light1_drawer.x = x;
    simple_light1_drawer.y = y;
    simple_light1_drawer.z = z;
    fn_8024F74C(simple_light1_gx_light1, lbl_8034D380 * fn_802A210C_negate(x), lbl_8034D380 * fn_802A210C_negate(y), lbl_8034D380 * fn_802A210C_negate(z));
    fn_8024F75C(simple_light1_gx_light0, x, y, z);
}
