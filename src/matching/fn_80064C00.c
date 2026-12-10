typedef unsigned char u8;

typedef struct CallbackPayload CallbackPayload;
typedef struct CallbackNode CallbackNode;
typedef struct SharedTransform SharedTransform;

extern SharedTransform *battle_cut_record;
extern const float lbl_803488F0;

void battle_command_init_pos_task(CallbackNode *node)
{
    CallbackPayload *payload =
        *(CallbackPayload **)((u8 *)node + 0x24);

    switch (*((u8 *)node + 0x19)) {
    case 0:
        break;
    case 2:
        goto set_flag;
    default:
        goto done;
    }

    *(float *)((u8 *)battle_cut_record + 0x08) =
        *(float *)((u8 *)payload + 0x14);
    *(float *)((u8 *)battle_cut_record + 0x14) =
        *(float *)((u8 *)payload + 0x14);
    *(float *)((u8 *)battle_cut_record + 0x0C) =
        *(float *)((u8 *)payload + 0x18);
    *(float *)((u8 *)battle_cut_record + 0x18) =
        *(float *)((u8 *)payload + 0x18);
    *(float *)((u8 *)battle_cut_record + 0x10) =
        *(float *)((u8 *)payload + 0x1C);
    *(float *)((u8 *)battle_cut_record + 0x1C) =
        *(float *)((u8 *)payload + 0x1C);
    *(float *)((u8 *)battle_cut_record + 0x0C) = lbl_803488F0;
    *(float *)((u8 *)battle_cut_record + 0x20) =
        *(float *)((u8 *)payload + 0x18);
    *((u8 *)node + 0x19) = 2;

set_flag:
    *((u8 *)node + 0x18) |= 0x40;

done:
    return;
}
