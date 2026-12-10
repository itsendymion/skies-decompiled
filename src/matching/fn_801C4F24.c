typedef unsigned int u32;

typedef struct Fn801C4F24Output {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    u32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u32 field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    u32 field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    u32 field_5C;
} Fn801C4F24Output;

typedef struct Fn801C4F24Source {
    u32 field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
} Fn801C4F24Source;

extern float screen_depth_map_range(float value);
extern void menu_sprite_quad_set_uvs(Fn801C4F24Output *output, Fn801C4F24Source *source,
                        int mode);

void menu_sprite_quad_fill(Fn801C4F24Output *output, float x, float y, float z,
                 Fn801C4F24Source *input, Fn801C4F24Source *source,
                 u32 color) {
    z = screen_depth_map_range(z);

    output->field_00 = x + source->field_04;
    output->field_04 = y + source->field_08;
    output->field_08 = z;
    output->field_14 = color;

    output->field_30 = x + source->field_0C;
    output->field_34 = y + source->field_08;
    output->field_38 = z;
    output->field_44 = color;

    output->field_48 = x + source->field_0C;
    output->field_4C = y + source->field_10;
    output->field_50 = z;
    output->field_5C = color;

    output->field_18 = x + source->field_04;
    output->field_1C = y + source->field_10;
    output->field_20 = z;
    output->field_2C = color;

    menu_sprite_quad_set_uvs(output, input, 0);
}
