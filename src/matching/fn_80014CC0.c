extern int current_battle_phase;

/* Returns 1 when the actor state mode (+0x24 -> +0x4C -> +0x06) is
   0x1A..0x1C during battle mode 7 (current_battle_phase), else 0. */
int battle_test_action_modes_in_mode7(void *arg0) {
    void *ptr = *(void **)((char *)arg0 + 0x24);
    short value = *(short *)((char *)*(void **)((char *)ptr + 0x4c) + 0x6);

    switch (value) {
    case 0x1a:
    case 0x1b:
    case 0x1c:
        if (current_battle_phase == 7) {
            return 1;
        }
        break;
    }

    return 0;
}
