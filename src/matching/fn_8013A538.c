typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern u8 *ship_party_record(void);

/* Byte +0x7E of a valid party member's stats block, or -1. */
static inline s32 member_allowance(s32 slot)
{
    s32 found;
    s32 allowance;
    s8 *stats;

    stats = (s8 *)(ship_party_record() + 0x238);
    allowance = -1;
    found = 0;
    if (stats != 0 && slot >= 0 && slot < 5 && stats[slot * 0x22 + 0x74] >= 0) {
        found = 1;
    }
    if (found != 0) {
        allowance = stats[slot * 0x22 + 0x7E];
    }
    return allowance;
}

static inline s32 row_cost(s8 *row)
{
    s32 cost = 100;

    if (row != 0) {
        cost = row[0x1F] + row[0x20];
    }
    return cost;
}

/* Per-row cost from a valid party member's +0x298 record, else 100. */
static inline s32 member_cost(s32 slot)
{
    s32 found;
    s32 cost;
    s8 *base;
    s8 *stats;

    cost = 100;
    base = (s8 *)ship_party_record();
    stats = base + 0x238;
    found = 0;
    if (stats != 0 && slot >= 0 && slot < 5 && stats[slot * 0x22 + 0x74] >= 0) {
        found = 1;
    }
    if (found != 0) {
        cost = row_cost(base + slot * 0x22 + 0x298);
    }
    return cost;
}

static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = (s8 *)ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

s32 ship_command_bound_selection(s32 slot, s32 start, s32 value, s32 adjustment, s32 budget)
{
    s32 allowance;
    s32 cost;
    s32 count;
    s32 limit;
    s32 result;
    s32 sum;
    s32 clamped;
    s32 rows;
    s32 unit;
    s32 funds;

    allowance = member_allowance(slot);
    cost = member_cost(slot);
    count = party_count();

    limit = count * 2;
    if (start < 0 || allowance < 0 || limit <= 0) {
        result = value;
    } else {
        result = limit - 1;
        if (start + allowance < result) {
            result = start + allowance;
        }
        sum = value + adjustment;
        sum = sum > 0 ? sum : 0;
        if (sum < result) {
            result = sum;
        }
        if (result < start || result >= limit) {
            result = value;
        }
    }

    count = party_count();
    clamped = result;
    if (result > count - 1) {
        clamped = count - 1;
    }
    rows = clamped - start + 1;
    if (rows < 0) {
        rows = 0;
    }
    /* Branchless clamps of negative amounts to zero. */
    funds = budget & ~(budget >> 31);
    unit = cost & ~(cost >> 31);
    if (unit * rows > funds) {
        result = start + funds / unit - 1;
    }
    return result;
}
