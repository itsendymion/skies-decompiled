extern unsigned char tlut_regions[];

void *render_texture_record_of_5bc0(int index) {
    return tlut_regions + index * 0x10;
}
