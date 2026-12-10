typedef unsigned char u8;

extern void *player_actor;
extern int field_fog_enabled;
extern void route_task_release(void *object);

void player_present_flag_task(void *object)
{
    u8 *bytes = (u8 *)object;

    switch (bytes[0x19]) {
    case 0:
    case 0xFE:
        if (player_actor != 0) {
            field_fog_enabled = 1;
            bytes[0x19] = 1;
        }
        break;
    case 0xFF:
        route_task_release(object);
        break;
    case 1:
        break;
    }
}
