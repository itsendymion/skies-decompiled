typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct History
{
    u8 unknown_00[0x48];
    u32 flags;
    u8 unknown_4C[0x1B8];
    s8 modes[10];
    u8 unknown_20E[2];
    u32 saved_flags[10];
    s8 actors[10];
} History;
extern History battle_camera_globals;
extern s8 acting_battle_slot;
extern int battle_slot_is_able(s8);
extern int battle_character_exists(int);
extern void debug_text_set_glyph_size(int);
extern void debug_text_set_colour(u32);
void battle_mode_history_and_colours(s8 mode, s8 update)
{
    s8 i, slot;
    if (update != 0)
    {
        for (i = 0; i < 10; ++i)
        {
            if (battle_camera_globals.modes[i] == 0)
            {
                slot = i;
                break;
            }
        }
        if (i == 10)
        {
            for (i = 0; i < 9; ++i)
            {
                battle_camera_globals.modes[i] = battle_camera_globals.modes[i + 1];
                battle_camera_globals.saved_flags[i] = battle_camera_globals.saved_flags[i + 1];
                battle_camera_globals.actors[i] = battle_camera_globals.actors[i + 1];
            }
            slot = i;
        }
        battle_camera_globals.modes[slot] = mode;
        battle_camera_globals.saved_flags[slot] = battle_camera_globals.flags;
        battle_camera_globals.actors[slot] = acting_battle_slot;
        if (slot != 0 && mode == 7)
        {
            if (battle_slot_is_able(battle_camera_globals.actors[slot]) == 0 ||
                battle_character_exists(battle_camera_globals.actors[slot]) == 0)
            {
                if (battle_camera_globals.modes[slot - 1] == 8 &&
                    (battle_camera_globals.saved_flags[slot - 1] & 0x08000000U))
                {
                    battle_camera_globals.flags |= 0x08000000U;
                    battle_camera_globals.saved_flags[slot] |= 0x04000000U;
                }
            }
        }
    }
    else
    {
        debug_text_set_glyph_size(8);
        for (i = 0; i < 10; ++i)
        {
            if (battle_camera_globals.modes[i] > 11 || battle_camera_globals.modes[i] < 0)
                battle_camera_globals.modes[i] = 12;
            switch (battle_camera_globals.modes[i])
            {
            case 11:
                debug_text_set_colour(0x8080FFFF);
                break;
            default:
                if (battle_camera_globals.saved_flags[i] & 0x04000000U)
                    debug_text_set_colour(0xFF80FFFF);
                else
                    debug_text_set_colour(0xFFFFFFFF);
                break;
            }
        }
    }
}
