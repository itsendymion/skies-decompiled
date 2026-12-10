typedef signed int s32;

extern void *route_owners[2];
extern void ship_effect_slot_enable(void *object, s32 first, s32 second, s32 third,
                        s32 fourth);

void ship_route_owner_forward_command(void *unused, float *values) {
    ship_effect_slot_enable(
        (char *)route_owners[(s32)values[0]] + 0x604,
        (s32)values[1],
        (s32)values[2],
        (s32)values[3],
        (s32)values[4]);
}
