#ifndef EFFECTS_H
#define EFFECTS_H

/* Purpose: Plays "Womp womp" sound (Asynchronous/Condition-based) */
void play_ball_drain_effect();                      /* [cite: 82, 294] */

/* Purpose: Plays high-pitched ping (Condition-based: Bumper Hit) */
void play_score_ping_effect();                      /* [cite: 82, 294] */

/* Purpose: Plays "Wooosh" sound (Asynchronous: Key Pressed) */
void play_paddle_raise_effect();                    /* [cite: 82, 294] */

#endif