typedef int s32;

typedef struct Struct801C6308 {
    char pad_00[0x44];
    s32 field_44;
    char pad_48[0x3C];
    struct Struct801C6308 *next_84;
} Struct801C6308;

extern Struct801C6308 *loader_list;

void loader_step_aklz(Struct801C6308 *arg0);

#pragma optimize_for_size on
/*
 * Cancels a file loader (mode 1 makes loader_step_aklz cancel the transfer and
 * finish) and unlinks it from the active list; returns 1.
 */
s32 loader_cancel(Struct801C6308 *arg0) {
    Struct801C6308 *current;
    Struct801C6308 *next;

    arg0->field_44 = 1;
    loader_step_aklz(arg0);

    current = loader_list;
    if (current != 0) {
        if (current == arg0) {
            loader_list = current->next_84;
        } else {
            do {
                next = current->next_84;
                if (next == arg0) {
                    current->next_84 = arg0->next_84;
                    break;
                }
                current = next;
            } while (next != 0);
        }
    }

    return 1;
}
#pragma optimize_for_size reset
