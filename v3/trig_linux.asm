default rel
section .text

global v_sin
global v_cos
global v_sincos
global v_tan

v_sin:
	sub rsp, 16
	movsd [rsp], xmm0

	fld qword [rsp]
	fsin
	fstp qword [rsp]

	movsd xmm0, [rsp]
	add rsp, 16
	ret

v_cos:
	sub rsp, 16
	movsd [rsp], xmm0

	fld qword [rsp]
	fcos
	fstp qword [rsp]

	movsd xmm0, [rsp]
	add rsp, 16
	ret

; v_sincos(double x, double* sin_output, double* cos_output)
v_sincos:
	sub rsp, 16
	movsd [rsp], xmm0

	fld qword [rsp]
	fsincos

	fstp qword [rdi]     ; *s = sin(x)
	fstp qword [rsi]     ; *c = cos(x)

	add rsp, 16
	ret

v_tan:
	sub rsp, 16
	movsd [rsp], xmm0

	fld qword [rsp]
	fptan
	fstp st0
	fstp qword [rsp]

	movsd xmm0, [rsp]
	add rsp, 16
	ret

