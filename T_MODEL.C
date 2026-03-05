/*
File Name: T_Model.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifying model implementation and event handling

============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_model (this compiles the model and event files into t_model.tos)
4. To run, type t_model.tos
5. (Recommended): Type: t_model.tos > output.txt
    - Scrolling back was not possible after running t_model.tos. So it made it hard to read all outputs.
    - Redirecting the output to text file allows for reading all the inputs 
6. output.txt can be viewed by typing: more output.txt or using another other text editor like Notepad++
7. Type: make clean to remove old compiled files before compiling again.
*/
#include <stdio.h>
#include "MODEL.H"
#include "EVENTS.H"

/* prints the current state of the model (ball position, velocity, current score, and remaining balls)*/
void print_model_state(Model *model);

/*initialize the board with standard layout*/
void initial_data(Model *model);


void print_model_state(Model *model) {
    printf("BALL POSITION = (%d, %d) VEL = (%d, %d) REMAINING = %d\n", 
            model->ball.x, model->ball.y, model->ball.vx, model->ball.vy, model->balls_remaining);
    printf("SCORE: %lu | GAME OVER: %d\n", model->score.value, model->game_over);
    printf("================================================================================\n");
}

void initial_data(Model *model) {
    int i;

    model->balls_remaining = 3;
    model->score.value = 0;
    model->game_over = 0;

    /*left paddle*/
    model->paddles[0].x = 280;
    model->paddles[0].y = 350;
    model->paddles[0].current_slant = 0;
    model->paddles[0].is_rising = 0;

    /*right paddle*/
    model->paddles[1].x = 320;
    model->paddles[1].y = 350;
    model->paddles[1].current_slant = 0;
    model->paddles[1].is_rising = 0;

    /* bumper with 100 points */
    model->bumpers[2].x = 300;
    model->bumpers[2].y = 100;
    model->bumpers[2].value = 100;

    /* wall positions */
    /* top wall */
    model->walls[0].x = 0;
    model->walls[0].y = 0;
    model->walls[0].width = 640;
    model->walls[0].height = 10;

    /* left wall */
    model->walls[1].x = 0;
    model->walls[1].y = 0;
    model->walls[1].width = 10;
    model->walls[1].height = 400;

    /* right wall */
    model->walls[2].x = 590;
    model->walls[2].y = 0;
    model->walls[2].width = 10;
    model->walls[2].height = 400;

    /* launch lane left wall */
    model->walls[3].x = 600;
    model->walls[3].y = 0;
    model->walls[3].width = 10;
    model->walls[3].height = 400;

    /* launch lane right wall */
    model->walls[4].x = 630;
    model->walls[4].y = 0;
    model->walls[4].width = 10;
    model->walls[4].height = 400;

    /*horizontal wall to the left of the left paddle */
    model->walls[5].x = 10;
    model->walls[5].y = 350;
    model->walls[5].width = 111;
    model->walls[5].height = 10;

    /*horizontal wall to the right of the right*/
    model->walls[6].x = 359;
    model->walls[6].y = 350;
    model->walls[6].width = 300;
    model->walls[6].height = 10;

}


