/*
File Name: BITMAPS.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares all the bitmaps for all the objects.
*/

#ifndef BITMAPS_H
#define BITMAPS_H

#include "TYPES.H"



extern const UINT16 BALL16_BITMAP[16];

extern const UINT32 WB25_BITMAP[32]; /* white bumper with 25*/
extern const UINT32 WB50_BITMAP[32]; /* white bumper with 50*/
extern const UINT32 WB100_BITMAP[32]; /* white bumper with 100*/

extern const UINT32 BLB25_BITMAP[32]; /* black bumper with 25*/
extern const UINT32 BLB50_BITMAP[32]; /* black bumper with 50*/
extern const UINT32 BLB100_BITMAP[32]; /* black bumper with 100*/

extern const UINT32 LPD_BITMAP[32];  /*Left paddle facing down*/
extern const UINT32 LPF_BITMAP[32];  /*Left paddle that is flat*/
extern const UINT32 LPU_BITMAP[32];  /*Left paddle facing up*/

extern const UINT32 RPD_BITMAP[32]; /* right paddle facing down*/
extern const UINT32 RPF_BITMAP[32]; /* right paddle that is flat*/
extern const UINT32 RPU_BITMAP[32]; /* right paddle facing up*/


#endif