/*
File Name: COND.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the condition-based events functions for resolving collisions, scoring, and game over.
*/

#include "COND.H"
#include "SCORE.H"
#include "EFFECTS.H"

/* 
    Parameters:
        x1, y1 - the position of the first object (for example the ball)
        w1, h1 - the width and height of the first object
        x2, y2 - the position of the second object (for example the paddle)
        w2, h2 - the width and height of the second object
    
    Purpose:
        1. x1 < (x2 + w2) = object 1's left is to the left of object  2's right
        2. (x1 + w1) > x2 = object 1's right is to the right of object 2's left
        3. y1 < (y2 + h2) = object 1's top is above object 2's bottom
        4. (y1 + h1) > y2 = object 1's bottom is below object 2's top
        If all 4 are true, then there is a overlap. So there is a collision.
    
    Returns:
        1 if there is an overlap, 0 otherwise
*/
int check_collision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return (x1 < (x2 + w2) && (x1 + w1) > x2 && y1 < (y2 + h2) && (y1 + h1) > y2);
}


/* 
    checks for overlap between the ball and all the walls. If a collision occurs, 
    it updates the balls position and reverses its velocity based on the wall it hits.
*/
void check_wall_collisions(Model *model) {
    /* Wall Collisions */
    /* left wall and top wall corner collision (wall 1 and 0)*/
    if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[1].x, model->walls[1].y, model->walls[1].width, model->walls[1].height) && 
        check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[0].x, model->walls[0].y, model->walls[0].width, model->walls[0].height)) {
                            
            model->ball.vx = -model->ball.vx;
            model->ball.vy = -model->ball.vy;
            model->ball.x = model->walls[1].x + model->walls[1].width + 1; /* places ball opposite direction from wall so no longer overlapping */
            model->ball.y = model->walls[0].y + model->walls[0].height + 1;

    /*Bottom left corner collision (wall 1 and 5)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[1].x, model->walls[1].y, model->walls[1].width, model->walls[1].height) &&
            check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[5].x, model->walls[5].y, model->walls[5].width, model->walls[5].height)) {

            model->ball.vx = -model->ball.vx;
            model->ball.vy = -model->ball.vy;
            model->ball.x = model->walls[1].x + model->walls[1].width + 1; /* places ball opposite direction from wall so no longer overlapping */
            model->ball.y = model->walls[5].y - BALL_HEIGHT - 1;

    /*Bottom right corner collision (wall 2 and 6)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[2].x, model->walls[2].y, model->walls[2].width, model->walls[2].height) &&
            check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[6].x, model->walls[6].y, model->walls[6].width, model->walls[6].height)) {
                
            model->ball.vx = -model->ball.vx;
            model->ball.vy = -model->ball.vy; 
            model->ball.x = model->walls[2].x - BALL_WIDTH - 1; /* places ball opposite direction from wall so no longer overlapping */
            model->ball.y = model->walls[6].y - BALL_HEIGHT - 1;

    /* rebound zone in the top right corner of launch lane (wall 7)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[7].x, model->walls[7].y, model->walls[7].width, model->walls[7].height)) {
            model->ball.vx = -10;
            model->ball.vy = 0;
            model->ball.x = model->walls[7].x - BALL_WIDTH - 1; /* places ball 1 pixel to the left of the triangle */
            model->ball.y = 12; /* places it y = 12 so ball slides over wall 2 and 3*/

    /* top wall collision (wall 0)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[0].x, model->walls[0].y, model->walls[0].width, model->walls[0].height)) { 
            model->ball.vy = -model->ball.vy;
            model->ball.y = model->walls[0].y + model->walls[0].height + 1; /* places ball opposite direction from wall so no longer overlapping */
    
    /* left wall collision (wall 1)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[1].x, model->walls[1].y, model->walls[1].width, model->walls[1].height)) {  
            model->ball.vx = -model->ball.vx;
            model->ball.x = model->walls[1].x + model->walls[1].width + 1; /* places ball opposite direction from wall so no longer overlapping */
    
    /* right wall collision (wall 2)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[2].x, model->walls[2].y, model->walls[2].width, model->walls[2].height)) {
            model->ball.vx = -model->ball.vx;
            model->ball.x = model->walls[2].x - BALL_WIDTH - 1; /* places ball opposite direction from wall so no longer overlapping */
    
    /* launch lane left wall collision (wall 3)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[3].x, model->walls[3].y, model->walls[3].width, model->walls[3].height)) {
            model->ball.vx = -model->ball.vx;
            model->ball.x = model->walls[3].x + model->walls[3].width + 1; /* places ball opposite direction from wall so no longer overlapping */
    
    /* launch lane right wall collision (wall 4)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[4].x, model->walls[4].y, model->walls[4].width, model->walls[4].height)) {
            model->ball.vx = -model->ball.vx;
            model->ball.x = model->walls[4].x - BALL_WIDTH - 1; /* places ball opposite direction from wall so no longer overlapping */
    
    /*horizontal wall to the left of the left paddle (wall 5)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[5].x, model->walls[5].y, model->walls[5].width, model->walls[5].height)) {
            /* slows the horizontal velocity so it does not get stuck in a bouncing loop */
            if (model->ball.vx >= 0) {
                model->ball.vx -= 1; 
            }
            if (model->ball.vx <= 0) {
                model->ball.vx += 1; 
            }

            /* in case the ball gets stuck bouncing up and down on the floor */
            if (model->ball.vx == 0 && model->ball.vy <= 2) {
                model->ball.vx = 4;   /* push to the right */
                model->ball.vy = -10;
            } else {
                model->ball.vy = -model->ball.vy - 3;
            }

            model->ball.y = model->walls[5].y - BALL_HEIGHT - 1;  /* sets the ball away from the floor so they are not overlapping*/

    /*horizontal wall to the right of the right paddle (wall 6)*/
    } else if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->walls[6].x, model->walls[6].y, model->walls[6].width, model->walls[6].height)) {
            /* slows the horizontal velocity so it does not get stuck in a bouncing loop */
            if (model->ball.vx >= 0) {
                model->ball.vx -= 1; 
            }
            if (model->ball.vx <= 0) {
                model->ball.vx += 1; 
            }

            /* in case the ball gets stuck bouncing up and down on the floor */
            if (model->ball.vx == 0 && model->ball.vy <= 2) {
                model->ball.vx = -4;   /* push to the left */
                model->ball.vy = -10;
            } else {
                model->ball.vy = -model->ball.vy - 3;
            }

            model->ball.y = model->walls[6].y - BALL_HEIGHT - 1;  /* sets the ball away from the floor so they are not overlapping*/
    }
}

