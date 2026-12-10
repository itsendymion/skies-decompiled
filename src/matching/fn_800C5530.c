typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern u8 party_route[];
extern u16 worldmap_camera_view_steps[];
extern s32 player_script_held;
extern u8 *player_actor;
extern f32 ship_ground_height;
extern const f32 lbl_803490B8;
extern const f32 lbl_803490BC;

extern s32 actor_has_script_target(u8 *state);

s32 worldmap_camera_view_by_dpad(s32 index, s32 flags)
{
    s32 entry;
    u16 guard;
    s32 direction;

    if (player_actor != 0 &&
        *(u8 **)(player_actor + 0x1B8) != 0) {
        if (lbl_803490B8 >
            *(f32 *)(player_actor + 0x3C) - ship_ground_height) {
            guard = *(u16 *)(*(u8 **)(player_actor + 0x1B8) + 0x24) &
                    0xFF00;
            if (guard == 0x8B00 || guard == 0x8C00) {
                return 4;
            }
        }

        if (lbl_803490BC > *(f32 *)(player_actor + 0x3C) &&
            *(s32 *)(party_route + 4) == 0x63) {
            return 4;
        }
    }

    if (player_script_held == 0 && actor_has_script_target(player_actor) == 0) {
        entry = worldmap_camera_view_steps[index];
        if ((flags & 0xC) != 0) {
            if ((flags & 4) != 0) {
                entry = (entry >> 12) & 3;
                direction = 3;
            } else {
                entry = (entry >> 10) & 3;
                direction = -3;
            }
        } else if ((flags & 3) != 0) {
            if ((flags & 1) != 0) {
                entry = (entry >> 14) & 3;
                direction = -1;
            } else {
                entry = (entry >> 8) & 3;
                direction = 1;
            }
        } else {
            direction = 0;
        }

        if (direction != 0 && entry != 3) {
            if (entry != 0) {
                u8 correction = (u8)worldmap_camera_view_steps[index + direction];
                if (entry == 1) {
                    index += correction;
                } else {
                    index -= correction;
                }
            } else {
                index += direction;
            }
        }
    }

    return index;
}
