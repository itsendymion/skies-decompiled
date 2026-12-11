typedef int s32;

typedef struct RouteCommandPublishKind2Record {
    s32 kind_00;
    s32 value_04;
    float value_08;
    float value_0c;
    float value_10;
    float value_14;
    float value_18;
    float value_1c;
} RouteCommandPublishKind2Record;

extern RouteCommandPublishKind2Record placement_command_block;

/* Publish a kind-2 route command in placement_command_block: value and six floats. */
void route_command_publish_kind2(s32 value, float a, float b, float c, float d, float e, float f) {
    placement_command_block.kind_00 = 2;
    placement_command_block.value_04 = value;
    placement_command_block.value_08 = a;
    placement_command_block.value_0c = b;
    placement_command_block.value_10 = c;
    placement_command_block.value_14 = d;
    placement_command_block.value_18 = e;
    placement_command_block.value_1c = f;
}
