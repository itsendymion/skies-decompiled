typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MessageWindowStateRevealTextController {
    u8 pad_00[8];
    u32 flags_08;
} MessageWindowStateRevealTextController;

typedef struct MessageWindowStateRevealTextObject {
    u16 flags_00;
    s16 mode_02;
    u8 pad_04[0x32];
    s16 limit_36;
    s16 index_38;
    s16 delay_3A;
} MessageWindowStateRevealTextObject;

typedef struct Fn8010D280Event Fn8010D280Event;

extern MessageWindowStateRevealTextController *pad_record_table[];
extern s32 active_pad_index;
extern Fn8010D280Event *field_record_find_lowest(s32 kind, s32 id);
extern s32 message_window_take_posted(MessageWindowStateRevealTextObject *object, Fn8010D280Event *event);
extern s32 message_window_show_up_to(MessageWindowStateRevealTextObject *object, s16 index);
extern MessageWindowStateRevealTextObject *message_window_to_draw;

s32 message_window_state_reveal_text(MessageWindowStateRevealTextObject *object)
{
    s32 result = 3;

    switch (object->mode_02) {
    case 0:
        {
            Fn8010D280Event *event;
            if ((event = field_record_find_lowest(5, 0)) != 0) {
                result = message_window_take_posted(object, event);
                if ((s8)result < 0) {
                    result = 3;
                }
            } else {
                result = 3;
            }
        }
        break;
    case 1:
        if ((object->flags_00 & 0x1000) == 0) {
            if ((pad_record_table[active_pad_index]->flags_08 & 0x300) != 0) {
                object->flags_00 |= 0x20;
            }
        }

        if (object->index_38 < object->limit_36) {
            if ((object->flags_00 & 0x20) != 0) {
                do {
                    object->index_38++;
                    {
                        u16 status = (u16)message_window_show_up_to(object, object->index_38);
                        if ((status & 0x12C0) != 0) {
                            goto done;
                        }
                    }
                } while (object->limit_36 > object->index_38);
            } else {
                object->delay_3A--;
                if (object->delay_3A <= 0) {
                    s32 mask = -0x2C1;

                    object->index_38++;
                    {
                        u16 status;
                        do {
                            status = (u16)(message_window_show_up_to(object, object->index_38) & mask);
                            if (status != 0) {
                                object->index_38++;
                            }
                        } while (status != 0);
                    }

                    if (object->limit_36 < object->index_38) {
                        object->index_38 = object->limit_36;
                    }
                }
            }
        } else {
            switch (object->mode_02) {
            case 0:
                object->mode_02 = 0;
                break;
            case 1:
                object->mode_02 = 0;
                break;
            default:
                break;
            }
        }
        break;
    default:
        break;
    }

done:
    if ((s8)result == 3 && (object->flags_00 & 0x48) != 0) {
        result = 4;
    }
    message_window_to_draw = object;
    return result;
}
