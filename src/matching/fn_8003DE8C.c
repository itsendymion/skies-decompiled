typedef signed short s16;

/*
 * Kind/sub match: kinds must be equal; kinds 0x18, 0x1D and 0x1E also
 * require equal subs. Returns 1 on a match, else 0 (the match(k, s)
 * test that battle_command_params_apply_to_actor inlines).
 */
int battle_kind_sub_match(s16 a, s16 b, s16 c, s16 d) {
    if (a != c) {
        goto fail;
    }

    if (a < 0x1D) {
        if (a == 0x18) {
            goto check_secondary;
        }
        goto pass;
    }

    if (a >= 0x1F) {
        goto pass;
    }

check_secondary:
    if (d != b) {
        goto fail;
    }

    return 1;

pass:
    return 1;

fail:
    return 0;
}
