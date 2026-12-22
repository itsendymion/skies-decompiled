typedef signed char s8;

extern void* crew_help_texts[];

void* crew_member_description(s8 index) {
    return crew_help_texts[index];
}
