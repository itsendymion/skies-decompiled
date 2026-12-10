typedef unsigned int u32;

u32 menu_mask_next_enabled(u32 mask, int direction, int current, int unused, int limit)
{
    u32 initial_active;
    int initial_candidate;

    initial_candidate = current + direction;
    initial_active = mask & (1U << initial_candidate);

    initial_active = (u32)(-initial_active | initial_active) >> 31;
    if (initial_active != 0) {
        return initial_candidate;
    }

    if (direction > 0) {
        u32 active;
        int candidate;
        int index;

        index = current;
        while (index < limit) {
            candidate = current + direction * ((index - current) + 1);
            active = mask & (1U << candidate);
            active = (u32)(-active | active) >> 31;
            if (active != 0) {
                return candidate;
            }
            index++;
        }
        if (index < limit) {
            return mask;
        }
        index = 0;
        while (index < current) {
            if (mask & (1U << (index * direction))) {
                return index;
            }
            index++;
        }
        if (index >= current) {
            return current;
        }
        return mask;
    }

    {
        u32 active;
        int candidate;
        int index;

        index = current;
        while (index > 0) {
            candidate = current + direction * ((current - index) + 1);
            active = mask & (1U << candidate);
            active = (u32)(-active | active) >> 31;
            if (active != 0) {
                return candidate;
            }
            index--;
        }
        if (index > 0) {
            return mask;
        }
        index = limit;
        while (index > current) {
            if (mask & (1U << index)) {
                return index;
            }
            index--;
        }
        if (index <= current) {
            return current;
        }
        return mask;
    }
}
