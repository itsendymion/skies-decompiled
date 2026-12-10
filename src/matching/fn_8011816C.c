typedef struct Descriptor {
    char pad_00[0x18];
    void *field_18;
    char pad_1C[4];
    void *field_20;
    void *field_24;
    void *field_28;
} Descriptor;

extern int player_climbing_flag;
extern void collision_list_update_world(Descriptor *descriptor);
extern void field_ship_nearest_target(int zero, void *source, Descriptor *descriptor);

void collision_list_follow_actor(void *source, Descriptor *descriptor) {
    char *bytes;

    bytes = (char *)source;
    if (player_climbing_flag == 0) {
        descriptor->field_18 = bytes + 0x38;
        descriptor->field_20 = bytes + 0x44;
        descriptor->field_24 = 0;
        descriptor->field_28 = 0;
    } else {
        descriptor->field_18 = bytes + 0x38;
        descriptor->field_20 = bytes + 0x44;
        descriptor->field_24 = bytes + 0xB4;
        descriptor->field_28 = bytes + 0xC0;
    }
    collision_list_update_world(descriptor);
    field_ship_nearest_target(0, source, descriptor);
}
