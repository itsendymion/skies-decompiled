typedef unsigned char u8;

typedef struct MenuSpriteQuadSetUvsOutput {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    unsigned int field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    unsigned int field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    unsigned int field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    unsigned int field_5C;
} MenuSpriteQuadSetUvsOutput;

typedef struct MenuSpriteQuadSetUvsSource {
    unsigned int field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
} MenuSpriteQuadSetUvsSource;

void menu_sprite_quad_set_uvs(MenuSpriteQuadSetUvsOutput *output, MenuSpriteQuadSetUvsSource *source,
                 u8 mode) {
    switch (mode) {
    case 0:
        output->field_0C = source->field_04;
        output->field_10 = source->field_08;
        output->field_3C = source->field_0C;
        output->field_40 = source->field_08;
        output->field_54 = source->field_0C;
        output->field_58 = source->field_10;
        output->field_24 = source->field_04;
        output->field_28 = source->field_10;
        return;
    case 1:
        output->field_0C = source->field_0C;
        output->field_10 = source->field_08;
        output->field_3C = source->field_0C;
        output->field_40 = source->field_10;
        output->field_54 = source->field_04;
        output->field_58 = source->field_10;
        output->field_24 = source->field_04;
        output->field_28 = source->field_08;
        return;
    case 2:
        output->field_0C = source->field_0C;
        output->field_10 = source->field_10;
        output->field_3C = source->field_04;
        output->field_40 = source->field_10;
        output->field_54 = source->field_04;
        output->field_58 = source->field_08;
        output->field_24 = source->field_0C;
        output->field_28 = source->field_08;
        return;
    case 3:
        output->field_0C = source->field_04;
        output->field_10 = source->field_10;
        output->field_3C = source->field_04;
        output->field_40 = source->field_08;
        output->field_54 = source->field_0C;
        output->field_58 = source->field_08;
        output->field_24 = source->field_0C;
        output->field_28 = source->field_10;
        return;
    default:
        return;
    }
}
