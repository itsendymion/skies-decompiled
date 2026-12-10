typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef u8 Fn800986C8SourceRecord[0x180];
typedef u8 Fn800986C8DestinationRecord[0xB4];

extern s32 effect_transition_instance_count;
extern Fn800986C8DestinationRecord *effect_transition_next_instance;
extern void *memset(void *destination, int value, unsigned long size);

void effect_instances_attach(u8 *context,
                 Fn800986C8SourceRecord *source,
                 s32 count) {
    Fn800986C8DestinationRecord *destination = effect_transition_next_instance;
    s32 index = 0;
    s32 one = 1;

    *(u32 *)context = one;
    *(s32 *)(context + 0xBB08) = count;
    *(Fn800986C8DestinationRecord **)(context + 0xBB0C) = destination;
    effect_transition_next_instance += count;
    effect_transition_instance_count += count;

    while (index < count) {
        if (*(s32 *)source != 0) {
            memset(destination, 0, sizeof(*destination));
            *(void **)((u8 *)destination + 0x4) = (u8 *)source + 0x4;
            *(u16 *)destination = one;
            *(f32 *)((u8 *)destination + 0x8C) =
                *(f32 *)((u8 *)source + 0x178);
            *(f32 *)((u8 *)destination + 0x90) =
                *(f32 *)((u8 *)source + 0x17C);
        }
        index++;
        destination++;
        source++;
    }
}
