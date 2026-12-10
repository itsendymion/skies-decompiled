typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ColorTriplet {
    float red;
    float green;
    float blue;
} ColorTriplet;

typedef struct ColorTable {
    ColorTriplet values[6];
} ColorTable;

typedef struct ColorBytes {
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
} ColorBytes;

extern const ColorTable ninja_tree_primary_colors;
extern const ColorTable ninja_tree_secondary_colors;
extern const float lbl_80348168;

u32 battle_palette_colour(s8 index, s8 alternate, ColorBytes *out) {
    ColorTable primary = ninja_tree_primary_colors;
    ColorTable secondary = ninja_tree_secondary_colors;
    int red;
    int green;
    int blue;
    int alpha;

    if (index > 5) {
        index = 5;
    }

    if (alternate == 0) {
        red = primary.values[index].red * lbl_80348168;
        green = primary.values[index].green * lbl_80348168;
        blue = primary.values[index].blue * lbl_80348168;
        alpha = 0x7F;
    } else {
        red = secondary.values[index].red * lbl_80348168;
        green = secondary.values[index].green * lbl_80348168;
        blue = secondary.values[index].blue * lbl_80348168;
        alpha = 0x7F;
    }

    if (out != 0) {
        out->red = red;
        out->green = green;
        out->blue = blue;
    }

    return ((u32)(u8)blue << 24) | ((u8)green << 16) | ((u8)red << 8) | (u8)alpha;
}
