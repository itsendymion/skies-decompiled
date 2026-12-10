typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_sound_bank_by_event[];
extern s32 encounter_start_kind;
extern u32 forced_battle_event;
extern s32 player_footprint_points;

/* Selects the sound bank id 0x3A..0x3E from the mode encounter_start_kind and the
   area index forced_battle_event (table battle_sound_bank_by_event below 0x3B). */
s32 field_pick_battle_bank(void) {
    if (encounter_start_kind == 2 && forced_battle_event >= 0xA7 && forced_battle_event <= 0xB5) {
        return 0x3D;
    }

    if (encounter_start_kind == 2 && forced_battle_event >= 0x48 && forced_battle_event <= 0x100) {
        return 0x3C;
    }

    if (forced_battle_event < 0x3B && encounter_start_kind == 2) {
        /* Table bytes are the characters ':'..'>' (0x3A..0x3E). */
        return battle_sound_bank_by_event[forced_battle_event];
    }

    if (player_footprint_points == 1) {
        return 0x3B;
    }

    return 0x3A;
}