int main() {
    Model model;
    int i;

    initial_data(&model);


    /* gravity test */
    printf("\n ============================== Gravity Test ===============================\n");
    model.ball.x = 100;
    model.ball.y = 100;
    model.ball.vx = 0;
    model.ball.vy = 0;

    /* runs for 10 ticks, velocity increases by 1, caps at 8*/
    for (i = 0; i < 10; i++) { 
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: vy expected to increase and cap at 8 ", i + 1);
        printf("vy = %d\n", model.ball.vy);
    }

    /* Paddle Raise and Lower */
    printf("\n =========================== Paddle Raise and Lower ============================\n");
    request_left_paddle_up(&model);
    printf("Pressed 'A'. Left paddle rising state = %d (Expected 1)\n", model.paddles[0].is_rising);
    request_left_paddle_down(&model);
    printf("Released 'A'. Left paddle rising state = %d (Expected 0)\n", model.paddles[0].is_rising);

    request_right_paddle_up(&model);
    printf("Pressed 'D'. Right paddle rising state = %d (Expected 1)\n", model.paddles[1].is_rising);
    request_right_paddle_down(&model);
    printf("Released 'D'. Right paddle rising state = %d (Expected 0)\n", model.paddles[1].is_rising);


    /* Wall Collision */
    printf("\n =========================== Right Wall Collision ============================\n");
    /* right wall is at x = 590*/
    model.ball.x = 570;
    model.ball.y = 200;
    model.ball.vx = 5; /*moving right*/
    model.ball.vy = 0;

    printf("Start: ");
    print_model_state(&model);

    /*Expected: vx flips from 5 to -5 */
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vx flips from 5 to -5 \n");

    /* Left wall collision */
    printf("\n =========================== Left Wall Collision ============================\n");
    /* left wall is at x = 0*/
    model.ball.x = 15;
    model.ball.y = 200;
    model.ball.vx = -5; /*moving left*/
    model.ball.vy = 0;

    printf("Start: ");
    print_model_state(&model);

    /*Expected: vx flips from -5 to 5*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vx flips from -5 to 5\n");

    /* Top wall collision */
    printf("\n =========================== Top Wall Collision ============================\n");
    /* top wall is at x = 0, y = 0, height = 10*/
    model.ball.x = 100;
    model.ball.y = 15;
    model.ball.vx = 0; 
    model.ball.vy = -5; /*moving up*/

    printf("Start: ");
    print_model_state(&model);

    /*Expected: vy flips from -5 to 5*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vy flips from -5 to 5\n");

    /* Top left corner collision */
    printf("\n =========================== Top Left Corner Collision ============================\n");
    /* top wall is at x = 0, y = 0, height = 10* and left wall is at x = 0, width = 10 */
    model.ball.x = 15;
    model.ball.y = 15;
    model.ball.vx = -5; /*moving up and left*/
    model.ball.vy = -5; 

    printf("Start: ");
    print_model_state(&model);

    /*Expected: both vx and vy flip*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: both vx and vy flip \n");

    /* bottom left corner collision */
    printf("\n =========================== Bottom Left Corner Collision ============================\n");
    /* left wall is at x = 0, y = 0, width = 10*/
    model.ball.x = 11;
    model.ball.y = 332;
    model.ball.vx = -5; 
    model.ball.vy = 5; /*moving down and left*/

    printf("Start: ");
    print_model_state(&model);

    /*Expected: both vx and vy flip*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: both vx and vy flip \n");

    /* bottom right corner collision */
    printf("\n =========================== Bottom Right Corner Collision ============================\n");
    /* right wall is at x = 590*/
    model.ball.x = 570;
    model.ball.y = 332;
    model.ball.vx = 5; /*moving down and right*/
    model.ball.vy = 5; 

    printf("Start: ");
    print_model_state(&model);

    /*Expected: both vx and vy flip*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: both vx and vy flip \n");

    /* left floor collision */
    printf("\n =========================== Left Floor Collision ============================\n");
    /* left floor is at x = 10*/
    model.ball.x = 50;
    model.ball.y = 335;
    model.ball.vx = 0; /*moving down*/
    model.ball.vy = 5; 

    printf("Start: ");
    print_model_state(&model);

    /*Expected: vx becomes 5 and vy becomes -5*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vx becomes 5 and vy becomes -5 \n");

    printf("\n =========================== Bumper Collision ============================\n");
    /*Bumper[2] is at x = 300, y = 100, size 32x32*/
    model.ball.x = 280; /* on the left side of bumper*/
    model.ball.y = 116; /* middle of bumper height wise*/
    model.ball.vx = 5; /*moving right*/
    model.ball.vy = 0; 

    printf("Start: ");
    print_model_state(&model);
    
    /*Expected: vx flips and +100 points*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vx flips and +100 points\n");

    printf("\n ===================== Left Paddle Outer Collision ======================\n");
    /*Left paddle is at x = 280, y = 350, current_slant = 0*/
    model.ball.x = 290;
    model.ball.y = 330; 
    model.ball.vx = 5; /*moving down right*/
    model.ball.vy = 5; 

    printf("Start: ");
    print_model_state(&model);

    /*Expected: vx flips and vy flips*/
    for (i = 0; i < 3; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: vx flips and vy flips\n");

    printf("\n ===================== Drain and Game Over ======================\n");
    model.balls_remaining = 1;

    model.ball.x = 320;
    model.ball.y = 380; 
    model.ball.vx = 0; 
    model.ball.vy = 8; 

    printf("Start: ");
    print_model_state(&model);

    /*Expected: balls remaining becomes 0 and gamer_over is set to 1*/
    for (i = 0; i < 2; i++) {
        process_synch_events(&model);
        process_cond_events(&model);
        printf("Tick %d: ", i + 1);
        print_model_state(&model);
    }
    printf("Expected: balls remaining becomes 0 and gamer_over is set to 1\n");

    return 0;
}
