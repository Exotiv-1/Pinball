/*
File Name: NOTES.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines constant values for the music notes.
The values are found in the YM2149 manual section "6. Applications for Music".


*/

#ifndef NOTES_H
#define NOTES_H

/* octave 1 */
#define C1      0xD5D
#define C1S     0xC9C   /*C#*/
#define D1      0xBE7
#define D1S     0xB3C   /*D#*/
#define E1      0xA9B
#define F1      0xA02
#define F1S     0x973   /*F#*/
#define G1      0x8EB
#define G1S     0x86B   /*G#*/
#define A1      0x7F2
#define A1S     0x780   /*A#*/
#define B1      0x714

/* octave 2 */
#define C2      0x6AE
#define C2S     0x64E   /*C#*/
#define D2      0x5F4
#define D2S     0x59E   /*D#*/
#define E2      0x54D
#define F2      0x501
#define F2S     0x4B9   /*F#*/
#define G2      0x475
#define G2S     0x435   /*G#*/
#define A2      0x3F9
#define A2S     0x3C0   /*A#*/
#define B2      0x38A

/* octave 3 */
#define C3      0x357
#define C3S     0x327   /*C#*/
#define D3      0x2FA
#define D3S     0x2CF   /*D#*/
#define E3      0x2A7
#define F3      0x281
#define F3S     0x25D   /*F#*/
#define G3      0x23B
#define G3S     0x21B   /*G#*/
#define A3      0x1FC
#define A3S     0x1E0   /*A#*/
#define B3      0x1C5

/* octave 4 */
#define C4      0x1AC
#define C4S     0x194   /*C#*/
#define D4      0x17D
#define D4S     0x168   /*D#*/
#define E4      0x153
#define F4      0x140
#define F4S     0x12E   /*F#*/
#define G4      0x11D
#define G4S     0x10D   /*G#*/
#define A4      0x0FE
#define A4S     0x0F0   /*A#*/
#define B4      0x0E2

/* octave 5 */
#define C5      0x0D6
#define C5S     0x0CA   /*C#*/
#define D5      0x0BE
#define D5S     0x0B4   /*D#*/
#define E5      0x0AA
#define F5      0x0A0
#define F5S     0x097   /*F#*/
#define G5      0x08F
#define G5S     0x087   /*G#*/
#define A5      0x07F
#define A5S     0x078   /*A#*/
#define B5      0x071

/* octave 6 */
#define C6      0x06B
#define C6S     0x065   /*C#*/
#define D6      0x05F
#define D6S     0x05A   /*D#*/
#define E6      0x055
#define F6      0x050
#define F6S     0x04C   /*F#*/
#define G6      0x047
#define G6S     0x043   /*G#*/
#define A6      0x040
#define A6S     0x03C   /*A#*/
#define B6      0x039

/* octave 7 */
#define C7      0x035
#define C7S     0x032   /*C#*/
#define D7      0x030
#define D7S     0x02D   /*D#*/
#define E7      0x02A
#define F7      0x028
#define F7S     0x026   /*F#*/
#define G7      0x024
#define G7S     0x022   /*G#*/
#define A7      0x020
#define A7S     0x01E   /*A#*/
#define B7      0x01C

/* octave 8 */
#define C8      0x01B
#define C8S     0x019   /*C#*/
#define D8      0x018
#define D8S     0x016   /*D#*/
#define E8      0x015
#define F8      0x014
#define F8S     0x013   /*F#*/
#define G8      0x012
#define G8S     0x011   /*G#*/
#define A8      0x010
#define A8S     0x00F   /*A#*/
#define B8      0x00E

/* assuming 160 BMP */
#define EIGHTH      13
#define REST        0  /* used to silence a channel */

#endif