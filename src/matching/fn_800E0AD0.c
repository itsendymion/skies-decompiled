/* Route threshold compare: 1 when value > 0 and value >= threshold (mode 0)
   or value > threshold (mode 1). mode is the id direction, value its tens
   digit (see route_threshold_compare_own). */
int route_threshold_compare(int mode, int value, int threshold) {
    int result = 0;

    if (value > 0) {
        if ((mode == 0 && value >= threshold) || (mode == 1 && value > threshold)) {
            result = 1;
        }
    }

    return result;
}
