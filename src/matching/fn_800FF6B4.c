typedef signed int s32;
typedef unsigned int u32;

extern u32 event_flag_bits[];
extern char party_member_join_message[];

extern void debug_print_compiled_out(const char *format, ...);
extern void party_add_member_with_defaults(s32 index);
extern void party_add_member(s32 index);

void party_member_join(s32 index)
{
    u32 seen_bit;
    u32 joined_word;
    u32 seen_word;
    u32 joined_bit;
    s32 flag;
    u32 slot;

    if (index < 0 || index >= 6) {
        debug_print_compiled_out(party_member_join_message);
    }
    slot = index + 0x408;
    joined_word = slot >> 5;
    joined_bit = 1 << (slot & 0x1F);
    flag = (event_flag_bits[joined_word] & joined_bit) != 0;
    if (!flag) {
        slot = index + 0x402;
        seen_word = slot >> 5;
        seen_bit = 1 << (slot & 0x1F);
        flag = (event_flag_bits[seen_word] & seen_bit) != 0;
        if (!flag) {
            party_add_member_with_defaults(index);
        } else {
            party_add_member(index);
        }
        event_flag_bits[joined_word] |= joined_bit;
        event_flag_bits[seen_word] |= seen_bit;
    }
}
