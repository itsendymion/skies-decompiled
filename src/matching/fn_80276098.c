#include "channel_apply_inline.h"

void fn_80276098(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x08000000ULL, (char *)state + 0x2A8, 0x010);
}
