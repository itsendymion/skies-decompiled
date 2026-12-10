typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Color
{
    u8 r, g, b, a;
} Color;
typedef struct Light Light;
typedef struct LightingState
{
    float direction[3];
    float negative_gain;
    float ambient_gain;
    float unknown;
    float red, green, blue;
} LightingState;
extern LightingState simple_light1_drawer;
extern Light simple_light1_gx_light0, simple_light1_gx_light1;
extern float lbl_8034D35C, lbl_8034D36C, lbl_8034D370, lbl_8034D374;
extern void fn_8024F9A8(int, Color);
extern void fn_8024F8B4(int, Color);
extern void fn_8024F82C(Light *, Color);
extern void fn_8024F4A4(Light *, float, float, float, float, float, float);
extern void fn_8024F838(Light *, u32);
void chunk_gpu_load_material_simple_light1(u32 flags, u32 unused0, u32 unused1, const Color *tint,
                 const Color *material)
{
    Color color, material_color;
    float factor;
    float
        alpha; /* Undefined retail alpha, separate from the initialized RGB channels. */
    float red, green, blue;
    /* Material mode is encoded in the low halfword of the command. */
    switch ((unsigned short)flags & 15)
    {
    case 1:
        material_color.a = material->a;
        material_color.r = material->r;
        material_color.g = material->g;
        material_color.b = material->b;
        break;
    case 2:
        material_color.a = material->a;
        material_color.r = 255;
        material_color.g = 255;
        material_color.b = 255;
        break;
    case 3:
        return;
    case 4:
        return;
    /* Retail leaves material_color undefined for other material modes. */
    default:
        break;
    }
    fn_8024F9A8(4, material_color);
    /* Other factor modes deliberately retain retail's uninitialized value. */
    switch (flags & 0xF0)
    {
    case 0:
        factor = -simple_light1_drawer.negative_gain;
        break;
    case 0x10:
        factor = lbl_8034D35C;
        break;
    }
    red = 255.0f * simple_light1_drawer.red * factor;
    if (red > 255.0f)
        red = 255.0f;
    green = 255.0f * simple_light1_drawer.green * factor;
    if (green > 255.0f)
        green = 255.0f;
    blue = 255.0f * simple_light1_drawer.blue * factor;
    if (blue > 255.0f)
        blue = 255.0f;
    /* Retail leaves alpha uninitialized before the tinted path. */
    color.r = (u8)red;
    color.g = (u8)green;
    color.b = (u8)blue;
    color.a = 255;
    fn_8024F82C(&simple_light1_gx_light1, color);
    switch (flags & 0xF000)
    {
    case 0x1000:
        red *= ((float)tint->r * factor);
        if (red > 255.0f)
            red = 255.0f;
        green *= ((float)tint->g * factor);
        if (green > 255.0f)
            green = 255.0f;
        blue *= ((float)tint->b * factor);
        if (blue > 255.0f)
            blue = 255.0f;
        alpha *= ((float)tint->a * factor);
        if (alpha > 255.0f)
            alpha = 255.0f;
        color.r = (u8)red;
        color.g = (u8)green;
        color.b = (u8)blue;
        color.a = (u8)alpha;
        fn_8024F82C(&simple_light1_gx_light0, color);
        fn_8024F4A4(&simple_light1_gx_light0, lbl_8034D35C, lbl_8034D35C, lbl_8034D36C,
                    lbl_8034D370, lbl_8034D35C, lbl_8034D374);
        fn_8024F838(&simple_light1_gx_light0, 2);
        break;
    case 0x2000:
        fn_8024F82C(&simple_light1_gx_light0, color);
        fn_8024F4A4(&simple_light1_gx_light0, lbl_8034D35C, lbl_8034D35C, lbl_8034D36C,
                    lbl_8034D370, lbl_8034D35C, lbl_8034D374);
        fn_8024F838(&simple_light1_gx_light0, 2);
        break;
    case 0x3000:
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 255;
        fn_8024F82C(&simple_light1_gx_light0, color);
        fn_8024F4A4(&simple_light1_gx_light0, lbl_8034D35C, lbl_8034D35C, lbl_8034D36C,
                    lbl_8034D370, lbl_8034D35C, lbl_8034D374);
        fn_8024F838(&simple_light1_gx_light0, 2);
        break;
    }
    switch (flags & 0xF00)
    {
    case 0:
    {
        float ambient_factor;
        ambient_factor = simple_light1_drawer.ambient_gain;
        red = 255.0f * simple_light1_drawer.red * ambient_factor;
        if (red > 255.0f)
            red = 255.0f;
        green = 255.0f * simple_light1_drawer.green * ambient_factor;
        if (green > 255.0f)
            green = 255.0f;
        blue = 255.0f * simple_light1_drawer.blue * ambient_factor;
        if (blue > 255.0f)
            blue = 255.0f;
        color.r = (u8)red;
        color.g = (u8)green;
        color.b = (u8)blue;
        color.a = 255;
        fn_8024F8B4(4, color);
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 255;
        fn_8024F8B4(5, color);
        break;
    }
    case 0x400:
        color.r = 255;
        color.g = 255;
        color.b = 255;
        color.a = 255;
        fn_8024F8B4(4, color);
        color.r = 255;
        color.g = 255;
        color.b = 255;
        color.a = 255;
        fn_8024F8B4(5, color);
        break;
    }
    fn_8024F838(&simple_light1_gx_light1, 1);
}
