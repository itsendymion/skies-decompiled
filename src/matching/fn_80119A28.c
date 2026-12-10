typedef signed int s32;
typedef float f32;

typedef struct Fn80119A28Object {
    unsigned char pad_00[0x1C];
    f32 field_1C;
} Fn80119A28Object;

typedef struct Fn80119A28Entry {
    unsigned char pad_00[0x2C];
    f32 field_2C;
    unsigned char pad_30[0x74];
} Fn80119A28Entry;

extern s32 encounter_gate;
extern s32 player_input_diverted;
extern Fn80119A28Entry player_variant_records[];
extern const f32 lbl_80349E18;
extern const f32 lbl_80349EA4;
extern const f32 lbl_80349EDC;

extern s32 player_variant_index(void);
extern f32 camera_reference_distance_squared(Fn80119A28Object *, f32);

void player_look_mode_fade(Fn80119A28Object *arg0) {
    f32 value;
    s32 state;

    if (encounter_gate != 0) {
        value = camera_reference_distance_squared(arg0, player_variant_records[player_variant_index()].field_2C);
        state = encounter_gate;
        if (state == 1) {
            if (value < lbl_80349EDC) {
                arg0->field_1C = lbl_80349EA4;
            } else {
                arg0->field_1C = lbl_80349E18;
            }
        } else if (state >= 2) {
            if (value >= lbl_80349EDC) {
                goto clear_state;
            }
            state++;
            encounter_gate = state;
            if (state < 10) {
                goto set_state;
            }
        clear_state:
            arg0->field_1C = lbl_80349E18;
            player_input_diverted = 0;
            encounter_gate = 0;
            return;
        set_state:
            arg0->field_1C = lbl_80349EA4;
        }
    }
}
