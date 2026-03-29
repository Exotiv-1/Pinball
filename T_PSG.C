/*
File Name: T_PSG.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver to verify the PSG sound library.
============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_psg
4. To run, type t_psg.tos
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <stdio.h>
#include <osbind.h>
#include "PSG.H"

int main() {
    UINT8 test_val;

    stop_sound();

    /* Register read/write test */
    printf("Testing read_psg and write_psg (Press any key)\n");
    Cnecin();

    /* set channel A a fine tune = 85 */
    write_psg(0, 85); 

    test_val = read_psg(0);

    if (test_val == 85) {
        printf("expected 85, read_psg returned 85\n");
    } else {
        printf("expected 85, read psg returned %d", test_val);
    }

    write_psg(0, 0);
    Cnecin();

    /* Tone tests */
    printf("\nPlaying low tone on channel A (Press any key)\n");
    set_tone(0, 256);   /*set channel A to low pitch */
    set_volume(0, 15);  /* max fixed volume */
    enable_channel(0, 1, 0);
    Cnecin();
    stop_sound();

    printf("\nPlaying mid tone on channel B (Press any key)\n");
    set_tone(1, 128);   /*set channel B to medium pitch */
    set_volume(1, 15);  /* max fixed volume */
    enable_channel(1, 1, 0);
    Cnecin();
    stop_sound();

    printf("\nPlaying high tone on channel C (Press any key)\n");
    set_tone(2, 64);   /*set channel C to high pitch */
    set_volume(2, 15);  /* max fixed volume */
    enable_channel(2, 1, 0);
    Cnecin();
    stop_sound();

    /* Noise generator test */
    printf("\nPlaying noise on channel A (Press any key)\n");
    set_tone(0, 128);   /*set channel A to medium pitch */
    set_volume(0, 15);  /* max fixed volume */
    enable_channel(0, 0, 1);
    Cnecin();
    stop_sound();

    /* Envelope test */
    printf("\nPlaying tone with envelope fade out on channel A (Press any key)\n");
    set_tone(0, 128);   /*set channel A to medium pitch */
    set_volume(0, 16);  /* switch to envelope generator */
    set_envelope(0, 0xFFFF); /* max duration fade out */
    enable_channel(0, 1, 0);
    Cnecin();
    stop_sound();

    /* mixer test */
    printf("\nPlaying tone and noise together on channel A (Press any key)\n");
    set_tone(0, 256); /*set channel A to medium pitch */
    set_noise(1); /* set noise to high frequency */
    set_volume(0, 15);
    enable_channel(0, 1, 1);
    Cnecin();
    stop_sound();

    printf("\nPlaying tone and noise together on channel A (Press any key)\n");
    set_tone(0, 64); /*set channel A to high pitch */
    set_noise(31);  /* set noise to lowest frequency */
    set_volume(0, 15);
    enable_channel(0, 1, 1);
    Cnecin();
    stop_sound();

    return 0;
}