/* 
    checks for overlap between the ball and all the bumpers. If a collision occurs, 
    it adds the bumper's point value to the score and updates the balls position and 
    reverses its velocity based on where the ball hit the bumper.
*/
void check_bumper_collisions(Model *model) {
    int i;
    int ball_centre_x, ball_centre_y, bump_centre_x, bump_centre_y;
    int dist_x, dist_y, pos_dist_x, pos_dist_y, overlap_x, overlap_y;
    static int bumper_was_colliding[NUM_BUMPERS] = {0};
    int is_colliding;

    /* Bumper collisions */
    for (i = 0; i < NUM_BUMPERS; i++) {
        is_colliding = check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->bumpers[i].x, model->bumpers[i].y, BUMPER_WIDTH, BUMPER_HEIGHT);

        if (is_colliding) {
            /* Trigger only when entering collision to avoid repeated ping/score every frame. */
            if (!bumper_was_colliding[i]) {
                score_add(&model->score, model->bumpers[i].value);
                play_score_ping_effect();
                bumper_was_colliding[i] = 1;
            }

            /* get the centres of both ball and bumper to determine the direction of the collision */
            ball_centre_x = model->ball.x + (BALL_WIDTH / 2);
            ball_centre_y = model->ball.y + (BALL_HEIGHT / 2);
            bump_centre_x = model->bumpers[i].x + (BUMPER_WIDTH / 2);
            bump_centre_y = model->bumpers[i].y + (BUMPER_HEIGHT / 2);

            /* calculate the distance between centres because dist_X > 0 means ball is to the right and dist_y > 0 ball is below*/
            dist_x = ball_centre_x - bump_centre_x;
            dist_y = ball_centre_y - bump_centre_y;

            /* take the positive distance */
            if (dist_x > 0) {
                pos_dist_x = dist_x;
            } else {
                pos_dist_x = -dist_x;
            }

            if  (dist_y > 0) {
                pos_dist_y = dist_y;
            } else {
                pos_dist_y = -dist_y;
            }

            /* calculate how far the overlap is */
            overlap_x = ((BALL_WIDTH / 2) + (BUMPER_WIDTH / 2)) - pos_dist_x;
            overlap_y = ((BALL_HEIGHT / 2) + (BUMPER_HEIGHT / 2)) - pos_dist_y;

            /* if overlap_x is smaller, its a side hit. if overlap_y is smaller it is a top/bottom hit*/
            if (overlap_x < overlap_y) {
                model->ball.vx = -model->ball.vx;

                if (dist_x > 0) {
                    model->ball.x += overlap_x + 1; /*push right since ball is to right*/
                } else {
                    model->ball.x -= overlap_x - 1; /* push left since ball is to the left */
                }
            } else {
                model->ball.vy = -model->ball.vy;

                if (dist_y > 0) {
                    model->ball.y += overlap_y + 1; /*push down since ball is below*/
                } else {
                    model->ball.y -= overlap_y - 1; /* push up since ball is above */
                }
            }
        } else {
            bumper_was_colliding[i] = 0;
        }
    }
}


