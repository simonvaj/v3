PUBLIC v_cos
PUBLIC v_sin
PUBLIC v_tan
PUBLIC v_sincos

.code

v_sin PROC
    sub   rsp, 40
    movsd qword ptr [rsp + 32], xmm0

    fld   qword ptr [rsp + 32]
    fsin

    fstp  qword ptr [rsp + 32]
    movsd xmm0, qword ptr [rsp + 32]

    add   rsp, 40
    ret
v_sin ENDP

v_cos proc frame
    sub   rsp, 40
    .endprolog

    movsd qword ptr [rsp + 32], xmm0
    fld   qword ptr [rsp + 32]

    fcos
    fstp  qword ptr [rsp + 32]
    movsd xmm0, qword ptr [rsp + 32]

    add   rsp, 40
    ret
v_cos endp

v_tan proc frame
    sub   rsp, 40
    .endprolog

    movsd qword ptr [rsp + 32], xmm0
    fld   qword ptr [rsp + 32]

    fptan
    fstp  st(1)
    fstp  qword ptr [rsp + 32]

    movsd xmm0, qword ptr [rsp + 32]

    add   rsp, 40
    ret
v_tan endp

; v_sincos(double x, double* sin_output, double* cos_output)
v_sincos proc frame
    sub   rsp, 40
    .endprolog
    movsd qword ptr [rsp + 32], xmm0
    fld   qword ptr [rsp + 32]

    fsincos

    fstp  qword ptr [r8]
    fstp  qword ptr [rdx]

    add   rsp, 40
    ret
v_sincos endp

end
