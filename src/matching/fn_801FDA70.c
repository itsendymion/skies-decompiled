typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 party_derived_stats[];
extern u8 game_progress[];

int script_cmd_ship_restore_hp(u32 flags, u8 *object) {
    u16 value = flags;

    if ((value & 1) != 0) {
        *(u32 *)(object + 0x1C) += 4;
        *(u32 *)(game_progress + 0x157C) =
            *(u32 *)(party_derived_stats + 0x2DC);
    }

    if ((value & 8) != 0) {
        return 1;
    }

    return 0;
}
