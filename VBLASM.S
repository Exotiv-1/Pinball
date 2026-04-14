    xdef    _vbl_isr
    xref    _vbl_handler

_vbl_isr:
    movem.l d0-d7/a0-a6,-(sp)
    jsr     _vbl_handler
    movem.l (sp)+,d0-d7/a0-a6
    rte