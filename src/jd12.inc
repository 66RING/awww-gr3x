@ 由 tools/build_c13.py 从 src/jd12.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access -fwrapv
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	jd_work_bytes                   @ -- Begin function jd_work_bytes
	.p2align	2
	.type	jd_work_bytes,%function
jd_work_bytes:                          @ @jd_work_bytes
@ %bb.0:
	movw	r0, #26016
	movt	r0, #13
	bx	lr
.Lj12func_end0:
	.size	jd_work_bytes, .Lj12func_end0-jd_work_bytes
                                        @ -- End function
	.globl	jd_thumb                        @ -- Begin function jd_thumb
	.p2align	2
	.type	jd_thumb,%function
jd_thumb:                               @ @jd_thumb
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #220
	cmp	r3, #0
	mov	r4, #0
	ldrne	r7, [sp, #256]
	cmpne	r7, #0
	bne	.Lj12BB1_2
.Lj12BB1_1:
	mov	r0, r4
	add	sp, sp, #220
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lj12BB1_2:
	cmp	r1, #4
	blo	.Lj12BB1_1
@ %bb.3:
	mul	r6, r7, r3
	movw	r7, #60000
	cmp	r6, r7
	bhi	.Lj12BB1_1
@ %bb.4:
	ldrb	r7, [r0]
	cmp	r7, #255
	ldrbeq	r7, [r0, #1]
	cmpeq	r7, #216
	bne	.Lj12BB1_1
@ %bb.5:
	ldr	r8, [sp, #260]
	movw	r7, #4130
	cmp	r1, #6
	add	r7, r8, r7
	str	r7, [sp, #188]                  @ 4-byte Spill
	strb	r4, [r7]
	str	r4, [r7, #58]
	str	r4, [r7, #38]
	mov	r7, r8
	strb	r4, [r7, #512]!
	str	r7, [sp, #176]                  @ 4-byte Spill
	mov	r5, r7
	strb	r4, [r7, #3]
	strb	r4, [r5, #454]!
	strb	r4, [r7, #2]
	strb	r4, [r7, #1]
	strb	r4, [r7, #2714]
	strb	r4, [r7, #3166]
	strb	r4, [r7, #906]
	strb	r4, [r7, #1358]
	strb	r4, [r7, #1810]
	strb	r4, [r7, #2262]!
	str	r5, [sp, #172]                  @ 4-byte Spill
	str	r7, [sp, #168]                  @ 4-byte Spill
	blo	.Lj12BB1_1
@ %bb.6:
	movw	r7, #4140
	ldr	r10, [sp, #188]                 @ 4-byte Reload
	add	r7, r8, r7
	str	r7, [sp, #136]                  @ 4-byte Spill
	movw	r7, #4320
	mov	r11, #2
	movt	r7, #11
	str	r2, [sp, #128]                  @ 4-byte Spill
	add	r7, r8, r7
	str	r7, [sp, #140]                  @ 4-byte Spill
	add	r7, r10, #17
	str	r7, [sp, #156]                  @ 4-byte Spill
	add	r7, r0, #15
	str	r7, [sp, #152]                  @ 4-byte Spill
	add	r7, r10, #2
	str	r7, [sp, #144]                  @ 4-byte Spill
	mov	r7, #0
	str	r3, [sp, #132]                  @ 4-byte Spill
	str	r7, [sp, #160]                  @ 4-byte Spill
	str	r1, [sp, #184]                  @ 4-byte Spill
	str	r0, [sp, #180]                  @ 4-byte Spill
	str	r6, [sp, #148]                  @ 4-byte Spill
	b	.Lj12BB1_9
.Lj12BB1_7:                                @   in Loop: Header=BB1_9 Depth=1
	add	r11, r11, #2
.Lj12BB1_8:                                @   in Loop: Header=BB1_9 Depth=1
	add	r2, r11, #4
	cmp	r2, r1
	bhi	.Lj12BB1_210
.Lj12BB1_9:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_59 Depth 2
                                        @     Child Loop BB1_19 Depth 2
                                        @       Child Loop BB1_26 Depth 3
                                        @     Child Loop BB1_31 Depth 2
                                        @       Child Loop BB1_37 Depth 3
	mov	r2, r0
	ldrb	r3, [r2, r11]!
	cmp	r3, #255
	bne	.Lj12BB1_210
@ %bb.10:                               @   in Loop: Header=BB1_9 Depth=1
	add	r3, r11, #1
	ldrb	r5, [r0, r3]
	cmp	r5, #216
	beq	.Lj12BB1_7
@ %bb.11:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #255
	bne	.Lj12BB1_13
@ %bb.12:                               @   in Loop: Header=BB1_9 Depth=1
	mov	r11, r3
	b	.Lj12BB1_8
.Lj12BB1_13:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #1
	andne	r3, r5, #248
	cmpne	r3, #208
	beq	.Lj12BB1_7
@ %bb.14:                               @   in Loop: Header=BB1_9 Depth=1
	ldrb	r3, [r2, #2]
	ldrb	r7, [r2, #3]
	orr	r3, r7, r3, lsl #8
	cmp	r3, #2
	blo	.Lj12BB1_210
@ %bb.15:                               @   in Loop: Header=BB1_9 Depth=1
	add	r7, r11, r3
	add	r7, r7, #2
	cmp	r7, r1
	bhi	.Lj12BB1_210
@ %bb.16:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #221
	beq	.Lj12BB1_39
@ %bb.17:                               @   in Loop: Header=BB1_9 Depth=1
	str	r7, [sp, #164]                  @ 4-byte Spill
	add	r7, r2, r3
	add	r9, r7, #2
	add	r7, r2, #4
	cmp	r5, #219
	beq	.Lj12BB1_28
@ %bb.18:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #196
	str	r9, [sp, #216]                  @ 4-byte Spill
	bne	.Lj12BB1_41
.Lj12BB1_19:                               @   Parent Loop BB1_9 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB1_26 Depth 3
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	cmp	r7, r3
	bhs	.Lj12BB1_66
@ %bb.20:                               @   in Loop: Header=BB1_19 Depth=2
	ldrb	r0, [r7]
	cmp	r0, #31
	bhi	.Lj12BB1_210
@ %bb.21:                               @   in Loop: Header=BB1_19 Depth=2
	and	r2, r0, #15
	cmp	r2, #3
	bhi	.Lj12BB1_210
@ %bb.22:                               @   in Loop: Header=BB1_19 Depth=2
	add	r1, r7, #17
	cmp	r1, r3
	bhi	.Lj12BB1_210
@ %bb.23:                               @   in Loop: Header=BB1_19 Depth=2
	mov	r3, #452
	cmp	r0, #16
	smulbb	r2, r2, r3
	movw	r0, #2324
	movwlo	r0, #516
	mov	r4, #0
	add	r0, r8, r0
	strb	r4, [r0, r2]!
	ldrb	r11, [r7, #1]
	strb	r11, [r0, #1]
	ldrb	r6, [r7, #2]
	strb	r6, [r0, #2]
	ldrb	r2, [r7, #3]
	add	r11, r11, r6
	strb	r2, [r0, #3]
	str	r2, [sp, #212]                  @ 4-byte Spill
	ldrb	r2, [r7, #4]
	strb	r2, [r0, #4]
	str	r2, [sp, #208]                  @ 4-byte Spill
	ldrb	r2, [r7, #5]
	strb	r2, [r0, #5]
	str	r2, [sp, #204]                  @ 4-byte Spill
	ldrb	r2, [r7, #6]
	strb	r2, [r0, #6]
	str	r2, [sp, #200]                  @ 4-byte Spill
	ldrb	r2, [r7, #7]
	ldr	r6, [sp, #212]                  @ 4-byte Reload
	strb	r2, [r0, #7]
	str	r2, [sp, #196]                  @ 4-byte Spill
	add	r6, r11, r6
	ldrb	r2, [r7, #8]
	ldr	r5, [sp, #208]                  @ 4-byte Reload
	strb	r2, [r0, #8]
	ldrb	r10, [r7, #9]
	add	r6, r6, r5
	ldr	r5, [sp, #204]                  @ 4-byte Reload
	strb	r10, [r0, #9]
	ldrb	r9, [r7, #10]
	add	r6, r6, r5
	ldr	r5, [sp, #200]                  @ 4-byte Reload
	strb	r9, [r0, #10]
	ldrb	r8, [r7, #11]
	add	r6, r6, r5
	ldr	r5, [sp, #196]                  @ 4-byte Reload
	strb	r8, [r0, #11]
	str	r2, [sp, #192]                  @ 4-byte Spill
	add	r6, r6, r5
	ldrb	lr, [r7, #12]
	ldr	r5, [sp, #192]                  @ 4-byte Reload
	strb	lr, [r0, #12]
	ldrb	r12, [r7, #13]
	add	r6, r6, r5
	add	r6, r6, r10
	strb	r12, [r0, #13]
	ldrb	r3, [r7, #14]
	add	r6, r6, r9
	add	r5, r6, r8
	strb	r3, [r0, #14]
	ldrb	r2, [r7, #15]
	add	r6, r5, lr
	strb	r2, [r0, #15]
	add	r6, r6, r12
	ldrb	r7, [r7, #16]
	add	r3, r6, r3
	add	r2, r3, r2
	strb	r7, [r0, #16]
	add	r2, r2, r7
	cmp	r2, #256
	addls	r7, r1, r2
	ldrls	r3, [sp, #216]                  @ 4-byte Reload
	cmpls	r7, r3
	bhi	.Lj12BB1_1
@ %bb.24:                               @   in Loop: Header=BB1_19 Depth=2
	cmp	r2, #0
	beq	.Lj12BB1_27
@ %bb.25:                               @   in Loop: Header=BB1_19 Depth=2
	add	r3, r0, #17
	mov	r6, #0
.Lj12BB1_26:                               @   Parent Loop BB1_9 Depth=1
                                        @     Parent Loop BB1_19 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r5, [r1, r6]
	strb	r5, [r3, r6]
	add	r6, r6, #1
	cmp	r6, r2
	blo	.Lj12BB1_26
.Lj12BB1_27:                               @   in Loop: Header=BB1_19 Depth=2
	bl	build_huff
	cmp	r0, #0
	ldr	r1, [sp, #184]                  @ 4-byte Reload
	ldr	r0, [sp, #180]                  @ 4-byte Reload
	ldr	r8, [sp, #260]
	bne	.Lj12BB1_19
	b	.Lj12BB1_1
.Lj12BB1_28:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r3, #2
	beq	.Lj12BB1_57
@ %bb.29:                               @   in Loop: Header=BB1_9 Depth=1
	ldr	r11, [sp, #176]                 @ 4-byte Reload
	b	.Lj12BB1_31
.Lj12BB1_30:                               @   in Loop: Header=BB1_31 Depth=2
	mov	r2, #1
	mov	r7, lr
	cmp	lr, r9
	strb	r2, [r11, r12]
	bhs	.Lj12BB1_57
.Lj12BB1_31:                               @   Parent Loop BB1_9 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB1_37 Depth 3
	mov	r4, r7
	ldrb	r2, [r4], #1
	cmp	r2, #31
	bhi	.Lj12BB1_210
@ %bb.32:                               @   in Loop: Header=BB1_31 Depth=2
	and	r12, r2, #15
	cmp	r12, #3
	bhi	.Lj12BB1_210
@ %bb.33:                               @   in Loop: Header=BB1_31 Depth=2
	cmp	r2, #16
	mov	r3, #128
	movwlo	r3, #64
	add	lr, r4, r3
	cmp	lr, r9
	bhi	.Lj12BB1_210
@ %bb.34:                               @   in Loop: Header=BB1_31 Depth=2
	add	r5, r8, r12, lsl #7
	mov	r6, #0
	b	.Lj12BB1_37
.Lj12BB1_35:                               @   in Loop: Header=BB1_37 Depth=3
	add	r3, r7, r6
	ldrb	r3, [r3, #1]
.Lj12BB1_36:                               @   in Loop: Header=BB1_37 Depth=3
	add	r6, r6, #1
	strh	r3, [r5], #2
	cmp	r6, #64
	beq	.Lj12BB1_30
.Lj12BB1_37:                               @   Parent Loop BB1_9 Depth=1
                                        @     Parent Loop BB1_31 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	cmp	r2, #16
	blo	.Lj12BB1_35
@ %bb.38:                               @   in Loop: Header=BB1_37 Depth=3
	add	r3, r7, r6, lsl #1
	ldrb	r4, [r3, #1]
	ldrb	r3, [r3, #2]
	orr	r3, r3, r4, lsl #8
	b	.Lj12BB1_36
.Lj12BB1_39:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r3, #4
	blo	.Lj12BB1_210
@ %bb.40:                               @   in Loop: Header=BB1_9 Depth=1
	ldrb	r3, [r2, #4]
	mov	r11, r7
	ldrb	r2, [r2, #5]
	orr	r2, r2, r3, lsl #8
	str	r2, [r10, #58]
	b	.Lj12BB1_8
.Lj12BB1_41:                               @   in Loop: Header=BB1_9 Depth=1
	and	r6, r5, #254
	cmp	r6, #192
	bne	.Lj12BB1_54
@ %bb.42:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r3, #8
	blo	.Lj12BB1_210
@ %bb.43:                               @   in Loop: Header=BB1_9 Depth=1
	ldrb	r7, [r7]
	cmp	r7, #8
	bne	.Lj12BB1_210
@ %bb.44:                               @   in Loop: Header=BB1_9 Depth=1
	ldrb	r7, [r2, #5]
	ldrb	r6, [r2, #6]
	orr	r6, r6, r7, lsl #8
	str	r6, [r10, #46]
	ldrb	r7, [r2, #7]
	ldrb	r5, [r2, #8]
	orr	r5, r5, r7, lsl #8
	str	r5, [r10, #42]
	ldrb	r4, [r2, #9]
	str	r4, [r10, #38]
	orr	r7, r4, #2
	cmp	r7, #3
	bne	.Lj12BB1_210
@ %bb.45:                               @   in Loop: Header=BB1_9 Depth=1
	add	r7, r4, r4, lsl #1
	add	r7, r7, #8
	cmp	r3, r7
	blo	.Lj12BB1_210
@ %bb.46:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #0
	beq	.Lj12BB1_210
@ %bb.47:                               @   in Loop: Header=BB1_9 Depth=1
	movw	r3, #8193
	sub	r3, r6, r3
	cmn	r3, #8192
	blo	.Lj12BB1_210
@ %bb.48:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #8192
	bhi	.Lj12BB1_210
@ %bb.49:                               @   in Loop: Header=BB1_9 Depth=1
	mov	r3, #1
	str	r3, [r10, #50]
	str	r3, [r10, #54]
	ldrb	r3, [r2, #10]
	strb	r3, [r10, #2]
	ldrb	r5, [r2, #11]
	lsr	r3, r5, #4
	strb	r3, [r10, #3]
	ldrb	r7, [r2, #11]
	and	r6, r7, #15
	strb	r6, [r10, #4]
	ldrb	r2, [r2, #12]
	sub	r7, r5, #48
	cmn	r7, #32
	strb	r2, [r10, #5]
	blo	.Lj12BB1_210
@ %bb.50:                               @   in Loop: Header=BB1_9 Depth=1
	sub	r7, r6, #3
	cmn	r7, #2
	blo	.Lj12BB1_210
@ %bb.51:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r2, #3
	ldr	r2, [sp, #164]                  @ 4-byte Reload
	bhi	.Lj12BB1_210
@ %bb.52:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #32
	mov	lr, #1
	mov	r12, #1
	strhs	r3, [r10, #50]
	movhs	lr, r3
	cmp	r6, #2
	movhs	r12, #2
	strhs	r6, [r10, #54]
	cmp	r4, #1
	bne	.Lj12BB1_58
@ %bb.53:                               @   in Loop: Header=BB1_9 Depth=1
	mov	r7, #1
	mov	r3, #1
	str	r7, [r10, #50]
	mov	r11, r2
	str	r7, [r10, #54]
	strb	r7, [r10, #4]
	str	r3, [sp, #160]                  @ 4-byte Spill
	strb	r7, [r10, #3]
	b	.Lj12BB1_8
.Lj12BB1_54:                               @   in Loop: Header=BB1_9 Depth=1
	and	r2, r5, #251
	sub	r6, r5, #194
	subs	r2, r2, #200
	movwne	r2, #1
	cmp	r6, #14
	mov	r6, #0
	movwlo	r6, #1
	cmp	r5, #217
	beq	.Lj12BB1_210
@ %bb.55:                               @   in Loop: Header=BB1_9 Depth=1
	ands	r2, r6, r2
	bne	.Lj12BB1_210
@ %bb.56:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r5, #218
	beq	.Lj12BB1_67
.Lj12BB1_57:                               @   in Loop: Header=BB1_9 Depth=1
	ldr	r11, [sp, #164]                 @ 4-byte Reload
	b	.Lj12BB1_8
.Lj12BB1_58:                               @   in Loop: Header=BB1_9 Depth=1
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	mov	r9, r8
	sub	r8, r4, #1
	add	r7, r2, r11
	ldr	r2, [sp, #156]                  @ 4-byte Reload
.Lj12BB1_59:                               @   Parent Loop BB1_9 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r7, #-2]
	strb	r3, [r2, #-3]
	ldrb	r4, [r7, #-1]
	lsr	r6, r4, #4
	sub	r4, r4, #48
	strb	r6, [r2, #-2]
	cmn	r4, #32
	ldrb	r3, [r7, #-1]
	and	r5, r3, #15
	strb	r5, [r2, #-1]
	ldrb	r3, [r7]
	strb	r3, [r2]
	blo	.Lj12BB1_210
@ %bb.60:                               @   in Loop: Header=BB1_59 Depth=2
	sub	r4, r5, #3
	cmn	r4, #2
	blo	.Lj12BB1_210
@ %bb.61:                               @   in Loop: Header=BB1_59 Depth=2
	cmp	r3, #3
	bhi	.Lj12BB1_210
@ %bb.62:                               @   in Loop: Header=BB1_59 Depth=2
	cmp	r6, #1
	bne	.Lj12BB1_210
@ %bb.63:                               @   in Loop: Header=BB1_59 Depth=2
	cmp	r5, #1
	bne	.Lj12BB1_210
@ %bb.64:                               @   in Loop: Header=BB1_59 Depth=2
	cmp	lr, r6
	add	r7, r7, #3
	strlo	r6, [r10, #50]
	movlo	lr, #1
	cmp	r12, r5
	add	r2, r2, #12
	strlo	r5, [r10, #54]
	movlo	r12, #1
	subs	r8, r8, #1
	bne	.Lj12BB1_59
@ %bb.65:                               @   in Loop: Header=BB1_9 Depth=1
	mov	r2, #1
	ldr	r11, [sp, #164]                 @ 4-byte Reload
	str	r2, [sp, #160]                  @ 4-byte Spill
	mov	r8, r9
	b	.Lj12BB1_8
.Lj12BB1_66:                               @   in Loop: Header=BB1_9 Depth=1
	ldr	r11, [sp, #164]                 @ 4-byte Reload
	ldr	r10, [sp, #188]                 @ 4-byte Reload
	b	.Lj12BB1_8
.Lj12BB1_67:
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.Lj12BB1_210
@ %bb.68:
	ldr	r11, [r10, #38]
	add	r0, r11, #3
	cmp	r3, r0, lsl #1
	blo	.Lj12BB1_210
@ %bb.69:
	ldrb	r0, [r7]
	cmp	r11, r0
	bne	.Lj12BB1_210
@ %bb.70:
	cmp	r11, #0
	beq	.Lj12BB1_79
@ %bb.71:
	mov	r12, #0
	mov	lr, #452
	mov	r3, #0
.Lj12BB1_72:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_73 Depth 2
	add	r0, r7, r3, lsl #1
	ldr	r1, [sp, #144]                  @ 4-byte Reload
	mov	r5, #0
	ldrb	r4, [r0, #1]
	ldrb	r8, [r0, #2]
	mov	r0, r11
	mov	r2, r1
.Lj12BB1_73:                               @   Parent Loop BB1_72 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r2], #12
	cmp	r6, r4
	moveq	r5, r1
	subs	r0, r0, #1
	mov	r1, r2
	bne	.Lj12BB1_73
@ %bb.74:                               @   in Loop: Header=BB1_72 Depth=1
	mov	r4, #0
	cmp	r5, #0
	beq	.Lj12BB1_1
@ %bb.75:                               @   in Loop: Header=BB1_72 Depth=1
	and	r0, r8, #15
	cmp	r8, #63
	lsr	r1, r8, #4
	cmpls	r0, #3
	strb	r0, [r5, #5]
	strb	r1, [r5, #4]
	bhi	.Lj12BB1_1
@ %bb.76:                               @   in Loop: Header=BB1_72 Depth=1
	smulbb	r1, r1, lr
	ldr	r2, [sp, #172]                  @ 4-byte Reload
	ldrb	r1, [r2, r1]
	cmp	r1, #0
	beq	.Lj12BB1_1
@ %bb.77:                               @   in Loop: Header=BB1_72 Depth=1
	smulbb	r0, r0, lr
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	ldrb	r0, [r1, r0]
	cmp	r0, #0
	ldrbne	r0, [r5, #3]
	ldrne	r1, [sp, #176]                  @ 4-byte Reload
	ldrbne	r0, [r1, r0]
	cmpne	r0, #0
	beq	.Lj12BB1_1
@ %bb.78:                               @   in Loop: Header=BB1_72 Depth=1
	add	r3, r3, #1
	str	r12, [r5, #8]
	cmp	r3, r11
	bne	.Lj12BB1_72
.Lj12BB1_79:
	ldr	r0, [sp, #260]
	ldr	r1, [sp, #132]                  @ 4-byte Reload
	ldr	r2, [sp, #256]
	bl	crop_maps
	cmp	r0, #0
	beq	.Lj12BB1_210
@ %bb.80:
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	movw	r0, #1086
	add	r0, r1, r0
	str	r0, [sp, #204]                  @ 4-byte Spill
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.Lj12BB1_85
@ %bb.81:
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	mov	r1, #0
	ldr	r2, [sp, #204]                  @ 4-byte Reload
	sub	r0, r0, r0, lsl #2
	lsl	r0, r0, #2
.Lj12BB1_82:                               @ =>This Inner Loop Header: Depth=1
	strb	r1, [r2], #1
	adds	r0, r0, #1
	blo	.Lj12BB1_82
@ %bb.83:
	ldr	r1, [sp, #148]                  @ 4-byte Reload
	mov	r0, #0
	ldr	r2, [sp, #140]                  @ 4-byte Reload
	sub	r1, r0, r1, lsl #1
.Lj12BB1_84:                               @ =>This Inner Loop Header: Depth=1
	strb	r0, [r2], #1
	adds	r1, r1, #1
	blo	.Lj12BB1_84
.Lj12BB1_85:
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	ldr	r0, [r1, #46]
	ldr	r1, [r1, #54]
	add	r0, r0, r1, lsl #3
	sub	r2, r0, #1
	cmp	r2, r1, lsl #3
	bhs	.Lj12BB1_90
.Lj12BB1_86:
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	mov	r4, #1
	cmp	r0, #0
	beq	.Lj12BB1_1
@ %bb.87:
	ldr	r1, [sp, #136]                  @ 4-byte Reload
	movw	r0, #1084
	add	r0, r1, r0
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	add	r1, r1, #2
.Lj12BB1_88:                               @ =>This Inner Loop Header: Depth=1
	ldr	r3, [sp, #140]                  @ 4-byte Reload
	ldrh	r2, [r3], #2
	str	r3, [sp, #140]                  @ 4-byte Spill
	cmp	r2, #0
	beq	.Lj12BB1_210
@ %bb.89:                               @   in Loop: Header=BB1_88 Depth=1
	ldr	r3, [r0, #-8]
	add	r3, r3, r2, lsr #1
	udiv	r3, r3, r2
	strb	r3, [r1, #-2]
	ldr	r3, [r0, #-4]
	add	r3, r3, r2, lsr #1
	udiv	r3, r3, r2
	strb	r3, [r1, #-1]
	ldr	r3, [r0], #12
	add	r3, r3, r2, lsr #1
	udiv	r2, r3, r2
	strb	r2, [r1]
	add	r1, r1, #3
	ldr	r2, [sp, #148]                  @ 4-byte Reload
	subs	r2, r2, #1
	str	r2, [sp, #148]                  @ 4-byte Spill
	bne	.Lj12BB1_88
	b	.Lj12BB1_1
.Lj12BB1_90:
	ldr	r0, [sp, #184]                  @ 4-byte Reload
	lsl	r6, r1, #3
	ldr	r3, [sp, #180]                  @ 4-byte Reload
	udiv	r1, r2, r6
	ldr	r7, [sp, #188]                  @ 4-byte Reload
	mov	r12, #0
	add	r0, r3, r0
	str	r0, [sp, #196]                  @ 4-byte Spill
	str	r1, [sp, #108]                  @ 4-byte Spill
	mov	r9, #0
	ldr	r0, [r7, #50]
	ldr	r3, [r7, #42]
	str	r6, [sp, #180]                  @ 4-byte Spill
	add	r1, r3, r0, lsl #3
	lsl	r2, r0, #3
	sub	r1, r1, #1
	str	r1, [sp, #152]                  @ 4-byte Spill
	udiv	r1, r1, r2
	str	r2, [sp, #208]                  @ 4-byte Spill
	ldr	r2, [sp, #260]
	lsl	r0, r0, #4
	str	r1, [sp, #76]                   @ 4-byte Spill
	movw	r1, #4195
	add	r1, r2, r1
	str	r1, [sp, #96]                   @ 4-byte Spill
	movw	r1, #2325
	ldr	r3, [sp, #136]                  @ 4-byte Reload
	add	r1, r2, r1
	str	r1, [sp, #60]                   @ 4-byte Spill
	movw	r1, #2604
	str	r0, [sp, #68]                   @ 4-byte Spill
	add	r1, r2, r1
	str	r1, [sp, #56]                   @ 4-byte Spill
	movw	r1, #2742
	add	r0, r3, #848
	add	r1, r2, r1
	str	r1, [sp, #52]                   @ 4-byte Spill
	movw	r1, #4320
	str	r0, [sp, #44]                   @ 4-byte Spill
	movt	r1, #11
	add	r0, r2, #516
	add	r1, r2, r1
	str	r1, [sp, #200]                  @ 4-byte Spill
	movw	r1, #4704
	str	r0, [sp, #88]                   @ 4-byte Spill
	add	r1, r2, r1
	str	r1, [sp, #192]                  @ 4-byte Spill
	movw	r1, #4448
	add	r0, r3, #820
	add	r1, r2, r1
	str	r1, [sp, #184]                  @ 4-byte Spill
	add	r1, r2, #1440
	str	r0, [sp, #64]                   @ 4-byte Spill
	add	r1, r1, #843776
	str	r1, [sp, #104]                  @ 4-byte Spill
	add	r1, r2, #1440
	ldr	r0, [r7, #58]
	add	r1, r1, #860160
	str	r1, [sp, #172]                  @ 4-byte Spill
	movw	r1, #2324
	str	r0, [sp, #156]                  @ 4-byte Spill
	add	r1, r2, r1
	str	r1, [sp, #92]                   @ 4-byte Spill
	movw	r1, #1044
	mov	r0, #0
	add	r1, r3, r1
	str	r1, [sp, #48]                   @ 4-byte Spill
	movw	r1, #4192
	str	r0, [sp, #164]                  @ 4-byte Spill
	add	r1, r2, r1
	str	r1, [sp, #72]                   @ 4-byte Spill
	str	r0, [sp, #160]                  @ 4-byte Spill
.Lj12BB1_91:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_94 Depth 2
                                        @       Child Loop BB1_202 Depth 3
                                        @       Child Loop BB1_207 Depth 3
                                        @       Child Loop BB1_100 Depth 3
                                        @         Child Loop BB1_102 Depth 4
                                        @           Child Loop BB1_104 Depth 5
                                        @             Child Loop BB1_108 Depth 6
                                        @             Child Loop BB1_119 Depth 6
                                        @             Child Loop BB1_128 Depth 6
                                        @             Child Loop BB1_141 Depth 6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
                                        @             Child Loop BB1_180 Depth 6
                                        @             Child Loop BB1_182 Depth 6
                                        @       Child Loop BB1_190 Depth 3
                                        @         Child Loop BB1_195 Depth 4
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	ldr	r1, [sp, #152]                  @ 4-byte Reload
	cmp	r0, r1
	bls	.Lj12BB1_93
.Lj12BB1_92:                               @   in Loop: Header=BB1_91 Depth=1
	ldr	r2, [sp, #164]                  @ 4-byte Reload
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	add	r2, r2, #1
	str	r2, [sp, #164]                  @ 4-byte Spill
	cmp	r2, r0
	blo	.Lj12BB1_91
	b	.Lj12BB1_86
.Lj12BB1_93:                               @   in Loop: Header=BB1_91 Depth=1
	ldr	r0, [sp, #180]                  @ 4-byte Reload
	ldr	r1, [sp, #164]                  @ 4-byte Reload
	mul	r0, r1, r0
	str	r0, [sp, #176]                  @ 4-byte Spill
	mov	r0, #0
	str	r0, [sp, #212]                  @ 4-byte Spill
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	str	r0, [sp, #168]                  @ 4-byte Spill
	mov	r0, #0
	str	r0, [sp, #100]                  @ 4-byte Spill
.Lj12BB1_94:                               @   Parent Loop BB1_91 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB1_202 Depth 3
                                        @       Child Loop BB1_207 Depth 3
                                        @       Child Loop BB1_100 Depth 3
                                        @         Child Loop BB1_102 Depth 4
                                        @           Child Loop BB1_104 Depth 5
                                        @             Child Loop BB1_108 Depth 6
                                        @             Child Loop BB1_119 Depth 6
                                        @             Child Loop BB1_128 Depth 6
                                        @             Child Loop BB1_141 Depth 6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
                                        @             Child Loop BB1_180 Depth 6
                                        @             Child Loop BB1_182 Depth 6
                                        @       Child Loop BB1_190 Depth 3
                                        @         Child Loop BB1_195 Depth 4
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	ldr	r0, [r0, #58]
	cmp	r0, #0
	beq	.Lj12BB1_98
@ %bb.95:                               @   in Loop: Header=BB1_94 Depth=2
	ldr	r1, [sp, #156]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.Lj12BB1_200
@ %bb.96:                               @   in Loop: Header=BB1_94 Depth=2
	ldr	r0, [sp, #156]                  @ 4-byte Reload
.Lj12BB1_97:                               @   in Loop: Header=BB1_94 Depth=2
	sub	r0, r0, #1
	str	r0, [sp, #156]                  @ 4-byte Spill
.Lj12BB1_98:                               @   in Loop: Header=BB1_94 Depth=2
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	ldr	r0, [r0, #38]
	str	r0, [sp, #84]                   @ 4-byte Spill
	cmp	r0, #0
	beq	.Lj12BB1_188
@ %bb.99:                               @   in Loop: Header=BB1_94 Depth=2
	mov	r0, #0
	str	r0, [sp, #120]                  @ 4-byte Spill
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	str	r0, [sp, #116]                  @ 4-byte Spill
.Lj12BB1_100:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB1_102 Depth 4
                                        @           Child Loop BB1_104 Depth 5
                                        @             Child Loop BB1_108 Depth 6
                                        @             Child Loop BB1_119 Depth 6
                                        @             Child Loop BB1_128 Depth 6
                                        @             Child Loop BB1_141 Depth 6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
                                        @             Child Loop BB1_180 Depth 6
                                        @             Child Loop BB1_182 Depth 6
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	ldr	r1, [sp, #144]                  @ 4-byte Reload
	add	r0, r0, r0, lsl #1
	add	r0, r1, r0, lsl #2
	str	r0, [sp, #124]                  @ 4-byte Spill
	ldrb	r3, [r0, #2]
	cmp	r3, #0
	beq	.Lj12BB1_187
@ %bb.101:                              @   in Loop: Header=BB1_100 Depth=3
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	mov	r1, #0
	str	r1, [sp, #80]                   @ 4-byte Spill
	ldr	r1, [sp, #116]                  @ 4-byte Reload
	ldrb	r0, [r0, #1]
	str	r1, [sp, #112]                  @ 4-byte Spill
.Lj12BB1_102:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @ =>      This Loop Header: Depth=4
                                        @           Child Loop BB1_104 Depth 5
                                        @             Child Loop BB1_108 Depth 6
                                        @             Child Loop BB1_119 Depth 6
                                        @             Child Loop BB1_128 Depth 6
                                        @             Child Loop BB1_141 Depth 6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
                                        @             Child Loop BB1_180 Depth 6
                                        @             Child Loop BB1_182 Depth 6
	cmp	r0, #0
	beq	.Lj12BB1_185
@ %bb.103:                              @   in Loop: Header=BB1_102 Depth=4
	mov	r0, #0
	str	r0, [sp, #32]                   @ 4-byte Spill
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	str	r0, [sp, #36]                   @ 4-byte Spill
.Lj12BB1_104:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @ =>        This Loop Header: Depth=5
                                        @             Child Loop BB1_108 Depth 6
                                        @             Child Loop BB1_119 Depth 6
                                        @             Child Loop BB1_128 Depth 6
                                        @             Child Loop BB1_141 Depth 6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
                                        @             Child Loop BB1_180 Depth 6
                                        @             Child Loop BB1_182 Depth 6
	ldr	r0, [sp, #136]                  @ 4-byte Reload
	mov	r1, #0
	cmp	r9, #24
	str	r1, [r0, #1072]
	str	r1, [r0, #1068]
	str	r1, [r0, #1064]
	str	r1, [r0, #1060]
	str	r1, [r0, #1056]
	str	r1, [r0, #1052]
	str	r1, [r0, #1048]
	str	r1, [r0, #1044]
	str	r1, [r0, #1040]
	str	r1, [r0, #1036]
	str	r1, [r0, #1032]
	str	r1, [r0, #1028]
	str	r1, [r0, #1024]
	str	r1, [r0, #1020]
	str	r1, [r0, #1016]
	str	r1, [r0, #1012]
	str	r1, [r0, #1008]
	str	r1, [r0, #1004]
	str	r1, [r0, #1000]
	str	r1, [r0, #996]
	str	r1, [r0, #992]
	str	r1, [r0, #988]
	str	r1, [r0, #984]
	str	r1, [r0, #980]
	str	r1, [r0, #976]
	str	r1, [r0, #972]
	str	r1, [r0, #968]
	str	r1, [r0, #964]
	str	r1, [r0, #960]
	str	r1, [r0, #956]
	str	r1, [r0, #952]
	str	r1, [r0, #948]
	str	r1, [r0, #944]
	str	r1, [r0, #940]
	str	r1, [r0, #936]
	str	r1, [r0, #932]
	str	r1, [r0, #928]
	str	r1, [r0, #924]
	str	r1, [r0, #920]
	str	r1, [r0, #916]
	str	r1, [r0, #912]
	str	r1, [r0, #908]
	str	r1, [r0, #904]
	str	r1, [r0, #900]
	str	r1, [r0, #896]
	str	r1, [r0, #892]
	str	r1, [r0, #888]
	str	r1, [r0, #884]
	str	r1, [r0, #880]
	str	r1, [r0, #876]
	str	r1, [r0, #872]
	str	r1, [r0, #868]
	str	r1, [r0, #864]
	str	r1, [r0, #860]
	str	r1, [r0, #856]
	str	r1, [r0, #852]
	str	r1, [r0, #848]
	str	r1, [r0, #844]
	str	r1, [r0, #840]
	str	r1, [r0, #836]
	str	r1, [r0, #832]
	str	r1, [r0, #828]
	str	r1, [r0, #824]
	str	r1, [r0, #820]
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	ldrb	r0, [r1, #3]
	ldrb	r4, [r1, #4]
	ldrb	r11, [r1, #5]
	bgt	.Lj12BB1_117
@ %bb.105:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r6, [sp, #160]                  @ 4-byte Reload
	rsb	r7, r9, #24
	b	.Lj12BB1_108
.Lj12BB1_106:                              @   in Loop: Header=BB1_108 Depth=6
	mov	r6, #0
	mov	r2, #0
.Lj12BB1_107:                              @   in Loop: Header=BB1_108 Depth=6
	orr	r12, r12, r2, lsl r7
	sub	r7, r7, #8
	add	r9, r3, #8
	cmp	r3, #17
	bge	.Lj12BB1_117
.Lj12BB1_108:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Inner Loop Header: Depth=6
	mov	r3, r9
	mov	r2, #0
	cmp	r6, #0
	bne	.Lj12BB1_107
@ %bb.109:                              @   in Loop: Header=BB1_108 Depth=6
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	cmp	r1, r2
	bhs	.Lj12BB1_106
@ %bb.110:                              @   in Loop: Header=BB1_108 Depth=6
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldrb	r2, [r1]
	cmp	r2, #255
	beq	.Lj12BB1_113
@ %bb.111:                              @   in Loop: Header=BB1_108 Depth=6
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r1, r1, #1
.Lj12BB1_112:                              @   in Loop: Header=BB1_108 Depth=6
	str	r1, [sp, #216]                  @ 4-byte Spill
	mov	r6, #0
	b	.Lj12BB1_107
.Lj12BB1_113:                              @   in Loop: Header=BB1_108 Depth=6
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r6, #1
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	add	r1, r1, #1
	cmp	r1, r2
	bhs	.Lj12BB1_115
@ %bb.114:                              @   in Loop: Header=BB1_108 Depth=6
	ldrb	r1, [r1]
	cmp	r1, #0
	beq	.Lj12BB1_116
.Lj12BB1_115:                              @   in Loop: Header=BB1_108 Depth=6
	mov	r1, #1
	mov	r2, #0
	str	r1, [sp, #160]                  @ 4-byte Spill
	b	.Lj12BB1_107
.Lj12BB1_116:                              @   in Loop: Header=BB1_108 Depth=6
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r2, #255
	add	r1, r1, #2
	b	.Lj12BB1_112
.Lj12BB1_117:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r1, [sp, #92]                   @ 4-byte Reload
	mov	r2, #452
	smlabb	r1, r11, r2, r1
	movw	r10, #934
	mov	r6, #0
	str	r1, [sp, #40]                   @ 4-byte Spill
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	smlabb	r5, r4, r2, r1
	ldr	r1, [sp, #260]
	smlabb	r3, r4, r2, r1
	mov	r2, #0
	add	lr, r1, r0, lsl #7
	rsb	r1, r9, #25
	sub	r0, r9, #9
	b	.Lj12BB1_119
.Lj12BB1_118:                              @   in Loop: Header=BB1_119 Depth=6
	add	r6, r6, #1
	add	r1, r1, #1
	sub	r0, r0, #1
	add	r10, r10, #2
	mov	r4, #0
	cmp	r6, #16
	beq	.Lj12BB1_1
.Lj12BB1_119:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Inner Loop Header: Depth=6
	add	r4, r3, r6
	lsl	r2, r2, #1
	orr	r2, r2, r12, lsr #31
	lsl	r12, r12, #1
	ldrb	r4, [r4, #517]
	cmp	r4, #0
	beq	.Lj12BB1_118
@ %bb.120:                              @   in Loop: Header=BB1_119 Depth=6
	add	r4, r3, r6, lsl #2
	ldr	r7, [r4, #796]
	cmp	r2, r7
	bgt	.Lj12BB1_118
@ %bb.121:                              @   in Loop: Header=BB1_104 Depth=5
	add	r3, r3, r10
	ldr	r4, [r4, #868]
	ldrh	r3, [r3]
	add	r2, r4, r2
	sub	r2, r2, r3
	add	r2, r5, r2
	ldrb	r7, [r2, #17]
	cmp	r7, #11
	bhi	.Lj12BB1_210
@ %bb.122:                              @   in Loop: Header=BB1_104 Depth=5
	mvn	r2, r6
	add	r9, r2, r9
	cmp	r7, #0
	beq	.Lj12BB1_137
@ %bb.123:                              @   in Loop: Header=BB1_104 Depth=5
	cmp	r9, #24
	bgt	.Lj12BB1_139
@ %bb.124:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r2, [sp, #160]                  @ 4-byte Reload
	b	.Lj12BB1_128
.Lj12BB1_125:                              @   in Loop: Header=BB1_128 Depth=6
	mov	r2, #0
.Lj12BB1_126:                              @   in Loop: Header=BB1_128 Depth=6
	mov	r3, #0
.Lj12BB1_127:                              @   in Loop: Header=BB1_128 Depth=6
	orr	r12, r12, r3, lsl r1
	add	r0, r0, #8
	sub	r1, r1, #8
	cmp	r0, #17
	bge	.Lj12BB1_138
.Lj12BB1_128:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Inner Loop Header: Depth=6
	mov	r3, #0
	cmp	r2, #0
	bne	.Lj12BB1_127
@ %bb.129:                              @   in Loop: Header=BB1_128 Depth=6
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldr	r3, [sp, #196]                  @ 4-byte Reload
	cmp	r2, r3
	bhs	.Lj12BB1_125
@ %bb.130:                              @   in Loop: Header=BB1_128 Depth=6
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldrb	r3, [r2]
	cmp	r3, #255
	beq	.Lj12BB1_133
@ %bb.131:                              @   in Loop: Header=BB1_128 Depth=6
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r2, r2, #1
.Lj12BB1_132:                              @   in Loop: Header=BB1_128 Depth=6
	str	r2, [sp, #216]                  @ 4-byte Spill
	mov	r2, #0
	b	.Lj12BB1_127
.Lj12BB1_133:                              @   in Loop: Header=BB1_128 Depth=6
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldr	r6, [sp, #196]                  @ 4-byte Reload
	add	r3, r2, #1
	mov	r2, #1
	cmp	r3, r6
	bhs	.Lj12BB1_135
@ %bb.134:                              @   in Loop: Header=BB1_128 Depth=6
	ldrb	r3, [r3]
	cmp	r3, #0
	beq	.Lj12BB1_136
.Lj12BB1_135:                              @   in Loop: Header=BB1_128 Depth=6
	mov	r3, #1
	str	r3, [sp, #160]                  @ 4-byte Spill
	b	.Lj12BB1_126
.Lj12BB1_136:                              @   in Loop: Header=BB1_128 Depth=6
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	mov	r3, #255
	add	r2, r2, #2
	b	.Lj12BB1_132
.Lj12BB1_137:                              @   in Loop: Header=BB1_104 Depth=5
	mov	r0, #0
	b	.Lj12BB1_140
.Lj12BB1_138:                              @   in Loop: Header=BB1_104 Depth=5
	add	r9, r0, #8
.Lj12BB1_139:                              @   in Loop: Header=BB1_104 Depth=5
	rsb	r1, r7, #32
	mvn	r2, #0
	cmp	r12, #0
	sub	r9, r9, r7
	lsr	r0, r12, r1
	add	r0, r0, r2, lsl r7
	add	r0, r0, #1
	lsrmi	r0, r12, r1
	lsl	r12, r12, r7
.Lj12BB1_140:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	ldr	r1, [r2, #8]
	add	r0, r1, r0
	ldrh	r1, [lr]
	str	r0, [r2, #8]
	mov	r2, #452
	mul	r0, r0, r1
	ldr	r1, [sp, #64]                   @ 4-byte Reload
	str	r0, [r1]
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	smlabb	r8, r11, r2, r1
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	smlabb	r0, r11, r2, r0
	smlabb	r11, r11, r2, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r1, r1, #17
	str	r1, [sp, #28]                   @ 4-byte Spill
	mov	r1, #1
	str	r1, [sp, #40]                   @ 4-byte Spill
.Lj12BB1_141:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Loop Header: Depth=6
                                        @               Child Loop BB1_145 Depth 7
                                        @               Child Loop BB1_156 Depth 7
                                        @               Child Loop BB1_166 Depth 7
	cmp	r9, #24
	bgt	.Lj12BB1_154
@ %bb.142:                              @   in Loop: Header=BB1_141 Depth=6
	ldr	r6, [sp, #160]                  @ 4-byte Reload
	rsb	r7, r9, #24
	b	.Lj12BB1_145
.Lj12BB1_143:                              @   in Loop: Header=BB1_145 Depth=7
	mov	r6, #0
	mov	r2, #0
.Lj12BB1_144:                              @   in Loop: Header=BB1_145 Depth=7
	orr	r12, r12, r2, lsl r7
	sub	r7, r7, #8
	add	r9, r3, #8
	cmp	r3, #17
	bge	.Lj12BB1_154
.Lj12BB1_145:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @             Parent Loop BB1_141 Depth=6
                                        @ =>            This Inner Loop Header: Depth=7
	mov	r3, r9
	mov	r2, #0
	cmp	r6, #0
	bne	.Lj12BB1_144
@ %bb.146:                              @   in Loop: Header=BB1_145 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	cmp	r1, r2
	bhs	.Lj12BB1_143
@ %bb.147:                              @   in Loop: Header=BB1_145 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldrb	r2, [r1]
	cmp	r2, #255
	beq	.Lj12BB1_150
@ %bb.148:                              @   in Loop: Header=BB1_145 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r1, r1, #1
.Lj12BB1_149:                              @   in Loop: Header=BB1_145 Depth=7
	str	r1, [sp, #216]                  @ 4-byte Spill
	mov	r6, #0
	b	.Lj12BB1_144
.Lj12BB1_150:                              @   in Loop: Header=BB1_145 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r6, #1
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	add	r1, r1, #1
	cmp	r1, r2
	bhs	.Lj12BB1_152
@ %bb.151:                              @   in Loop: Header=BB1_145 Depth=7
	ldrb	r1, [r1]
	cmp	r1, #0
	beq	.Lj12BB1_153
.Lj12BB1_152:                              @   in Loop: Header=BB1_145 Depth=7
	mov	r1, #1
	mov	r2, #0
	str	r1, [sp, #160]                  @ 4-byte Spill
	b	.Lj12BB1_144
.Lj12BB1_153:                              @   in Loop: Header=BB1_145 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r2, #255
	add	r1, r1, #2
	b	.Lj12BB1_149
.Lj12BB1_154:                              @   in Loop: Header=BB1_141 Depth=6
	rsb	r10, r9, #25
	sub	r3, r9, #9
	mov	r5, #0
	mov	r6, r8
	mov	r7, r11
	mov	r2, #0
	b	.Lj12BB1_156
.Lj12BB1_155:                              @   in Loop: Header=BB1_156 Depth=7
	sub	r5, r5, #1
	add	r10, r10, #1
	sub	r3, r3, #1
	add	r6, r6, #4
	add	r7, r7, #2
	mov	r4, #0
	cmn	r5, #16
	beq	.Lj12BB1_1
.Lj12BB1_156:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @             Parent Loop BB1_141 Depth=6
                                        @ =>            This Inner Loop Header: Depth=7
	lsl	r1, r2, #1
	orr	r2, r1, r12, lsr #31
	ldrb	r1, [r0, -r5]
	lsl	r12, r12, #1
	cmp	r1, #0
	beq	.Lj12BB1_155
@ %bb.157:                              @   in Loop: Header=BB1_156 Depth=7
	ldr	r1, [r6]
	cmp	r2, r1
	bgt	.Lj12BB1_155
@ %bb.158:                              @   in Loop: Header=BB1_141 Depth=6
	ldr	r4, [r6, #72]
	add	r1, r9, r5
	sub	r9, r1, #1
	add	r2, r4, r2
	ldrh	r4, [r7]
	sub	r2, r2, r4
	ldr	r4, [sp, #28]                   @ 4-byte Reload
	ldrb	r4, [r4, r2]
	ands	r7, r4, #15
	lsr	r2, r4, #4
	beq	.Lj12BB1_173
@ %bb.159:                              @   in Loop: Header=BB1_141 Depth=6
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r4, r2, r1
	cmp	r4, #63
	bgt	.Lj12BB1_210
@ %bb.160:                              @   in Loop: Header=BB1_141 Depth=6
	cmp	r9, #24
	bgt	.Lj12BB1_176
@ %bb.161:                              @   in Loop: Header=BB1_141 Depth=6
	ldr	r2, [sp, #160]                  @ 4-byte Reload
	b	.Lj12BB1_166
.Lj12BB1_162:                              @   in Loop: Header=BB1_166 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r1, r1, #1
.Lj12BB1_163:                              @   in Loop: Header=BB1_166 Depth=7
	str	r1, [sp, #216]                  @ 4-byte Spill
.Lj12BB1_164:                              @   in Loop: Header=BB1_166 Depth=7
	mov	r2, #0
.Lj12BB1_165:                              @   in Loop: Header=BB1_166 Depth=7
	orr	r12, r12, r5, lsl r10
	add	r3, r3, #8
	sub	r10, r10, #8
	cmp	r3, #17
	bge	.Lj12BB1_175
.Lj12BB1_166:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @             Parent Loop BB1_141 Depth=6
                                        @ =>            This Inner Loop Header: Depth=7
	mov	r5, #0
	cmp	r2, #0
	bne	.Lj12BB1_165
@ %bb.167:                              @   in Loop: Header=BB1_166 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	cmp	r1, r2
	bhs	.Lj12BB1_164
@ %bb.168:                              @   in Loop: Header=BB1_166 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldrb	r5, [r1]
	cmp	r5, #255
	bne	.Lj12BB1_162
@ %bb.169:                              @   in Loop: Header=BB1_166 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r2, #1
	ldr	r6, [sp, #196]                  @ 4-byte Reload
	add	r1, r1, #1
	cmp	r1, r6
	bhs	.Lj12BB1_171
@ %bb.170:                              @   in Loop: Header=BB1_166 Depth=7
	ldrb	r1, [r1]
	cmp	r1, #0
	beq	.Lj12BB1_172
.Lj12BB1_171:                              @   in Loop: Header=BB1_166 Depth=7
	mov	r1, #1
	mov	r5, #0
	str	r1, [sp, #160]                  @ 4-byte Spill
	b	.Lj12BB1_165
.Lj12BB1_172:                              @   in Loop: Header=BB1_166 Depth=7
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r5, #255
	add	r1, r1, #2
	b	.Lj12BB1_163
.Lj12BB1_173:                              @   in Loop: Header=BB1_141 Depth=6
	cmp	r2, #15
	bne	.Lj12BB1_178
@ %bb.174:                              @   in Loop: Header=BB1_141 Depth=6
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r1, r1, #16
	b	.Lj12BB1_177
.Lj12BB1_175:                              @   in Loop: Header=BB1_141 Depth=6
	add	r9, r3, #8
.Lj12BB1_176:                              @   in Loop: Header=BB1_141 Depth=6
	rsb	r1, r7, #32
	mvn	r3, #0
	cmp	r12, #0
	sub	r9, r9, r7
	lsr	r2, r12, r1
	add	r2, r2, r3, lsl r7
	add	r2, r2, #1
	lsrmi	r2, r12, r1
	add	r1, lr, r4, lsl #1
	lsl	r12, r12, r7
	ldrh	r1, [r1]
	mul	r1, r2, r1
	movw	r2, :lower16:(ZZ-(.Lj12PC1_0+8))
	movt	r2, :upper16:(ZZ-(.Lj12PC1_0+8))
.Lj12PC1_0:
	add	r2, pc, r2
	ldr	r3, [sp, #64]                   @ 4-byte Reload
	ldrb	r2, [r2, r4]
	str	r1, [r3, r2, lsl #2]
	add	r1, r4, #1
.Lj12BB1_177:                              @   in Loop: Header=BB1_141 Depth=6
	str	r1, [sp, #40]                   @ 4-byte Spill
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	cmp	r1, #64
	blt	.Lj12BB1_141
	b	.Lj12BB1_179
.Lj12BB1_178:                              @   in Loop: Header=BB1_104 Depth=5
	sub	r9, r1, #1
.Lj12BB1_179:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	mov	r0, #8
	str	r0, [sp, #40]                   @ 4-byte Spill
.Lj12BB1_180:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Inner Loop Header: Depth=6
	ldr	r0, [r4, #-192]
	movw	r3, #12299
	movw	r11, #58163
	ldr	lr, [r4, #-128]
	movt	r11, #65535
	ldr	r1, [r4, #-160]
	mul	r6, r0, r3
	ldr	r3, [r4]
	str	r3, [sp, #20]                   @ 4-byte Spill
	add	r7, r0, r3
	str	r7, [sp, #24]                   @ 4-byte Spill
	add	r2, lr, r3
	str	r2, [sp, #28]                   @ 4-byte Spill
	mla	r7, r7, r11, r6
	ldr	r11, [r4, #-64]
	movw	r6, #62340
	add	r0, r0, r11
	movt	r6, #65535
	add	r3, r0, r2
	movw	r2, #9633
	mul	r0, r0, r6
	ldr	r8, [r4, #-32]
	ldr	r10, [r4, #-224]
	ldr	r5, [r4, #-96]
	mla	r0, r3, r2, r0
	movw	r2, #4433
	str	r10, [sp, #4]                   @ 4-byte Spill
	str	r0, [sp, #8]                    @ 4-byte Spill
	add	r0, r7, r0
	movw	r7, #6270
	mul	r7, r1, r7
	add	r1, r8, r1
	mla	r6, r1, r2, r7
	add	r2, r5, r10
	str	r2, [sp, #16]                   @ 4-byte Spill
	str	r6, [sp, #12]                   @ 4-byte Spill
	add	r7, r6, r2, lsl #13
	add	r2, lr, r11
	add	r7, r7, #1024
	sub	r10, r7, r0
	add	r0, r0, r7
	movw	r7, #9633
	asr	r6, r10, #11
	movw	r10, #49467
	str	r6, [r4]
	movt	r10, #65535
	ldr	r6, [sp, #28]                   @ 4-byte Reload
	asr	r0, r0, #11
	str	r0, [r4, #-224]
	movw	r0, #25172
	mul	r0, lr, r0
	movw	lr, #44541
	movt	lr, #65535
	mul	r6, r6, r10
	mla	r0, r2, lr, r0
	mla	r3, r3, r7, r6
	add	r6, r10, #932
	str	r6, [sp, #28]                   @ 4-byte Spill
	mul	r6, r8, r6
	movw	r7, #4433
	mla	r1, r1, r7, r6
	ldr	r6, [sp, #4]                    @ 4-byte Reload
	add	r0, r0, r3
	sub	r5, r6, r5
	add	r6, r1, r5, lsl #13
	rsb	r1, r1, r5, lsl #13
	add	r6, r6, #1024
	add	r1, r1, #1024
	sub	r7, r6, r0
	add	r0, r0, r6
	asr	r0, r0, #11
	asr	r7, r7, #11
	str	r0, [r4, #-192]
	movw	r0, #16819
	mul	r0, r11, r0
	str	r7, [r4, #-32]
	mla	r0, r2, lr, r0
	ldr	r2, [sp, #8]                    @ 4-byte Reload
	add	r0, r0, r2
	sub	r2, r1, r0
	add	r0, r0, r1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	asr	r0, r0, #11
	asr	r2, r2, #11
	str	r0, [r4, #-160]
	movw	r0, #2446
	str	r2, [r4, #-64]
	mul	r0, r1, r0
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	movw	r1, #58163
	movt	r1, #65535
	mla	r0, r2, r1, r0
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	rsb	r1, r2, r1, lsl #13
	add	r1, r1, #1024
	add	r0, r0, r3
	sub	r2, r1, r0
	add	r0, r0, r1
	asr	r2, r2, #11
	asr	r0, r0, #11
	str	r0, [r4, #-128]
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	str	r2, [r4, #-96]
	add	r4, r4, #4
	subs	r0, r0, #1
	str	r0, [sp, #40]                   @ 4-byte Spill
	bne	.Lj12BB1_180
@ %bb.181:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r7, [sp, #44]                   @ 4-byte Reload
	mov	r0, #0
	str	r0, [sp, #40]                   @ 4-byte Spill
.Lj12BB1_182:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_100 Depth=3
                                        @         Parent Loop BB1_102 Depth=4
                                        @           Parent Loop BB1_104 Depth=5
                                        @ =>          This Inner Loop Header: Depth=6
	ldr	r1, [r7, #-24]
	movw	r0, #12299
	ldr	r3, [r7]
	movw	r11, #58163
	movt	r11, #65535
	ldr	r5, [r7, #-16]
	mul	r0, r1, r0
	add	r2, r1, r3
	str	r2, [sp, #20]                   @ 4-byte Spill
	add	r4, r5, r3
	ldr	r6, [r7, #-20]
	mla	r2, r2, r11, r0
	ldr	r11, [r7, #-8]
	movw	r0, #62340
	add	r1, r1, r11
	movt	r0, #65535
	add	r10, r1, r4
	str	r3, [sp, #12]                   @ 4-byte Spill
	mul	r1, r1, r0
	movw	r0, #9633
	ldr	r3, [r7, #-4]
	ldr	lr, [r7, #-28]
	mla	r0, r10, r0, r1
	add	r1, r3, r6
	str	r0, [sp]                        @ 4-byte Spill
	add	r8, r2, r0
	movw	r0, #6270
	mul	r2, r6, r0
	movw	r0, #4433
	mla	r6, r1, r0, r2
	ldr	r0, [r7, #-12]
	add	r2, r0, lr
	str	r2, [sp, #8]                    @ 4-byte Spill
	sub	r0, lr, r0
	str	r6, [sp, #4]                    @ 4-byte Spill
	add	r6, r6, r2, lsl #13
	add	r6, r6, #131072
	sub	r2, r6, r8
	asr	r2, r2, #18
	str	r2, [r7]
	add	r2, r8, r6
	str	r2, [sp, #16]                   @ 4-byte Spill
	movw	r6, #44541
	asr	r2, r2, #18
	movt	r6, #65535
	str	r2, [sp, #24]                   @ 4-byte Spill
	str	r2, [r7, #-28]
	movw	r2, #25172
	mul	r2, r5, r2
	add	r5, r5, r11
	mla	r2, r5, r6, r2
	movw	r6, #49467
	movt	r6, #65535
	mul	r6, r4, r6
	movw	r4, #9633
	mla	r8, r10, r4, r6
	ldr	r6, [sp, #28]                   @ 4-byte Reload
	movw	r4, #4433
	mov	r10, #128
	mul	r3, r3, r6
	add	r2, r2, r8
	mla	r1, r1, r4, r3
	add	r3, r1, r0, lsl #13
	rsb	r0, r1, r0, lsl #13
	add	r3, r3, #131072
	add	r0, r0, #131072
	sub	r6, r3, r2
	add	r2, r2, r3
	asr	r6, r6, #18
	asr	r3, r2, #18
	str	r6, [r7, #-4]
	movw	r6, #16819
	mul	r4, r11, r6
	movw	r6, #44541
	movt	r6, #65535
	add	r2, r10, r2, asr #18
	str	r3, [r7, #-24]
	mla	r4, r5, r6, r4
	ldr	r6, [sp]                        @ 4-byte Reload
	ldr	r5, [sp, #40]                   @ 4-byte Reload
	cmp	r2, #255
	add	r4, r4, r6
	ldr	r6, [sp, #24]                   @ 4-byte Reload
	sub	r1, r0, r4
	add	r0, r4, r0
	ldr	r4, [sp, #20]                   @ 4-byte Reload
	asr	r1, r1, #18
	asr	r0, r0, #18
	str	r1, [r7, #-8]
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	str	r0, [r7, #-20]
	movw	r0, #2446
	mul	r0, r1, r0
	movw	r1, #58163
	movt	r1, #65535
	mla	r0, r4, r1, r0
	ldr	r1, [sp, #8]                    @ 4-byte Reload
	ldr	r4, [sp, #4]                    @ 4-byte Reload
	rsb	r1, r4, r1, lsl #13
	add	r1, r1, #131072
	add	r0, r0, r8
	mov	r8, #255
	sub	r4, r1, r0
	add	r0, r0, r1
	movhs	r2, r8
	cmn	r3, #128
	asr	r4, r4, #18
	asr	r1, r0, #18
	str	r4, [r7, #-12]
	movwlt	r2, #0
	ldr	r4, [sp, #36]                   @ 4-byte Reload
	add	r0, r10, r0, asr #18
	str	r1, [r7, #-16]
	add	r3, r4, r5
	strb	r2, [r3, #-2]
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	add	r2, r10, r2, asr #18
	cmp	r2, #255
	movhs	r2, r8
	cmn	r6, #128
	movwlt	r2, #0
	cmp	r0, #255
	strb	r2, [r3, #-3]
	movhs	r0, r8
	cmn	r1, #128
	ldr	r1, [r7, #-20]
	movwlt	r0, #0
	strb	r0, [r4, r5]
	add	r0, r1, #128
	cmp	r0, #255
	mov	r1, #255
	add	r5, r5, #16
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	str	r5, [sp, #40]                   @ 4-byte Spill
	strb	r1, [r3, #-1]
	mov	r1, #255
	ldr	r0, [r7, #-12]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #1]
	mov	r1, #255
	ldr	r0, [r7, #-8]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #2]
	mov	r1, #255
	ldr	r0, [r7, #-4]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #3]
	mov	r1, #255
	ldr	r0, [r7], #32
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	cmp	r5, #128
	strb	r1, [r3, #4]
	bne	.Lj12BB1_182
@ %bb.183:                              @   in Loop: Header=BB1_104 Depth=5
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	add	r0, r0, #8
	str	r0, [sp, #36]                   @ 4-byte Spill
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #32]                   @ 4-byte Spill
	ldrb	r0, [r0, #1]
	cmp	r1, r0
	blo	.Lj12BB1_104
@ %bb.184:                              @   in Loop: Header=BB1_102 Depth=4
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	ldrb	r3, [r1, #2]
	b	.Lj12BB1_186
.Lj12BB1_185:                              @   in Loop: Header=BB1_102 Depth=4
	mov	r0, #0
.Lj12BB1_186:                              @   in Loop: Header=BB1_102 Depth=4
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	ldr	r2, [sp, #80]                   @ 4-byte Reload
	add	r1, r1, #128
	str	r1, [sp, #112]                  @ 4-byte Spill
	add	r2, r2, #1
	uxtb	r1, r3
	cmp	r2, r1
	str	r2, [sp, #80]                   @ 4-byte Spill
	blo	.Lj12BB1_102
.Lj12BB1_187:                              @   in Loop: Header=BB1_100 Depth=3
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	add	r0, r0, #256
	str	r0, [sp, #116]                  @ 4-byte Spill
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #120]                  @ 4-byte Spill
	cmp	r1, r0
	bne	.Lj12BB1_100
.Lj12BB1_188:                              @   in Loop: Header=BB1_94 Depth=2
	ldr	lr, [sp, #72]                   @ 4-byte Reload
	mov	r8, #0
	b	.Lj12BB1_190
.Lj12BB1_189:                              @   in Loop: Header=BB1_190 Depth=3
	add	lr, lr, #16
	add	r8, r8, #1
	ldr	r0, [sp, #180]                  @ 4-byte Reload
	cmp	r8, r0
	beq	.Lj12BB1_199
.Lj12BB1_190:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB1_195 Depth 4
	ldr	r0, [sp, #176]                  @ 4-byte Reload
	add	r1, r8, r0
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	ldr	r2, [r0, #46]
	cmp	r1, r2
	bhs	.Lj12BB1_199
@ %bb.191:                              @   in Loop: Header=BB1_190 Depth=3
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	add	r1, r0, r1, lsl #1
	movw	r0, #65535
	ldrh	r1, [r1]
	cmp	r1, r0
	beq	.Lj12BB1_189
@ %bb.192:                              @   in Loop: Header=BB1_190 Depth=3
	ldr	r2, [sp, #132]                  @ 4-byte Reload
	mov	r6, #0
	ldr	r3, [sp, #168]                  @ 4-byte Reload
	mul	r10, r2, r1
	b	.Lj12BB1_195
.Lj12BB1_193:                              @   in Loop: Header=BB1_195 Depth=4
	add	r0, r10, r5
	ldr	r5, [sp, #204]                  @ 4-byte Reload
	usat	r2, #8, r2
	usat	r1, #8, r1
	add	r4, r0, r0, lsl #1
	ldr	r4, [r5, r4, lsl #2]!
	add	r2, r4, r2
	str	r2, [r5]
	ldr	r2, [sp, #200]                  @ 4-byte Reload
	add	r0, r2, r0, lsl #1
	ldrh	r2, [r0]
	add	r2, r2, #1
	strh	r2, [r0]
	ldr	r0, [r5, #4]
	ldr	r2, [r5, #8]
	add	r0, r0, r1
	str	r0, [r5, #4]
	usat	r0, #8, r7
	add	r0, r2, r0
	str	r0, [r5, #8]
.Lj12BB1_194:                              @   in Loop: Header=BB1_195 Depth=4
	add	r3, r3, #2
	add	r6, r6, #1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	cmp	r0, r6
	beq	.Lj12BB1_189
.Lj12BB1_195:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @       Parent Loop BB1_190 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r0, [sp, #212]                  @ 4-byte Reload
	add	r1, r0, r6
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	ldr	r2, [r0, #42]
	cmp	r1, r2
	bhs	.Lj12BB1_189
@ %bb.196:                              @   in Loop: Header=BB1_195 Depth=4
	ldrh	r5, [r3]
	movw	r0, #65535
	cmp	r5, r0
	beq	.Lj12BB1_194
@ %bb.197:                              @   in Loop: Header=BB1_195 Depth=4
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	ldrb	r2, [lr, r6]
	ldr	r1, [r0, #38]
	mov	r7, r2
	cmp	r1, #3
	mov	r1, r2
	bne	.Lj12BB1_193
@ %bb.198:                              @   in Loop: Header=BB1_195 Depth=4
	ldr	r0, [sp, #136]                  @ 4-byte Reload
	ldr	r4, [sp, #188]                  @ 4-byte Reload
	ldrb	r1, [r0, #5]
	ldrb	r7, [r0, #6]
	ldr	r0, [r4, #50]
	mul	r1, r6, r1
	ldr	r11, [r4, #54]
	mul	r7, r8, r7
	udiv	r0, r1, r0
	ldr	r1, [sp, #192]                  @ 4-byte Reload
	udiv	r7, r7, r11
	add	r0, r0, r7, lsl #4
	ldr	r7, [sp, #184]                  @ 4-byte Reload
	ldrb	r1, [r1, r0]
	ldrb	r0, [r7, r0]
	sub	r4, r1, #128
	movw	r1, #46802
	sub	r0, r0, #128
	mul	r1, r4, r1
	movw	r7, #22554
	smlabb	r1, r0, r7, r1
	movw	r7, #58065
	mul	r0, r0, r7
	mov	r7, #32768
	sub	r1, r1, #32768
	sub	r1, r2, r1, asr #16
	add	r0, r7, r0, lsl #1
	add	r7, r2, r0, asr #16
	movw	r0, #26345
	movt	r0, #1
	mul	r0, r4, r0
	add	r0, r0, #32768
	add	r2, r2, r0, asr #16
	b	.Lj12BB1_193
.Lj12BB1_199:                              @   in Loop: Header=BB1_94 Depth=2
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	ldr	r1, [sp, #212]                  @ 4-byte Reload
	add	r1, r1, r0
	str	r1, [sp, #212]                  @ 4-byte Spill
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	add	r1, r1, r0
	str	r1, [sp, #168]                  @ 4-byte Spill
	ldr	r1, [sp, #100]                  @ 4-byte Reload
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #100]                  @ 4-byte Spill
	cmp	r1, r0
	blo	.Lj12BB1_94
	b	.Lj12BB1_92
.Lj12BB1_200:                              @   in Loop: Header=BB1_94 Depth=2
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r4, #0
	add	r1, r1, #1
	b	.Lj12BB1_202
.Lj12BB1_201:                              @   in Loop: Header=BB1_202 Depth=3
	add	r1, r1, #1
.Lj12BB1_202:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	cmp	r1, r2
	bhs	.Lj12BB1_1
@ %bb.203:                              @   in Loop: Header=BB1_202 Depth=3
	ldrb	r2, [r1, #-1]
	cmp	r2, #255
	bne	.Lj12BB1_201
@ %bb.204:                              @   in Loop: Header=BB1_202 Depth=3
	ldrb	r2, [r1]
	sub	r2, r2, #216
	cmn	r2, #9
	bls	.Lj12BB1_201
@ %bb.205:                              @   in Loop: Header=BB1_94 Depth=2
	add	r1, r1, #1
	str	r1, [sp, #216]                  @ 4-byte Spill
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	ldr	r1, [r1, #38]
	cmp	r1, #0
	beq	.Lj12BB1_208
@ %bb.206:                              @   in Loop: Header=BB1_94 Depth=2
	ldr	r2, [sp, #136]                  @ 4-byte Reload
.Lj12BB1_207:                              @   Parent Loop BB1_91 Depth=1
                                        @     Parent Loop BB1_94 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	mov	r9, #0
	subs	r1, r1, #1
	str	r9, [r2], #12
	bne	.Lj12BB1_207
	b	.Lj12BB1_209
.Lj12BB1_208:                              @   in Loop: Header=BB1_94 Depth=2
	mov	r9, #0
.Lj12BB1_209:                              @   in Loop: Header=BB1_94 Depth=2
	mov	r12, #0
	mov	r1, #0
	str	r1, [sp, #160]                  @ 4-byte Spill
	b	.Lj12BB1_97
.Lj12BB1_210:
	mov	r4, #0
	b	.Lj12BB1_1
.Lj12func_end1:
	.size	jd_thumb, .Lj12func_end1-jd_thumb
                                        @ -- End function
	.p2align	2                               @ -- Begin function build_huff
	.type	build_huff,%function
build_huff:                             @ @build_huff
@ %bb.0:
	push	{r4, r5, r6, r7, r11, lr}
	mov	lr, r0
	mov	r0, #0
	movw	r2, #418
	mov	r12, #1
	mov	r1, #0
	mov	r3, #0
	mov	r4, #0
.Lj12BB2_1:                                @ =>This Inner Loop Header: Depth=1
	add	r5, lr, r2
	add	r6, lr, r1, lsl #2
	strh	r4, [r5]
	add	r5, lr, r1
	str	r3, [r6, #352]
	add	r1, r1, #1
	ldrb	r5, [r5, #1]
	add	r4, r4, r5
	cmp	r5, #0
	sub	r7, r4, #1
	mvneq	r7, #0
	cmp	r4, r12, lsl r1
	str	r7, [r6, #280]
	bgt	.Lj12BB2_4
@ %bb.2:                                @   in Loop: Header=BB2_1 Depth=1
	add	r3, r3, r5
	add	r2, r2, #2
	lsl	r4, r4, #1
	cmp	r1, #16
	bne	.Lj12BB2_1
@ %bb.3:
	cmp	r3, #256
	mvn	r1, #-2147483648
	movle	r0, #1
	str	r1, [lr, #344]
	strble	r0, [lr, #450]
.Lj12BB2_4:
	pop	{r4, r5, r6, r7, r11, pc}
.Lj12func_end2:
	.size	build_huff, .Lj12func_end2-build_huff
                                        @ -- End function
	.p2align	2                               @ -- Begin function crop_maps
	.type	crop_maps,%function
crop_maps:                              @ @crop_maps
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	movw	r3, #4172
	ldr	r8, [r0, r3]!
	ldr	r10, [r0, #4]
	umull	r3, r7, r8, r2
	umull	r6, r5, r10, r1
	subs	r3, r6, r3
	sbcs	r3, r5, r7
	bhs	.Lj12BB3_2
@ %bb.1:
	mul	r3, r10, r1
	mov	r9, #0
	mov	lr, r10
	udiv	r12, r3, r2
	sub	r3, r8, r12
	lsr	r11, r3, #1
	b	.Lj12BB3_3
.Lj12BB3_2:
	mul	r3, r8, r2
	mov	r11, #0
	mov	r12, r8
	udiv	lr, r3, r1
	sub	r3, r10, lr
	lsr	r9, r3, #1
.Lj12BB3_3:
	cmp	r12, r1
	mov	r5, #0
	cmphs	lr, r2
	bhs	.Lj12BB3_5
.Lj12BB3_4:
	mov	r0, r5
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lj12BB3_5:
	cmp	r8, #0
	beq	.Lj12BB3_10
@ %bb.6:
	movw	r3, #54612
	add	r4, r11, r12
	movt	r3, #12
	add	r6, r0, r3
	mul	r3, r11, r1
	mov	r7, #0
	rsb	r3, r3, #0
	b	.Lj12BB3_8
.Lj12BB3_7:                                @   in Loop: Header=BB3_8 Depth=1
	add	r7, r7, #1
	add	r3, r3, r1
	strh	r5, [r6], #2
	cmp	r8, r7
	beq	.Lj12BB3_10
.Lj12BB3_8:                                @ =>This Inner Loop Header: Depth=1
	movw	r5, #65535
	cmp	r7, r11
	blo	.Lj12BB3_7
@ %bb.9:                                @   in Loop: Header=BB3_8 Depth=1
	cmp	r7, r4
	udivlo	r5, r3, r12
	b	.Lj12BB3_7
.Lj12BB3_10:
	mov	r5, #1
	cmp	r10, #0
	beq	.Lj12BB3_4
@ %bb.11:
	mul	r3, r9, r2
	movw	r1, #5460
	movt	r1, #13
	add	r0, r0, r1
	add	r1, r9, lr
	mov	r4, #0
	rsb	r3, r3, #0
	b	.Lj12BB3_13
.Lj12BB3_12:                               @   in Loop: Header=BB3_13 Depth=1
	add	r4, r4, #1
	add	r3, r3, r2
	strh	r7, [r0], #2
	cmp	r10, r4
	beq	.Lj12BB3_4
.Lj12BB3_13:                               @ =>This Inner Loop Header: Depth=1
	movw	r7, #65535
	cmp	r4, r9
	blo	.Lj12BB3_12
@ %bb.14:                               @   in Loop: Header=BB3_13 Depth=1
	cmp	r4, r1
	udivlo	r7, r3, lr
	b	.Lj12BB3_12
.Lj12func_end3:
	.size	crop_maps, .Lj12func_end3-crop_maps
                                        @ -- End function
	.type	ZZ,%object                      @ @ZZ
    .p2align 4                          @ 原来的只读常量段，并进 .text
ZZ:
	.ascii	"\000\001\b\020\t\002\003\n\021\030 \031\022\013\004\005\f\023\032!(0)\"\033\024\r\006\007\016\025\034#*1892+$\035\026\017\027\036%,3:;4-&\037'.5<=6/7>?"
	.size	ZZ, 64

