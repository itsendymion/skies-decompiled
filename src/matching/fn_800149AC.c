typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCameraApplyBodyObject {
    u8 pad_00[0x68];
    u32 flags_68;
} BattleCameraApplyBodyObject;

typedef struct BattleCameraApplyBodyGlobals {
    u8 pad_00[0x40];
    BattleCameraApplyBodyObject *primary_40;
    BattleCameraApplyBodyObject *secondary_44;
} BattleCameraApplyBodyGlobals;

extern BattleCameraApplyBodyGlobals battle_camera_globals;
extern void battle_camera_apply_view_with_shake(BattleCameraApplyBodyObject *object, BattleCameraApplyBodyGlobals *globals);

void battle_camera_apply_body(void)
{
    BattleCameraApplyBodyGlobals *globals = &battle_camera_globals;

    if (globals->primary_40 != 0) {
        battle_camera_apply_view_with_shake(globals->primary_40, globals);
        if (globals->primary_40->flags_68 & 0x04000000) {
            if (battle_camera_globals.secondary_44 != 0) {
                *battle_camera_globals.secondary_44 = *globals->primary_40;
            }
        }
    } else if (globals->secondary_44 != 0) {
        battle_camera_apply_view_with_shake(globals->secondary_44, globals);
    }
}
