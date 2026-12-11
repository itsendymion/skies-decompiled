typedef unsigned char u8;
typedef float f32;

typedef struct CardMenuStateFadeOutObject {
    u8 padding_00[0x19];
    u8 state_19;
} CardMenuStateFadeOutObject;

extern const f32 lbl_8034B638;
extern void fade_start_to_black(f32 value);

void card_menu_state_fade_out(CardMenuStateFadeOutObject *object) {
    fade_start_to_black(lbl_8034B638);
    object->state_19 = 0x1F;
}
