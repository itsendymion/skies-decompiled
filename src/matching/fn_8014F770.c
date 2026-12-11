typedef signed char s8;
typedef unsigned short u16;

typedef struct ShipCellsFindChangeBoundariesSelf {
    char pad_00[0x14];
    s8 samples[0x81];
    char pad_95[1];
    u16 mode;
    u16 first;
    u16 second;
    u16 third;
    u16 fourth;
} ShipCellsFindChangeBoundariesSelf;

/*
 * Scans 129 byte samples for value changes and records up to four
 * boundaries (two non-zero runs) and a mode (1 = one run, 2 = two).
 */
void ship_cells_find_change_boundaries(ShipCellsFindChangeBoundariesSelf *self) {
    int i;
    int transitions;
    s8 current;
    s8 previous;
    s8 *sample;

    self->mode = 0;
    self->first = 0;
    self->second = 0;
    self->third = 0;
    self->fourth = 0;

    transitions = 0;
    /* so sample 0 always counts as a change unless it is -1 */
    previous = -1;
    sample = self->samples;

    for (i = 0; i < 0x81; i++) {
        current = *sample;

        if (previous != current) {
            switch (transitions) {
                case 0:
                    if (current != 0) {
                        self->first = i;
                        transitions++;
                    }
                    break;
                case 1:
                    self->second = i;
                    self->mode = 1;
                    transitions++;
                    break;
                case 2:
                    self->third = i;
                    transitions++;
                    break;
                case 3:
                    self->fourth = i;
                    self->mode = 2;
                    transitions++;
                    break;
            }
        }

        previous = current;
        sample++;
    }
}
