extern int battle_match_dispatch_with_selectors(void *arg0, int arg1, int arg2, int arg3, int arg4, int arg5);

/* Match dispatch with a temporary selector pair (a, b), no node, mode 0. */
int battle_match_dispatch_temporary_selectors(void *arg0, int arg1, int arg2, int arg3) {
    return battle_match_dispatch_with_selectors(arg0, arg1, arg2, arg3, 0, 0);
}
