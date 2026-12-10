typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Color {u8 r,g,b,a;} Color;
typedef struct Light {float fields[16];} Light;
typedef struct LightingState {float direction[3];float negative_gain;float ambient_gain;float unknown;float red,green,blue;} LightingState;
extern LightingState simple_light2_drawer;
extern Light simple_light2_gx_light0,simple_light2_gx_light1;
extern float lbl_8034D3C4,lbl_8034D3D4,lbl_8034D3D8,lbl_8034D3DC;
extern void fn_8024F9A8(int,Color);
extern void fn_8024F8B4(int,Color);
extern void fn_8024F82C(Light *,Color);
extern void fn_8024F4A4(Light *,float,float,float,float,float,float);
extern void fn_8024F838(Light *,u32);
void chunk_gpu_load_material_simple_light2(u32 flags,u32 unused,const Color *ambient,const Color *tint,const Color *material)
{
    Color color,material_color;
    float factor,alpha,red,green,blue;
    switch((unsigned short)flags & 15) {
    case 1:
        material_color.a=material->a;
        material_color.r=material->r;
        material_color.g=material->g;
        material_color.b=material->b;
        break;
    case 2:
        material_color.a=material->a;
        material_color.r=255;
        material_color.g=255;
        material_color.b=255;
        break;
    case 3: return;
    case 4: return;
    default: break;
    }
    fn_8024F9A8(4,material_color);
    factor=-simple_light2_drawer.negative_gain;
    red=255.0f*simple_light2_drawer.red*factor;
    if(red>255.0f)red=255.0f;
    green=255.0f*simple_light2_drawer.green*factor;
    if(green>255.0f)green=255.0f;
    blue=255.0f*simple_light2_drawer.blue*factor;
    alpha=255.0f;
    if(blue>255.0f)blue=255.0f;
    color.r=(u8)red;color.g=(u8)green;color.b=(u8)blue;color.a=255;
    fn_8024F82C(&simple_light2_gx_light1,color);
    switch(flags & 0xF000) {
    case 0x1000:
        red*=((float)tint->r*factor);
        if(red>255.0f)red=255.0f;
        green*=((float)tint->g*factor);
        if(green>255.0f)green=255.0f;
        blue*=((float)tint->b*factor);
        if(blue>255.0f)blue=255.0f;
        alpha*=((float)tint->a*factor);
        if(alpha>255.0f)alpha=255.0f;
        color.r=(u8)red;color.g=(u8)green;color.b=(u8)blue;color.a=(u8)alpha;
        fn_8024F82C(&simple_light2_gx_light0,color);
        fn_8024F4A4(&simple_light2_gx_light0,lbl_8034D3C4,lbl_8034D3C4,lbl_8034D3D4,lbl_8034D3D8,lbl_8034D3C4,lbl_8034D3DC);
        fn_8024F838(&simple_light2_gx_light0,2);
        break;
    case 0x2000:
        fn_8024F82C(&simple_light2_gx_light0,color);
        fn_8024F4A4(&simple_light2_gx_light0,lbl_8034D3C4,lbl_8034D3C4,lbl_8034D3D4,lbl_8034D3D8,lbl_8034D3C4,lbl_8034D3DC);
        fn_8024F838(&simple_light2_gx_light0,2);
        break;
    }
    switch(flags & 0xF00) {
    case 0x100:
        color.r=ambient->r;color.g=ambient->g;color.b=ambient->b;color.a=ambient->a;
        break;
    case 0x300:
        color.r=0;color.g=0;color.b=0;color.a=255;
        break;
    case 0x200:
    default: {
        float ambient_factor;
        ambient_factor=simple_light2_drawer.ambient_gain;
        red=255.0f*simple_light2_drawer.red*ambient_factor;
        if(red>255.0f)red=255.0f;
        green=255.0f*simple_light2_drawer.green*ambient_factor;
        if(green>255.0f)green=255.0f;
        blue=255.0f*simple_light2_drawer.blue*ambient_factor;
        if(blue>255.0f)blue=255.0f;
        color.r=(u8)red;color.g=(u8)green;color.b=(u8)blue;color.a=255;
        break;
    }
    }
    fn_8024F8B4(4,color);
    color.r=0;color.g=0;color.b=0;color.a=255;
    fn_8024F8B4(5,color);
    fn_8024F838(&simple_light2_gx_light1,1);
}
