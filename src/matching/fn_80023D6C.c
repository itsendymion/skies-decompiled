typedef signed short s16;
typedef struct DigitResource {
    unsigned char fields_00[0x14];
    float x;
    float y;
} DigitResource;
extern DigitResource *battle_hud_digit_resource(int value);
extern void sprite_group_emit_party_window(void *, unsigned int, unsigned int, float, float, float, float);
extern const float lbl_803483BC, lbl_803483C4, lbl_803483C8;
extern const float lbl_803483C0, lbl_80348340, lbl_80348360;

void battle_hud_draw_number4(s16 value, float x, float y) {
    s16 thousands = value / 1000 % 10;
    s16 hundreds = value / 100 % 10;
    s16 tens = value / 10 % 10;
    s16 ones = value % 10;
    int leading = 1;
    DigitResource *resource;
    if (thousands > 0) {
        leading = 0;
        resource = battle_hud_digit_resource(thousands);
        resource->x = lbl_803483BC + x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
    }
    if (hundreds > 0) {
        leading = 0;
        resource = battle_hud_digit_resource(hundreds);
        resource->x = lbl_803483C4 + x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
    } else if (leading != 1) {
        resource = battle_hud_digit_resource(hundreds);
        resource->x = lbl_803483C4 + x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
    }
    if (tens > 0) {
        resource = battle_hud_digit_resource(tens);
        resource->x = lbl_803483C8 + x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
    } else if (leading != 1) {
        resource = battle_hud_digit_resource(tens);
        resource->x = lbl_803483C8 + x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
    }
        resource = battle_hud_digit_resource(ones);
        resource->x = x;
        resource->y = y;
        sprite_group_emit_party_window(resource, 0, 0, lbl_803483C0, lbl_80348340,
                      lbl_80348360, lbl_80348360);
}
