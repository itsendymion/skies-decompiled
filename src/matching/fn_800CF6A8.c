typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldShipClimbRateEasedValue {
    unsigned char pad_00[4];
    f32 value_04;
} FieldShipClimbRateEasedValue;

typedef struct FieldShipClimbRateEasedEntry {
    u32 unused_00;
    u32 flags_04;
} FieldShipClimbRateEasedEntry;

extern const f32 lbl_80349310;
extern const f32 lbl_8034932C;
extern const f32 lbl_8034933C;
extern const f32 lbl_80349340;
extern const f32 lbl_80349344;
extern const f32 lbl_80349348;
extern s8 script_byte_variables[];
extern FieldShipClimbRateEasedEntry bridge_ship_records[];

void field_ship_climb_rate_eased(FieldShipClimbRateEasedValue *value, FieldShipClimbRateEasedValue *amount) {
    if (lbl_80349310 < value->value_04) {
        if (lbl_8034933C < amount->value_04) {
            f32 factor = amount->value_04 - lbl_8034933C;
            factor = lbl_8034932C - factor;
            value->value_04 = value->value_04 * (factor / lbl_8034932C);
            return;
        }

        if ((bridge_ship_records[(s8)script_byte_variables[6] * 4].flags_04 & 0x10) != 0) {
            return;
        }
        if (lbl_80349340 < amount->value_04) {
            f32 factor = amount->value_04 - lbl_80349340;
            factor = lbl_8034932C - factor;
            value->value_04 = value->value_04 * (factor / lbl_8034932C);
        }
        return;
    } else if (lbl_80349310 > value->value_04) {
        if (lbl_80349344 > amount->value_04) {
            f32 factor = lbl_80349344 - amount->value_04;
            factor = lbl_8034932C - factor;
            value->value_04 = value->value_04 * (factor / lbl_8034932C);
            return;
        }

        if ((bridge_ship_records[(s8)script_byte_variables[6] * 4].flags_04 & 0x20) != 0) {
            return;
        }
        if (lbl_80349348 > amount->value_04) {
            f32 factor = lbl_80349348 - amount->value_04;
            factor = lbl_8034932C - factor;
            value->value_04 = value->value_04 * (factor / lbl_8034932C);
        }
    }
}
