/*
File Name: SCORE.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the logic for chaning game score

*/

#include "SCORE.H"

void score_add(Score *score, UINT16 points) {
    score->value += points;
}

void score_reset(Score *score) {
    score->value = 0;
}

/* caps score to match display */
void update_score_display(Score *score) {
    if (score->value > 999999) {
        score->value = 999999;
    }
}