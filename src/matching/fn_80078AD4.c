typedef struct BattleMessageBannerTextState {
    unsigned char pad_00[0x0B];
    char message[0x11];
} BattleMessageBannerTextState;

extern BattleMessageBannerTextState *battle_log_message;

void battle_message_banner_text(char *arg0) {
    int length;
    int first_padding;
    int second_padding;
    int index;
    char *destination;

    length = 0;
    while (length < 0x12) {
        if (((signed char *)arg0)[length] == 0) {
            break;
        }
        length += 2;
    }

    first_padding = (0x10 - length) / 2;
    second_padding = 0x10 - length - first_padding;
    destination = battle_log_message->message;

    index = 0;
    while (index < first_padding) {
        *destination++ = 0x20;
        index++;
    }

    index = 0;
    while (index < length) {
        *destination++ = *arg0++;
        index++;
    }

    index = 0;
    while (index < second_padding) {
        *destination++ = 0x20;
        index++;
    }
    *destination = 0;
}
