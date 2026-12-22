typedef signed int s32;
typedef unsigned int u32;

extern u32 event_flag_bits[];
extern char party_member_join_message[];
extern char party_member_leave_message[];

extern void debug_print_compiled_out(const char *format, ...);
extern s32 party_remove_member_with_equipment(s32 index);

void party_member_leave_with_equipment(s32 index)
{
    u32 joined_word;
    int joined_bit;
    u32 slot;
    s32 flag;

    if (index < 0 || index >= 6) {
        debug_print_compiled_out(party_member_join_message);
    }
    slot = index + 0x408;
    joined_word = slot >> 5;
    joined_bit = 1 << (slot & 0x1F);
    flag = event_flag_bits[joined_word] & joined_bit;
    flag = flag != 0;
    if (flag) {
        if (party_remove_member_with_equipment(index) == 0) {
            debug_print_compiled_out(party_member_leave_message);
        }
        event_flag_bits[joined_word] &= ~joined_bit;
        slot = index + 0x402;
        event_flag_bits[slot >> 5] |= 1 << (slot & 0x1F);
    }
}