/* 
    checks for overlap between the ball and the paddles. If a collision occurs, 
    it does a vertical rebound based on the current slant of the paddles, and
    a horizontal rebound based on which half of the paddle was hit.
*/
void check_paddle_collisions(Model *model) {
    int i;

    /* paddle collision */
    for (i = 0; i < 2; i++) {
        if (check_collision(model->ball.x, model->ball.y, BALL_WIDTH, BALL_HEIGHT, model->paddles[i].x, model->paddles[i].y, PADDLE_WIDTH, PADDLE_HEIGHT)) {

            /* rebounds the ball only if the bottom of the ball hit on the paddle top */
            if ((model->ball.y + BALL_HEIGHT - model->ball.vy) <= model->paddles[i].y) {

                /* vertical rebound */
                if (model->paddles[i].current_slant == 0) {
                    model->ball.vy = -10;
                } else if (model->paddles[i].current_slant == 1) {
                    model->ball.vy = -15;  
                } else {
                    model->ball.vy = -20;
                }
                
                /* horizontal rebound based on region */
                /* left paddle */
                if (i == 0) {
                    if (model->ball.x > model->paddles[i].x + (PADDLE_WIDTH / 2)) { /* left paddle's inner side (closer to centre of board)*/
                        
                        if (model->ball.vx < 0) {
                            model->ball.vx = -model->ball.vx + 5; /* push toward centre*/
                        }

                    } else { /* left paddle's outer region (closer to left wall)*/
                        
                        if (model->ball.vx > 0) {
                            model->ball.vx = -model->ball.vx - 5; /* push toward left wall*/
                        }

                    }

                } else { /* right paddle */
                    
                    if (model->ball.x < model->paddles[i].x + (PADDLE_WIDTH / 2)) { /* right paddle's inner side (closer to centre of board)*/
                        
                        if (model->ball.vx > 0) {
                            model->ball.vx = -model->ball.vx - 5; /* push toward centre*/
                        }

                    } else { /* right paddle's outer region (closer to right wall)*/
                        
                        if (model->ball.vx < 0) {
                            model->ball.vx = -model->ball.vx + 5; /* push toward right wall*/
                        }

                    }
                }

                model->ball.y = model->paddles[i].y - BALL_HEIGHT - 1; /* places ball opposite direction from paddle so no longer overlapping */

            } else {
                /* it did not hit the top so it is a side hit, fall through the gap*/
                model->ball.vx = -model->ball.vx;
            }

        }

    }
}


/* 
    checks for if the ball has fallen bellow the paddles (y > 390).
    If it has, it decrements the remaining balls and resets the ball to
    the launch lane, or triggers the game over state if no balls remain.
*/
void check_drain_condition(Model *model) {
    
    /* Drain area/game over*/
    if (model->ball.y > 390) {
    play_ball_drain_effect();
        model->balls_remaining--;

        if (model->balls_remaining > 0) { /* reset ball */
                model->ball.x = 472;
                model->ball.y = 330;
                model->ball.vx = 0;
                model->ball.vy = 0;
        } else {
            model->game_over = 1;
        }
    }
}



/*Checks for ball-wall collisions,ball-bumper collisions, ball-paddle collisions, and ball drain*/
void process_cond_events(Model *model) {
    check_paddle_collisions(model);
    check_wall_collisions(model);
    check_bumper_collisions(model);
    check_drain_condition(model);
}