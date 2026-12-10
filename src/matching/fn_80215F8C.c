/* Resource-ready query stub: always reports ready (1). Callers such as the credits
 * task ending_credits therefore never wait on it. */
int audio_stream_always_ready(void) {
    return 1;
}
