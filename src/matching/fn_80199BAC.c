/* Stores a float pair at record +0x04/+0x08 (node payload +0x0C/+0x10
 * when the record is payload + 8).
 */
void panel_record_set_position(float *arg0, float arg1, float arg2) {
    arg0[1] = arg1;
    arg0[2] = arg2;
}
