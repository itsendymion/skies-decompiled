int render_texture_format_is_palettised(unsigned char value) {
    switch (value) {
    case 8:
    case 9:
    case 10:
        return 1;
    default:
        return 0;
    }
}
