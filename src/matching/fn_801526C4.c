typedef signed int s32;

extern void ship_effect_slot_bind(s32, s32, s32, s32, s32, s32,
                        s32, s32, s32, s32, s32, s32);

void ship_display_worker_preset(s32 object, s32 first, s32 second)
{
    ship_effect_slot_bind(object, 0, 1, first, 0, second,
                0, 0x891C, 0x76C0, 0, 0, 0);
}
