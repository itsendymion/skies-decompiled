typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800149ACObject {
    u8 pad_00[0x68];
    u32 flags_68;
} Fn800149ACObject;

typedef struct Fn800149ACGlobals {
    u8 pad_00[0x40];
    Fn800149ACObject *primary_40;
    Fn800149ACObject *secondary_44;
} Fn800149ACGlobals;

extern Fn800149ACGlobals battle_camera_globals;
extern void battle_camera_apply_view_with_shake(Fn800149ACObject *object, Fn800149ACGlobals *globals);

void battle_camera_apply_body(void)
{
    Fn800149ACGlobals *globals = &battle_camera_globals;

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
