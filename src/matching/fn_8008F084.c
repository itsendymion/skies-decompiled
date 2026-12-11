typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleCommandStartAfterimageNested {
    u8 pad_000[0x154];
    s32 value_154;
} BattleCommandStartAfterimageNested;

typedef struct BattleCommandStartAfterimageResource {
    u8 pad_00[0x08];
    s32 value_08;
    u8 pad_0C[0x28];
    float vector_34[3];
    u8 pad_40[0x04];
    u8 flag_44;
    u8 pad_45[0x07];
    BattleCommandStartAfterimageNested* nested_4C;
} BattleCommandStartAfterimageResource;

typedef struct BattleCommandStartAfterimageDescriptor {
    u8 pad_00[0x24];
    BattleCommandStartAfterimageResource* resource_24;
} BattleCommandStartAfterimageDescriptor;

typedef struct BattleCommandStartAfterimageOwner {
    u8 pad_00[0x0C];
    void* value_0C;
} BattleCommandStartAfterimageOwner;

typedef struct BattleCommandStartAfterimagePayload {
    BattleCommandStartAfterimageDescriptor* descriptor_00;
    void* owner_value_04;
    s32 nested_value_08;
    u8 pad_0C[0x04];
    s32 resource_value_10;
    u8 pad_14[0x28];
    float vector_3C[3];
    u8 pad_48[0x04];
    u8 flag_4C;
} BattleCommandStartAfterimagePayload;

typedef struct BattleCommandStartAfterimageWrapper {
    u8 pad_00[0x24];
    BattleCommandStartAfterimagePayload* payload_24;
} BattleCommandStartAfterimageWrapper;

extern s32 battle_command_params_apply_to_actor(void* owner_value, BattleCommandStartAfterimageNested* nested);
extern BattleCommandStartAfterimageWrapper* battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(BattleCommandStartAfterimagePayload** payload, s32 size, s32 mode);
extern void battle_afterimage_command_task(void);

s32 battle_command_start_afterimage(BattleCommandStartAfterimageOwner* owner,
                 BattleCommandStartAfterimageDescriptor* descriptor) {
    BattleCommandStartAfterimageResource* resource = descriptor->resource_24;
    BattleCommandStartAfterimageNested* nested = resource->nested_4C;
    void* owner_value = owner->value_0C;
    BattleCommandStartAfterimageWrapper* wrapper;
    BattleCommandStartAfterimagePayload* payload;

    if (battle_command_params_apply_to_actor(owner_value, nested) != 0) {
        wrapper = battle_task_node_create_counted(battle_afterimage_command_task);
        arena_allocate_filled(&wrapper->payload_24, 0x100, 0);
        payload = wrapper->payload_24;
        payload->descriptor_00 = descriptor;
        payload->owner_value_04 = owner_value;
        payload->nested_value_08 = nested->value_154;
        payload->resource_value_10 = resource->value_08;
        payload->vector_3C[0] = resource->vector_34[0];
        payload->vector_3C[1] = resource->vector_34[1];
        payload->vector_3C[2] = resource->vector_34[2];
        payload->flag_4C = resource->flag_44;
    } else {
        return 0;
    }
    return 1;
}
