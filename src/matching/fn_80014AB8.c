typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCameraInstallBodyObject {
    u8 pad_00[0x68];
    u32 flags_68;
} BattleCameraInstallBodyObject;

typedef struct BattleCameraInstallBodyGlobals {
    u8 pad_00[0x40];
    BattleCameraInstallBodyObject *primary_40;
    BattleCameraInstallBodyObject *secondary_44;
    u8 pad_48[0x40];
    u8 data_88[0x17C];
} BattleCameraInstallBodyGlobals;

extern BattleCameraInstallBodyGlobals battle_camera_globals;
extern void render_camera_set_defaults(void *object);
extern void *memset(void *destination, int value, unsigned int size);

void battle_camera_install_body(u8 selector, BattleCameraInstallBodyObject *object)
{
    if (object != 0) {
        render_camera_set_defaults(object);
    }

    switch (selector) {
    case 0:
        if (battle_camera_globals.secondary_44 != 0) {
            battle_camera_globals.secondary_44->flags_68 |= 0x20000000U;
        }
        battle_camera_globals.secondary_44 = object;
        break;
    case 1:
        if (battle_camera_globals.primary_40 != 0) {
            battle_camera_globals.primary_40->flags_68 |= 0x20000000U;
        }
        battle_camera_globals.primary_40 = object;
        memset(battle_camera_globals.data_88, 0, sizeof(battle_camera_globals.data_88));
        break;
    case 2:
        if (battle_camera_globals.primary_40 != 0) {
            battle_camera_globals.primary_40->flags_68 |= 0x20000000U;
        }
        break;
    }
}
