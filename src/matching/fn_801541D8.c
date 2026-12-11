typedef signed int s32;
typedef float f32;

typedef struct ShipPartyAveragePositionState {
    char pad_000[0x44];
    f32 field_044;
    f32 field_048;
    f32 field_04c;
} ShipPartyAveragePositionState;

typedef struct ShipPartyAveragePositionObject {
    char pad_000[0x1c8];
    ShipPartyAveragePositionState *state;
} ShipPartyAveragePositionObject;

typedef struct ShipPartyAveragePositionRoot {
    char pad_000[0x184];
    ShipPartyAveragePositionObject *field_184;
    char pad_188[0x14];
    ShipPartyAveragePositionObject *field_19c;
    char pad_1a0[0x14];
    ShipPartyAveragePositionObject *field_1b4;
    char pad_1b8[0x14];
    ShipPartyAveragePositionObject *field_1cc;
    char pad_1d0[0x424];
    f32 field_5f4;
    f32 field_5f8;
    f32 field_5fc;
    s32 field_600;
} ShipPartyAveragePositionRoot;

extern ShipPartyAveragePositionRoot *route_owners[2];
extern char ship_party_position_error[];
extern const f32 lbl_8034A8D8;
extern const f32 lbl_8034A8DC;
extern void ship_diagnostic_format(char *message, s32 index);

void ship_party_average_position(s32 index) {
    ShipPartyAveragePositionRoot *root = route_owners[index];
    f32 average;

    if (root->field_184 != 0 && root->field_19c != 0 &&
        root->field_1b4 != 0 && root->field_1cc != 0) {
        average = root->field_184->state->field_044 +
                  root->field_19c->state->field_044 +
                  root->field_1b4->state->field_044 +
                  root->field_1cc->state->field_044;
        average *= lbl_8034A8D8;
        root->field_5f4 = average;
        average = root->field_184->state->field_048 +
                  root->field_19c->state->field_048 +
                  root->field_1b4->state->field_048 +
                  root->field_1cc->state->field_048;
        average *= lbl_8034A8D8;
        root->field_5f8 = average;
        average = root->field_184->state->field_04c +
                  root->field_19c->state->field_04c +
                  root->field_1b4->state->field_04c +
                  root->field_1cc->state->field_04c;
        average *= lbl_8034A8D8;
        root->field_5fc = average;
        root->field_600 = 1;
    } else {
        ship_diagnostic_format(ship_party_position_error, index);
        root->field_5f4 = lbl_8034A8DC;
        root->field_5f8 = lbl_8034A8DC;
        root->field_5fc = lbl_8034A8DC;
        root->field_600 = 0;
    }
}
