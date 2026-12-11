typedef signed short s16;

typedef struct ShipScriptCommand10SelectAnimationOwner {
    char pad_00[0x1d8];
    void** state;
} ShipScriptCommand10SelectAnimationOwner;

extern void route_object_restart_frame_animation(void* arg0, s16 arg1);

/*
 * Script command 0x10 (actor_message_table): selects entry `argument` of the
 * target's animation value table (route_object_restart_frame_animation). Finishes at once.
 */
int ship_script_command_10_select_animation(ShipScriptCommand10SelectAnimationOwner* owner, void* event) {
    void** state = owner->state;
    int value = *(int*)((char*)event + 0x1c);

    route_object_restart_frame_animation(state[2], (s16)value);
    return 0;
}
