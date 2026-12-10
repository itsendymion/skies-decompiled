typedef unsigned char u8;

typedef struct Fn8016EE2CNode Fn8016EE2CNode;
typedef struct Fn8016EE2CPayload Fn8016EE2CPayload;

static inline u8 *NodeFlags(Fn8016EE2CNode *node)
{
    return (u8 *)node + 0x18;
}

static inline u8 *NodeState(Fn8016EE2CNode *node)
{
    return (u8 *)node + 0x19;
}

static inline Fn8016EE2CPayload *NodePayload(Fn8016EE2CNode *node)
{
    return *(Fn8016EE2CPayload **)((u8 *)node + 0x24);
}

static inline int PayloadMode(Fn8016EE2CPayload *payload)
{
    return *(int *)payload;
}

extern int reset_in_progress;

extern void node_panel_record_step(Fn8016EE2CPayload *payload);
extern void panel_record_update_corners(Fn8016EE2CPayload *payload);
extern void party_panel_draw_member(Fn8016EE2CPayload *payload);
extern void menu_node_draw_sprite_layers(Fn8016EE2CPayload *payload);
extern void menu_node_free_record(Fn8016EE2CPayload *payload);

void party_panel_node_callback(Fn8016EE2CNode *node)
{
    Fn8016EE2CPayload *payload = NodePayload(node);
    Fn8016EE2CPayload *payload8 =
        (Fn8016EE2CPayload *)((u8 *)payload + 8);

    switch (*NodeState(node)) {
    case 0:
    case 0xFE:
        *NodeState(node) = 1;
    case 1:
        if (reset_in_progress != 0) {
            *NodeState(node) = 0xFF;
            break;
        }
        node_panel_record_step(payload8);
        panel_record_update_corners(payload8);
        if (PayloadMode(NodePayload(node)) == 1) {
            party_panel_draw_member(NodePayload(node));
            menu_node_draw_sprite_layers(NodePayload(node));
        }
        break;
    case 0x64:
        *NodeState(node) = 0xFF;
        break;
    case 0xFF:
        menu_node_free_record(payload);
        *NodeFlags(node) |= 0x40;
        break;
    }
}
