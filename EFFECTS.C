#include "EFFECTS.H"
#include "PSG.H"
#include "NOTES.H"

/*
 * Sound follows the Yamaha YM2149 Application Manual (your local PDF):
 *  - Tone: R0-R5; mixer: R7; amplitude: R8-R10 (M bit = use envelope).
 *  - Envelope: R11-R12 period, R13 shape (writing R13 restarts the envelope).
 * Note pitches use the manual's "Applications for Music" table (see NOTES.H).
 */
/* Channel C (manual's third channel): music uses A and B */
#define CHANNEL 2

/*from the game spcification*/
/* Purpose: Plays "Womp" sound (Asynchronous/Condition-based) */
void play_ball_drain_effect(void) {
    set_tone(CHANNEL, A2);
    set_volume(CHANNEL, 16); 
    set_envelope(0, 0x5000);
    enable_channel(CHANNEL, 1, 0);

}

/* Purpose: Plays high-pitched ping (Condition-based: Bumper Hit) */
void play_score_ping_effect(void) {
    set_tone(CHANNEL, A8);
    set_volume(CHANNEL, 16); 
    set_envelope(0, 0x1000); /* longer ring so the high pitch is clearly heard */
    enable_channel(CHANNEL, 1, 0);
}     

/* Purpose: Plays "Wooosh" sound (Asynchronous: Key Pressed) */
void play_paddle_raise_effect(void) {
    /*
     * Whoosh: YM2149 noise generator into channel C, envelope decay (shape 0).
     * R6 = noise period (larger value = lower / softer hiss; ~8-18 works for "air").
     */
    set_noise(17);
    set_volume(CHANNEL, 16); 
    set_envelope(0, 0x0800); /* envelope period: longer = slower fade */
    enable_channel(CHANNEL, 0, 1);
}
