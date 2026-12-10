extern unsigned char play_time_os_alarm[];

void fn_802327A8(void* arg0);

/* Cancels the one-second play-time alarm (fn_802327A8 = OSCancelAlarm). */
void play_time_cancel_alarm(void) {
    fn_802327A8(play_time_os_alarm);
}
