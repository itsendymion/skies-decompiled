/*
 * Stores a loader entry's buffer slot (+0x4C). Callers pass the address
 * of a result word and a third argument that is ignored.
 */
void stepped_loader_set_result(int *arg0, int arg1) {
    arg0[0x13] = arg1;
}
