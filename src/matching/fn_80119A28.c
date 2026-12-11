typedef signed int s32;
typedef float f32;

typedef struct PlayerLookModeFadeObject {
    unsigned char pad_00[0x1C];
    f32 field_1C;
} PlayerLookModeFadeObject;

typedef struct PlayerLookModeFadeEntry {
    unsigned char pad_00[0x2C];
    f32 field_2C;
    unsigned char pad_30[0x74];
} PlayerLookModeFadeEntry;

extern s32 encounter_gate;
extern s32 player_input_diverted;
extern PlayerLookModeFadeEntry player_variant_records[];
extern const f32 lbl_80349E18;
extern const f32 lbl_80349EA4;
extern const f32 lbl_80349EDC;

extern s32 player_variant_index(void);
extern f32 camera_reference_distance_squared(PlayerLookModeFadeObject *, f32);

void player_look_mode_fade(PlayerLookModeFadeObject *arg0) {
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
