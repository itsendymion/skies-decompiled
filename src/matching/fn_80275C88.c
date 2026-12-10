#include "channel_apply_inline.h"

void fn_80275C88(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x20000000ULL, (char *)state + 0x338, 0x100);
}
