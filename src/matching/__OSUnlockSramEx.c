extern int fn_80236EA4(int commit, unsigned int offset);

int __OSUnlockSramEx(int commit) {
    return fn_80236EA4(commit, 0x14);
}
