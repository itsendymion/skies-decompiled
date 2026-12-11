typedef unsigned char u8;

typedef struct BattleCameraReleaseBodyGlobals {
    u8 pad_00[0x40];
    void *field_40;
    void *field_44;
} BattleCameraReleaseBodyGlobals;

extern BattleCameraReleaseBodyGlobals battle_camera_globals;

int battle_camera_release_body(u8 selector, void *object)
{
    int result = 0;

    switch (selector) {
    case 0:
        if (battle_camera_globals.field_44 == object) {
            battle_camera_globals.field_44 = 0;
            result = 1;
        }
        break;
    case 1:
        if (battle_camera_globals.field_40 == object) {
            battle_camera_globals.field_40 = 0;
            result = 1;
        }
        break;
    }

    return result;
}
