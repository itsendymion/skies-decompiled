typedef signed short s16;
typedef unsigned char u8;

int battle_character_attachment_object(void *owner, s16 selector, void **output)
{
    u8 *state;
    void *candidate;
    void *entry;
    int found;

    state = *(u8 **)(*(u8 **)((u8 *)owner + 0x24) + 0x4C);

    switch (selector) {
    case 1:
        candidate = *(void **)(state + 0x1E0);
        if (candidate == 0) {
            goto not_found;
        }
        entry = candidate;
        found = 1;
        break;
    case 2:
        candidate = *(void **)(state + 0x1E4);
        if (candidate == 0) {
            goto not_found;
        }
        entry = candidate;
        found = 1;
        break;
    default:
not_found:
        found = 0;
        break;
    }

    if (found != 0) {
        *output = *(void **)((u8 *)entry + 0x24);
        return 1;
    }

    return 0;
}
