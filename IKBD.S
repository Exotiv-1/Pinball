    xdef    _ikbd_isr
    xref    _ikbd_handler

MFP_ISRB    equ     $FFFA11


_ikbd_isr:
    movem.l d0-d7/a0-a6,-(sp)
    jsr     _ikbd_handler
    movem.l (sp)+,d0-d7/a0-a6
    bclr    #6,MFP_ISRB     ; clear bit #6 of the MFP in service register B
    rte