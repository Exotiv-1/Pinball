    xdef    _set_video_base_asm

VIDEO_BASE_REG     equ    $FFFF8201

_set_video_base_asm:
    move.l      4(sp),d0            ; load frame buffer address from stack
    lsr.l       #8,d0               ; only need high byte and mid byte
    lea         VIDEO_BASE_REG,a0
    movep.w     d0,0(a0)            ; write high byte to $FFFF8201 and mid byte to  $FFFF8203
    rts