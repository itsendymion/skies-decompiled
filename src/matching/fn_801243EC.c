typedef signed char s8;

typedef struct ShipEffectIdentifierClassifyState {
    char pad_0[0xC0];
    s8 flag; /* shared selection mirrored by ship_selector_update_work_record */
} ShipEffectIdentifierClassifyState;

extern ShipEffectIdentifierClassifyState script_byte_variables;

/* Classifies an effect identifier: 0x1C -> 1; 0x1D -> 2 while the shared
   selection byte script_byte_variables[0xC0] is 0; otherwise 0. */
int ship_effect_identifier_classify(int value) {
    if (value == 0x1C) {
        return 1;
    }

    if (value == 0x1D && script_byte_variables.flag == 0) {
        return 2;
    }

    return 0;
}
