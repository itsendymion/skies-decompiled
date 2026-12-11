typedef int s32;

typedef struct RouteCommandPublishKind1Record {
    s32 kind_00;
    s32 value_04;
    float value_08;
    float value_0c;
    float value_10;
    float value_14;
    float value_18;
    float value_1c;
} RouteCommandPublishKind1Record;

extern RouteCommandPublishKind1Record placement_command_block;
extern const float lbl_80349E90;

/*
 * Publish a kind-1 route command in placement_command_block: value and four floats; float
 * slots +0x14 and +0x1C get the unset default lbl_80349E90 (FLT_MAX).
 */
void route_command_publish_kind1(s32 value, float a, float b, float c, float d) {
    placement_command_block.kind_00 = 1;
    placement_command_block.value_04 = value;
    placement_command_block.value_08 = a;
    placement_command_block.value_0c = b;
    placement_command_block.value_10 = c;
    placement_command_block.value_14 = lbl_80349E90;
    placement_command_block.value_18 = d;
    placement_command_block.value_1c = lbl_80349E90;
}
