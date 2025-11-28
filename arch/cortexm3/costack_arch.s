;Costack
;Copyright 2025 TerETAS 
;Released under an MIT license. See LICENSE file. 


    AREA |.text|,CODE,READONLY
    THUMB
    PRESERVE8


    extern cst_coroutine_trampoline 
	export cst_context_switch_to
	export cst_coroutine_trampoline_wrapper	
		


cst_context_switch_to PROC      
    push    {r3-r11,lr}         ;save context
    str     sp,[r0]             ;save sp
    mov     sp, r1              ;get  new sp
    pop     {r3-r11,lr}         ;get  context 
    mov     r0,r2               ;pass par
    bx      lr                  ;return 
    ENDP



cst_coroutine_trampoline_wrapper PROC
	b    cst_coroutine_trampoline    ;keep r0 and go to cst_coroutine_trampoline
    b    .                           ;unreachable

    ENDP

	ALIGN
	END