typedef unsigned int u32;

typedef struct MenuSpriteQuadFillScaledOutput {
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
} MenuSpriteQuadFillScaledOutput;

typedef struct MenuSpriteQuadFillScaledSource {
    u32 field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
} MenuSpriteQuadFillScaledSource;

typedef struct MenuSpriteQuadFillScaledEvent {
    MenuSpriteQuadFillScaledOutput *output;
    MenuSpriteQuadFillScaledSource *input;
    MenuSpriteQuadFillScaledSource *source;
    float x;
    float y;
    float z;
    u32 color;
} MenuSpriteQuadFillScaledEvent;

extern float screen_depth_map_range(float value);
extern void menu_sprite_quad_set_uvs(MenuSpriteQuadFillScaledOutput *output,
                        MenuSpriteQuadFillScaledSource *source, int mode);

void menu_sprite_quad_fill_scaled(MenuSpriteQuadFillScaledEvent *event, float x_scale, float y_scale,
                 int mode) {
    float z = screen_depth_map_range(event->z);

    event->output->field_00 = event->x + event->source->field_04;
    event->output->field_04 = event->y + event->source->field_08;
    event->output->field_08 = z;
    event->output->field_14 = event->color;

    event->output->field_30 = event->source->field_0C * x_scale + event->x;
    event->output->field_34 = event->y + event->source->field_08;
    event->output->field_38 = z;
    event->output->field_44 = event->color;

    event->output->field_48 = event->source->field_0C * x_scale + event->x;
    event->output->field_4C = event->source->field_10 * y_scale + event->y;
    event->output->field_50 = z;
    event->output->field_5C = event->color;

    event->output->field_18 = event->x + event->source->field_04;
    event->output->field_1C = event->source->field_10 * y_scale + event->y;
    event->output->field_20 = z;
    event->output->field_2C = event->color;

    menu_sprite_quad_set_uvs(event->output, event->input, mode);
}
