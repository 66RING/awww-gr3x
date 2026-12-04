@ 由 tools/build_tex.py 从 src/tex_fx10.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	tex_run                         @ -- Begin function tex_run
	.p2align	2
	.type	tex_run,%function
tex_run:                                @ @tex_run
@ %bb.0:
	ldr	r1, [r0, #4]
	cmp	r1, #3
	ldrls	r1, [r0, #8]
	cmpls	r1, #3
	bls	.LBB0_2
.LBB0_1:
	mov	r1, #225
	str	r1, [r0, #60]
	mov	r0, r1
	bx	lr
.LBB0_2:
	ldr	r1, [r0, #12]
	cmp	r1, #2
	ldrls	r1, [r0, #16]
	cmpls	r1, #8
	bhs	.LBB0_1
@ %bb.3:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #172
	movw	r1, #91
	ldr	r7, [r0]
	movt	r1, #32768
	add	r2, r7, r1
	orr	r1, r1, #1426063360
	cmp	r2, r1
	blo	.LBB0_13
@ %bb.4:
	ands	r1, r7, #3
	bne	.LBB0_13
@ %bb.5:
	add	r1, r7, #91
	lsr	r2, r7, #20
	cmp	r2, r1, lsr #20
	bhi	.LBB0_10
@ %bb.6:
	lsr	r3, r1, #20
	movw	r1, #16384
	movt	r1, #21248
	orr	r1, r1, r2, lsl #2
	sub	r2, r3, r2
	add	r2, r2, #1
	movw	r3, #32771
.LBB0_7:                                @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r1]
	and	r5, r6, r3
	cmp	r5, #2
	bne	.LBB0_13
@ %bb.8:                                @   in Loop: Header=BB0_7 Depth=1
	ands	r6, r6, #3072
	beq	.LBB0_13
@ %bb.9:                                @   in Loop: Header=BB0_7 Depth=1
	add	r1, r1, #4
	subs	r2, r2, #1
	bne	.LBB0_7
.LBB0_10:
	ldr	r4, [r7, #52]
	movw	r1, #2888
	str	r0, [sp, #44]                   @ 4-byte Spill
	mov	r0, r4
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_14
@ %bb.11:
	ldrb	r0, [r4, #2777]
	ldrb	r6, [r4, #2880]
	ldrb	r1, [r4, #2788]
	orr	r0, r6, r0
	ldrb	r2, [r4, #2789]
	orr	r0, r0, r1
	ldrb	r3, [r4, #2790]
	orr	r0, r0, r2
	ldrb	r1, [r4, #2791]
	orr	r0, r0, r3
	orr	r0, r0, r1
	ldrb	r1, [r4, #2792]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2793]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2794]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2795]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2796]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2797]
	orr	r0, r0, r1
	ldrb	r1, [r4, #2798]
	orrs	r0, r0, r1
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	beq	.LBB0_15
@ %bb.12:
	mov	r1, #227
	b	.LBB0_21
.LBB0_13:
	mov	r1, #225
	b	.LBB0_21
.LBB0_14:
	mov	r1, #226
	b	.LBB0_20
.LBB0_15:
	ldr	r10, [r7, #60]
	tst	r10, #3
	bne	.LBB0_18
@ %bb.16:
	mov	r0, r10
	mov	r1, #24
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_18
@ %bb.17:
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	ldr	r0, [r10]
	str	r0, [r1, #64]
	ldr	r0, [r10, #4]
	str	r0, [r1, #68]
	ldr	r0, [r10, #8]
	str	r0, [r1, #72]
	ldr	r0, [r10, #12]
	str	r0, [r1, #76]
	ldr	r0, [r10, #16]
	str	r0, [r1, #80]
	ldr	r0, [r10, #20]
	str	r0, [r1, #84]
.LBB0_18:
	ldr	r6, [r7, #56]
	mov	r1, #16
	ldr	r4, [r7, #76]
	mov	r0, r6
	bl	ram_ok
	cmp	r0, #0
	ldrbne	r0, [r6, #12]
	cmpne	r0, #0
	bne	.LBB0_23
.LBB0_19:
	mov	r1, #229
.LBB0_20:
	ldr	r0, [sp, #44]                   @ 4-byte Reload
.LBB0_21:
	str	r1, [r0, #60]
.LBB0_22:
	add	sp, sp, #172
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	mov	r0, r1
	bx	lr
.LBB0_23:
	mov	r0, r4
	mov	r1, #20
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_19
@ %bb.24:
	ldrb	r0, [r4, #16]
	cmp	r0, #1
	bne	.LBB0_19
@ %bb.25:
	add	r9, sp, #76
	mov	r0, r10
	mov	r2, #640
	mov	r3, #480
	mov	r1, r9
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB0_67
@ %bb.26:
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	movw	r6, #34079
	add	r11, r7, #64
	add	r5, sp, #48
	mov	r4, #0
	mov	r8, #1
	movt	r6, #20971
	add	r0, r9, #20
	str	r0, [sp, #20]                   @ 4-byte Spill
	str	r10, [sp, #24]                  @ 4-byte Spill
	str	r11, [sp, #16]                  @ 4-byte Spill
	b	.LBB0_29
.LBB0_27:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r12, [sp, #44]                  @ 4-byte Reload
.LBB0_28:                               @   in Loop: Header=BB0_29 Depth=1
	add	r4, r4, #1
	cmp	r4, #3
	beq	.LBB0_42
.LBB0_29:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_35 Depth 2
	ldr	r0, [r11, r4, lsl #2]
	cmp	r0, r10
	beq	.LBB0_28
@ %bb.30:                               @   in Loop: Header=BB0_29 Depth=1
	mov	r1, r5
	mov	r2, #320
	mov	r3, #160
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB0_27
@ %bb.31:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r1, [sp, #84]
	ldr	r7, [sp, #88]
	ldr	r3, [sp, #60]
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	mul	r0, r1, r7
	umull	r2, r0, r0, r6
	ldr	r2, [sp, #56]
	mul	r7, r7, r2
	mls	r1, r1, r3, r7
	cmp	r1, #0
	rsbmi	r1, r1, #0
	cmp	r1, r0, lsr #5
	bhi	.LBB0_28
@ %bb.32:                               @   in Loop: Header=BB0_29 Depth=1
	cmp	r8, #0
	beq	.LBB0_40
@ %bb.33:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r7, [sp, #68]
	mvn	r0, #0
	str	r4, [sp, #28]                   @ 4-byte Spill
	subs	r7, r7, #1
	ldr	r6, [sp, #52]
	movwne	r7, #1
	ldr	r4, [sp, #48]
	ldr	r1, [sp, #64]
	add	r7, r0, r3, lsr r7
	sub	r3, r3, #1
	str	r6, [sp, #40]                   @ 4-byte Spill
	add	r6, r2, r6
	add	r2, r2, r4
	mla	r0, r7, r1, r6
	ldr	r5, [sp, #20]                   @ 4-byte Reload
	mov	r6, #0
	mla	r7, r1, r3, r2
	mov	r3, r8
	str	r8, [sp, #32]                   @ 4-byte Spill
	str	r0, [sp, #36]                   @ 4-byte Spill
	b	.LBB0_35
.LBB0_34:                               @   in Loop: Header=BB0_35 Depth=2
	orr	r6, r2, r6
	add	r5, r5, #24
	subs	r3, r3, #1
	beq	.LBB0_39
.LBB0_35:                               @   Parent Loop BB0_29 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	lr, [r5, #-8]
	ldr	r11, [r5, #-20]
	ldr	r1, [r5, #-12]
	sub	r0, lr, #1
	ldr	r9, [r5, #-4]
	cmp	r7, r11
	add	r2, r1, r11
	ldr	r10, [r5, #-16]
	mla	r8, r0, r9, r2
	mov	r2, #1
	cmphi	r8, r4
	bhi	.LBB0_34
@ %bb.36:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [r5]
	mvn	r12, #0
	add	r1, r1, r10
	subs	r0, r0, #1
	movwne	r0, #1
	cmp	r7, r10
	add	r0, r12, lr, lsr r0
	mla	r1, r0, r9, r1
	cmphi	r1, r4
	bhi	.LBB0_34
@ %bb.37:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	cmp	r8, r0
	ldrhi	r0, [sp, #36]                   @ 4-byte Reload
	cmphi	r0, r11
	bhi	.LBB0_34
@ %bb.38:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	cmp	r0, r10
	mov	r0, #0
	movwhi	r0, #1
	cmp	r1, r2
	mov	r1, #0
	movwhi	r1, #1
	and	r2, r1, r0
	b	.LBB0_34
.LBB0_39:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r8, [sp, #32]                   @ 4-byte Reload
	add	r9, sp, #76
	ldr	r10, [sp, #24]                  @ 4-byte Reload
	add	r5, sp, #48
	ldr	r11, [sp, #16]                  @ 4-byte Reload
	cmp	r6, #0
	ldr	r4, [sp, #28]                   @ 4-byte Reload
	bne	.LBB0_41
.LBB0_40:                               @   in Loop: Header=BB0_29 Depth=1
	add	r0, r8, r8, lsl #1
	mov	r1, r5
	add	r8, r8, #1
	add	r12, r9, r0, lsl #3
	ldm	r1, {r0, r2, r3, r5, r6, r7}
	stm	r12, {r0, r2, r3, r5, r6, r7}
	add	r5, sp, #48
.LBB0_41:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	movw	r6, #34079
	movt	r6, #20971
	b	.LBB0_28
.LBB0_42:
	ldr	r0, [r12, #52]
	mov	r1, #0
	str	r1, [sp, #24]                   @ 4-byte Spill
	cmp	r0, #0
	str	r1, [sp, #28]                   @ 4-byte Spill
	beq	.LBB0_45
@ %bb.43:
	tst	r0, #3
	str	r1, [sp, #28]                   @ 4-byte Spill
	bne	.LBB0_45
@ %bb.44:
	mov	r1, #98304
	bl	ram_ok
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	str	r0, [sp, #28]                   @ 4-byte Spill
.LBB0_45:
	ldr	r5, [r12, #96]
	ldr	r4, [sp, #88]
	ldr	r0, [sp, #84]
	cmp	r5, #0
	str	r0, [sp, #12]                   @ 4-byte Spill
	beq	.LBB0_48
@ %bb.46:
	tst	r5, #3
	bne	.LBB0_48
@ %bb.47:
	mov	r0, r5
	mov	r1, #16
	bl	ram_ok
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	str	r0, [sp, #24]                   @ 4-byte Spill
.LBB0_48:
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	cmp	r8, #0
	str	r5, [sp, #16]                   @ 4-byte Spill
	orr	r0, r0, r4, lsl #16
	str	r0, [sp, #8]                    @ 4-byte Spill
	beq	.LBB0_64
@ %bb.49:
	ldr	r3, [r12, #20]
	movw	r4, #4185
	ldr	r7, [r12, #24]
	mov	r2, #1000
	ldr	r6, [r12, #28]
	mul	r3, r3, r4
	movw	r4, #44640
	ldr	r1, [r12, #40]
	mul	r7, r7, r4
	ldr	r5, [r12, #32]
	ldr	r0, [r12, #44]
	mla	r0, r1, r2, r0
	movw	r1, #17767
	movt	r1, #291
	movw	r2, #11577
	mov	r4, #0
	add	r3, r7, r3, lsl #7
	mov	r7, #1440
	mla	r3, r6, r7, r3
	rsb	r7, r5, r5, lsl #4
	add	r0, r0, r1
	movw	r1, #15469
	movt	r2, #10618
	eor	r0, r0, r0, lsr #15
	movt	r1, #11291
	str	r8, [sp, #32]                   @ 4-byte Spill
	add	r3, r3, r7, lsl #2
	ldr	r7, [r12, #36]
	mul	r0, r0, r1
	add	r3, r3, r7
	eor	r3, r3, r3, lsr #15
	mul	r1, r3, r1
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r2
	eor	r1, r1, r1, lsr #12
	mul	r1, r1, r2
	eor	r2, r0, r1
	eor	r1, r1, r2, lsr #15
	eor	r0, r1, r0
	str	r0, [sp, #20]                   @ 4-byte Spill
	b	.LBB0_51
.LBB0_50:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r2, r7
	str	r0, [sp]
	mov	r0, r5
	ldr	r5, [sp, #44]                   @ 4-byte Reload
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	mov	r1, r5
	bl	process
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [r5, #56]
	blx	r2
	ldr	r2, [r5, #56]
	mov	r0, r6
	mov	r1, r10
	blx	r2
	ldr	r8, [sp, #32]                   @ 4-byte Reload
	add	r4, r4, #1
	add	r9, sp, #76
	mov	r12, r5
	cmp	r4, r8
	beq	.LBB0_64
.LBB0_51:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_53 Depth 2
                                        @     Child Loop BB0_56 Depth 2
	add	r0, r4, r4, lsl #1
	mov	r7, #256
	cmp	r4, #0
	add	r5, r9, r0, lsl #3
	ldr	r9, [sp, #24]                   @ 4-byte Reload
	ldr	r10, [r5, #8]
	beq	.LBB0_58
@ %bb.52:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	lsl	r0, r10, #16
	mov	r2, #1073741824
	udiv	r0, r0, r1
.LBB0_53:                               @   Parent Loop BB0_51 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r2
	lsr	r2, r2, #2
	cmp	r1, r0
	bhi	.LBB0_53
@ %bb.54:                               @   in Loop: Header=BB0_51 Depth=1
	mov	r9, #0
	mov	r7, #0
	cmp	r1, #0
	beq	.LBB0_57
@ %bb.55:                               @   in Loop: Header=BB0_51 Depth=1
	mov	r2, #0
.LBB0_56:                               @   Parent Loop BB0_51 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r3, r2, r1
	add	r7, r1, r2, lsr #1
	cmp	r0, r3
	lsrlo	r7, r2, #1
	subhs	r0, r0, r3
	lsrs	r1, r1, #2
	mov	r2, r7
	bne	.LBB0_56
.LBB0_57:                               @   in Loop: Header=BB0_51 Depth=1
	cmp	r7, #64
	mov	r0, #256
	movls	r7, #64
	cmp	r7, #256
	movhs	r7, r0
.LBB0_58:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r6, [r5, #12]
	mov	r8, r12
	ldr	r11, [r5, #16]
	sub	r1, r6, #1
	ldr	r0, [r5]
	ldr	r2, [r12, #56]
	mla	r1, r1, r11, r10
	str	r0, [sp, #40]                   @ 4-byte Spill
	str	r1, [sp, #36]                   @ 4-byte Spill
	blx	r2
	ldr	r0, [r5, #20]
	mvn	r1, #0
	ldr	r2, [r5, #4]
	subs	r0, r0, #1
	movwne	r0, #1
	add	r0, r1, r6, lsr r0
	mov	r6, r2
	ldr	r2, [r8, #56]
	mla	r10, r0, r11, r10
	mov	r0, r6
	mov	r1, r10
	blx	r2
	cmp	r9, #0
	beq	.LBB0_50
@ %bb.59:                               @   in Loop: Header=BB0_51 Depth=1
	mov	r0, r5
	bl	fp
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	ldr	r2, [sp, #8]                    @ 4-byte Reload
	ldr	r1, [r1, #4]
	cmp	r1, r2
	bne	.LBB0_50
@ %bb.60:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	ldr	r1, [r1, #8]
	cmp	r1, r0
	bne	.LBB0_50
@ %bb.61:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	ldr	r2, [sp, #44]                   @ 4-byte Reload
	ldr	r1, [r1, #12]
	ldr	r2, [r2, #92]
	sub	r2, r2, r1
	lsr	r2, r2, #4
	cmp	r2, #124
	bhi	.LBB0_50
@ %bb.62:                               @   in Loop: Header=BB0_51 Depth=1
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	ldr	r2, [r2]
	eor	r2, r3, r2
	eor	r0, r2, r0
	eor	r0, r0, r1
	movw	r1, #58889
	movt	r1, #16727
	cmp	r0, r1
	bne	.LBB0_50
@ %bb.63:
	mov	r1, #230
	b	.LBB0_68
.LBB0_64:
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB0_66
@ %bb.65:
	add	r0, sp, #76
	bl	fp
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	ldr	r12, [sp, #44]                  @ 4-byte Reload
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	str	r0, [r2, #8]
	str	r3, [r2, #4]
	ldr	r1, [r12, #92]
	str	r1, [r2, #12]
	eor	r0, r0, r1
	movw	r1, #58889
	eor	r0, r0, r3
	movt	r1, #16727
	eor	r0, r0, r1
	str	r0, [r2]
.LBB0_66:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	orr	r0, r0, r8, lsl #8
	orr	r1, r0, #160
	b	.LBB0_69
.LBB0_67:
	mov	r1, #228
.LBB0_68:
	ldr	r12, [sp, #44]                  @ 4-byte Reload
.LBB0_69:
	str	r1, [r12, #60]
	b	.LBB0_22
.Lfunc_end0:
	.size	tex_run, .Lfunc_end0-tex_run
                                        @ -- End function
	.p2align	2                               @ -- Begin function ram_ok
	.type	ram_ok,%function
ram_ok:                                 @ @ram_ok
@ %bb.0:
	mov	r2, r0
	mov	r0, #0
	cmp	r2, #1426063360
	blo	.LBB1_6
@ %bb.1:
	cmp	r1, #0
	beq	.LBB1_6
@ %bb.2:
	adds	r1, r1, r2
	bhs	.LBB1_6
@ %bb.3:
	cmp	r1, #-2147483648
	bxhi	lr
.LBB1_4:
	sub	r1, r1, #1
	lsr	r2, r2, #20
	cmp	r2, r1, lsr #20
	bls	.LBB1_7
@ %bb.5:
	mov	r0, #1
.LBB1_6:
	bx	lr
.LBB1_7:
	push	{r11, lr}
	lsr	r3, r1, #20
	movw	r1, #16384
	movt	r1, #21248
	movw	r12, #32771
	orr	r1, r1, r2, lsl #2
	sub	r2, r3, r2
	add	lr, r2, #1
.LBB1_8:                                @ =>This Inner Loop Header: Depth=1
	ldr	r3, [r1]
	and	r2, r3, r12
	cmp	r2, #2
	popne	{r11, pc}
.LBB1_9:                                @   in Loop: Header=BB1_8 Depth=1
	ands	r2, r3, #3072
	beq	.LBB1_12
@ %bb.10:                               @   in Loop: Header=BB1_8 Depth=1
	add	r1, r1, #4
	subs	lr, lr, #1
	bne	.LBB1_8
@ %bb.11:
	mov	r0, #1
.LBB1_12:
	pop	{r11, pc}
.Lfunc_end1:
	.size	ram_ok, .Lfunc_end1-ram_ok
                                        @ -- End function
	.p2align	2                               @ -- Begin function desc_ok
	.type	desc_ok,%function
desc_ok:                                @ @desc_ok
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, lr}
	movw	r6, #23
	mov	r12, r0
	add	r7, r0, #-2147483625
	mov	r0, #0
	movt	r6, #54528
	cmp	r7, r6
	blo	.LBB2_9
@ %bb.1:
	ands	r7, r12, #3
	bne	.LBB2_9
@ %bb.2:
	add	r7, r12, #23
	lsr	r6, r12, #20
	cmp	r6, r7, lsr #20
	bhi	.LBB2_7
@ %bb.3:
	lsr	r5, r7, #20
	movw	r7, #16384
	movt	r7, #21248
	movw	lr, #32771
	orr	r7, r7, r6, lsl #2
	sub	r6, r5, r6
	add	r6, r6, #1
.LBB2_4:                                @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r7]
	and	r5, r4, lr
	cmp	r5, #2
	bne	.LBB2_9
@ %bb.5:                                @   in Loop: Header=BB2_4 Depth=1
	ands	r4, r4, #3072
	beq	.LBB2_9
@ %bb.6:                                @   in Loop: Header=BB2_4 Depth=1
	add	r7, r7, #4
	subs	r6, r6, #1
	bne	.LBB2_4
.LBB2_7:
	ldrb	r6, [r12]
	sub	r7, r6, #3
	cmn	r7, #2
	blo	.LBB2_9
@ %bb.8:
	ldrh	r7, [r12, #16]
	cmp	r2, r7
	ldrhls	r4, [r12, #18]
	cmpls	r3, r4
	bls	.LBB2_10
.LBB2_9:
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.LBB2_10:
	cmp	r7, #8192
	cmpls	r4, #8192
	bhi	.LBB2_9
@ %bb.11:
	orr	r2, r4, r7
	tst	r2, #1
	bne	.LBB2_9
@ %bb.12:
	ldrh	r5, [r12, #20]
	cmp	r5, r7
	blo	.LBB2_9
@ %bb.13:
	cmp	r5, #8192
	bhi	.LBB2_9
@ %bb.14:
	ands	r2, r5, #1
	bne	.LBB2_9
@ %bb.15:
	ldr	r9, [r12, #8]
	ldr	r10, [r12, #4]
	orr	r2, r9, r10
	tst	r2, #1
	bne	.LBB2_9
@ %bb.16:
	sub	r0, r4, #1
	str	r6, [r1, #20]
	str	r5, [r1, #16]
	mla	r8, r0, r5, r7
	str	r4, [r1, #12]
	str	r7, [r1, #8]
	str	r9, [r1, #4]
	mov	r0, r10
	str	r10, [r1]
	mov	r1, r8
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB2_19
@ %bb.17:
	subs	r0, r6, #1
	mvn	r1, #0
	movwne	r0, #1
	add	r0, r1, r4, lsr r0
	mla	r7, r0, r5, r7
	mov	r0, r9
	mov	r1, r7
	bl	ram_ok
	cmp	r0, #0
	mov	r0, #0
	beq	.LBB2_9
@ %bb.18:
	add	r0, r7, r9
	add	r2, r8, r10
	cmp	r10, r0
	mov	r0, #0
	movwhs	r0, #1
	mov	r1, #0
	cmp	r9, r2
	movwhs	r1, #1
	orr	r0, r1, r0
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.LBB2_19:
	mov	r0, #0
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lfunc_end2:
	.size	desc_ok, .Lfunc_end2-desc_ok
                                        @ -- End function
	.p2align	2                               @ -- Begin function fp
	.type	fp,%function
fp:                                     @ @fp
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #28
	ldr	r5, [r0, #8]
	movw	r12, #11577
	ldr	r1, [r0]
	movw	lr, #15469
	ldr	r2, [r0, #12]
	movt	r12, #10618
	ldr	r0, [r0, #16]
	movt	lr, #11291
	str	r0, [sp, #20]                   @ 4-byte Spill
	mov	r0, #13
	mul	r0, r5, r0
	str	r1, [sp, #24]                   @ 4-byte Spill
	lsr	r0, r0, #4
	str	r0, [sp, #16]                   @ 4-byte Spill
	mov	r0, #11
	mul	r0, r5, r0
	lsr	r0, r0, #4
	str	r0, [sp, #12]                   @ 4-byte Spill
	lsl	r0, r2, #1
	str	r0, [sp, #8]                    @ 4-byte Spill
	lsr	r0, r5, #4
	str	r0, [sp, #4]                    @ 4-byte Spill
	rsb	r0, r5, r5, lsl #4
	lsr	r0, r0, #4
	str	r0, [sp]                        @ 4-byte Spill
	add	r0, r5, r5, lsl #3
	lsr	r11, r0, #4
	rsb	r0, r5, r5, lsl #3
	lsr	r9, r0, #4
	add	r0, r5, r5, lsl #2
	lsr	r3, r0, #4
	add	r0, r5, r5, lsl #1
	mov	r5, #1792
	lsr	r4, r0, #4
	movw	r0, #31161
	movt	r0, #40503
.LBB3_1:                                @ =>This Inner Loop Header: Depth=1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	lsr	r6, r2, #4
	ldr	r7, [sp, #24]                   @ 4-byte Reload
	mla	r8, r6, r1, r7
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	ldrb	r10, [r8, r1]
	ldrb	r6, [r8, r4]
	add	r7, r5, r10
	sub	r7, r7, #1792
	add	r6, r5, r6
	eor	r7, r7, r0, lsr #15
	sub	r6, r6, #1536
	eor	r0, r7, r0
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	mul	r0, r0, lr
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r3]
	mul	r0, r0, lr
	add	r6, r5, r6
	sub	r6, r6, #1280
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r9]
	mul	r0, r0, lr
	add	r6, r5, r6
	sub	r6, r6, #1024
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r11]
	mul	r0, r0, lr
	add	r6, r5, r6
	sub	r6, r6, #768
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r1]
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	mul	r0, r0, lr
	add	r6, r5, r6
	sub	r6, r6, #512
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r1]
	ldr	r1, [sp]                        @ 4-byte Reload
	mul	r0, r0, lr
	add	r6, r5, r6
	sub	r6, r6, #256
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	ldrb	r6, [r8, r1]
	ldr	r1, [sp, #8]                    @ 4-byte Reload
	mul	r0, r0, lr
	add	r6, r5, r6
	add	r5, r5, #2048
	add	r2, r2, r1
	cmp	r5, #18176
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	eor	r6, r6, r0, lsr #15
	eor	r0, r6, r0
	mul	r0, r0, lr
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r12
	eor	r0, r0, r0, lsr #15
	bne	.LBB3_1
@ %bb.2:
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end3:
	.size	fp, .Lfunc_end3-fp
                                        @ -- End function
	.p2align	2                               @ -- Begin function process
	.type	process,%function
process:                                @ @process
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #380
	mov	r9, r1
	mov	r1, #0
	str	r1, [sp, #128]                  @ 4-byte Spill
	mov	r5, r2
	ldr	r8, [r0, #8]
	mov	r2, #0
	ldr	r6, [r0, #12]
	ldr	r1, [r9, #16]
	str	r2, [sp, #168]
	str	r2, [sp, #164]
	sub	r2, r1, #8
	cmn	r2, #7
	str	r3, [sp, #92]                   @ 4-byte Spill
	str	r9, [sp, #64]                   @ 4-byte Spill
	bhs	.LBB4_3
@ %bb.1:
	mov	r10, #0
	mov	lr, r6
	cmp	r1, #0
	bne	.LBB4_9
@ %bb.2:
	mov	lr, r6
	b	.LBB4_37
.LBB4_3:
	movw	r3, :lower16:(active_rect.AR-(.LPC4_0+8))
	movt	r3, :upper16:(active_rect.AR-(.LPC4_0+8))
.LPC4_0:
	add	r3, pc, r3
	ldrb	r1, [r3, r1, lsl #1]!
	ldrb	r3, [r3, #1]
	mul	r2, r6, r1
	mul	r7, r8, r3
	cmp	r7, r2
	bls	.LBB4_6
@ %bb.4:
	add	r1, r3, r2, lsl #1
	lsl	r2, r3, #1
	udiv	r1, r1, r2
	bic	r3, r1, #1
	mov	r1, #0
	cmp	r8, r3
	str	r1, [sp, #128]                  @ 4-byte Spill
	bls	.LBB4_22
@ %bb.5:
	sub	r1, r8, r3
	add	r2, sp, #168
	mov	r8, r3
	mov	lr, r6
	b	.LBB4_8
.LBB4_6:
	add	r2, r1, r7, lsl #1
	lsl	r1, r1, #1
	udiv	r1, r2, r1
	bic	lr, r1, #1
	mov	r1, #0
	cmp	r6, lr
	str	r1, [sp, #128]                  @ 4-byte Spill
	bls	.LBB4_22
@ %bb.7:
	sub	r1, r6, lr
	add	r2, sp, #164
.LBB4_8:
	mvn	r3, #1
	and	r1, r3, r1, lsr #1
	str	r1, [r2]
	ldr	r10, [sp, #168]
	ldr	r1, [sp, #164]
	str	r1, [sp, #128]                  @ 4-byte Spill
.LBB4_9:
	cmp	r6, #0
	beq	.LBB4_23
.LBB4_10:
	ldr	r2, [sp, #128]                  @ 4-byte Reload
	add	r1, r10, r8
	mov	r3, #0
	add	r12, r2, lr
	mov	r2, #0
	b	.LBB4_12
.LBB4_11:                               @   in Loop: Header=BB4_12 Depth=1
	ldr	r7, [r0, #12]
	add	r3, r3, #1
	cmp	r3, r7
	bhs	.LBB4_24
.LBB4_12:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_21 Depth 2
                                        @     Child Loop BB4_16 Depth 2
                                        @     Child Loop BB4_19 Depth 2
	ldr	r6, [r0, #16]
	ldr	r7, [r0]
	mla	r4, r6, r3, r7
	ldr	r7, [sp, #128]                  @ 4-byte Reload
	cmp	r3, r7
	blo	.LBB4_20
@ %bb.13:                               @   in Loop: Header=BB4_12 Depth=1
	cmp	r3, r12
	bhs	.LBB4_20
@ %bb.14:                               @   in Loop: Header=BB4_12 Depth=1
	cmp	r10, #0
	beq	.LBB4_17
@ %bb.15:                               @   in Loop: Header=BB4_12 Depth=1
	mov	r6, r10
	mov	r7, r4
.LBB4_16:                               @   Parent Loop BB4_12 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r7], #1
	subs	r6, r6, #1
	bne	.LBB4_16
.LBB4_17:                               @   in Loop: Header=BB4_12 Depth=1
	ldr	r7, [r0, #8]
	subs	r6, r7, r1
	beq	.LBB4_11
@ %bb.18:                               @   in Loop: Header=BB4_12 Depth=1
	sub	r6, r1, r7
	add	r7, r4, r10
	add	r7, r7, r8
.LBB4_19:                               @   Parent Loop BB4_12 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r7], #1
	adds	r6, r6, #1
	blo	.LBB4_19
	b	.LBB4_11
.LBB4_20:                               @   in Loop: Header=BB4_12 Depth=1
	ldr	r6, [r0, #8]
	cmp	r6, #0
	beq	.LBB4_11
.LBB4_21:                               @   Parent Loop BB4_12 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r4], #1
	subs	r6, r6, #1
	bne	.LBB4_21
	b	.LBB4_11
.LBB4_22:
	mov	r10, #0
	mov	lr, r6
	cmp	r6, #0
	bne	.LBB4_10
.LBB4_23:
	mov	r7, #0
.LBB4_24:
	ldr	r1, [r0, #20]
	subs	r1, r1, #1
	movwne	r1, #1
	lsrs	r1, r7, r1
	beq	.LBB4_37
@ %bb.25:
	ldr	r2, [sp, #128]                  @ 4-byte Reload
	mov	r3, lr
	add	lr, r10, r8
	mov	r9, r3
	add	r12, r2, r3
	mov	r3, #0
	mov	r7, #128
	b	.LBB4_27
.LBB4_26:                               @   in Loop: Header=BB4_27 Depth=1
	add	r3, r3, #1
	cmp	r3, r1
	beq	.LBB4_36
.LBB4_27:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_32 Depth 2
                                        @     Child Loop BB4_35 Depth 2
                                        @     Child Loop BB4_29 Depth 2
	ldr	r6, [r0, #16]
	ldr	r2, [r0, #4]
	ldr	r4, [r0, #20]
	mla	r2, r6, r3, r2
	subs	r6, r4, #1
	ldr	r4, [sp, #128]                  @ 4-byte Reload
	movwne	r6, #1
	cmp	r4, r3, lsl r6
	lslls	r6, r3, r6
	cmpls	r6, r12
	blo	.LBB4_30
@ %bb.28:                               @   in Loop: Header=BB4_27 Depth=1
	ldr	r6, [r0, #8]
	cmp	r6, #0
	beq	.LBB4_26
.LBB4_29:                               @   Parent Loop BB4_27 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r2], #1
	subs	r6, r6, #1
	bne	.LBB4_29
	b	.LBB4_26
.LBB4_30:                               @   in Loop: Header=BB4_27 Depth=1
	cmp	r10, #0
	beq	.LBB4_33
@ %bb.31:                               @   in Loop: Header=BB4_27 Depth=1
	mov	r6, r10
	mov	r4, r2
.LBB4_32:                               @   Parent Loop BB4_27 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r4], #1
	subs	r6, r6, #1
	bne	.LBB4_32
.LBB4_33:                               @   in Loop: Header=BB4_27 Depth=1
	ldr	r6, [r0, #8]
	subs	r4, r6, lr
	beq	.LBB4_26
@ %bb.34:                               @   in Loop: Header=BB4_27 Depth=1
	add	r2, r2, r10
	sub	r6, lr, r6
	add	r4, r2, r8
.LBB4_35:                               @   Parent Loop BB4_27 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r4], #1
	adds	r6, r6, #1
	blo	.LBB4_35
	b	.LBB4_26
.LBB4_36:
	mov	lr, r9
	ldr	r9, [sp, #64]                   @ 4-byte Reload
.LBB4_37:
	str	r0, [sp, #148]                  @ 4-byte Spill
	ldr	r0, [r9, #100]
	ldr	r1, [sp, #416]
	cmp	r0, #10
	str	r10, [sp, #104]                 @ 4-byte Spill
	str	r8, [sp, #120]                  @ 4-byte Spill
	str	lr, [sp, #108]                  @ 4-byte Spill
	bne	.LBB4_39
@ %bb.38:
	cmp	r1, #0
	bne	.LBB4_41
	b	.LBB4_149
.LBB4_39:
	cmp	r1, #0
	beq	.LBB4_100
@ %bb.40:
	cmp	r0, #36
	bne	.LBB4_100
.LBB4_41:
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	add	r9, lr, #1
	ldr	r2, [sp, #120]                  @ 4-byte Reload
	sub	r1, lr, #1
	mov	r10, #2
	mov	r8, #4
	ldr	r12, [r0, #48]
	add	r11, r2, #1
	sub	r2, r2, #1
	mov	r7, #5
	add	r0, r12, #524
	mvn	r6, #0
	add	r0, r0, #68608
	b	.LBB4_43
.LBB4_42:                               @   in Loop: Header=BB4_43 Depth=1
	add	r10, r10, #1
	sub	r6, r6, #1
	add	r9, r9, #1
	add	r11, r11, #1
	add	r7, r7, #2
	add	r8, r8, #2
	cmp	r10, #65
	beq	.LBB4_100
.LBB4_43:                               @ =>This Inner Loop Header: Depth=1
	add	r3, r1, r10
	udiv	r4, r3, r10
	cmp	r4, #2048
	str	r4, [sp, #152]                  @ 4-byte Spill
	bhi	.LBB4_42
@ %bb.44:                               @   in Loop: Header=BB4_43 Depth=1
	add	r3, r2, r10
	str	r3, [sp, #116]                  @ 4-byte Spill
	udiv	r4, r3, r10
	cmp	r4, #1024
	bhi	.LBB4_42
@ %bb.45:                               @   in Loop: Header=BB4_43 Depth=1
	ldr	r3, [sp, #152]                  @ 4-byte Reload
	mul	r3, r3, r4
	cmp	r3, #94208
	bhi	.LBB4_42
@ %bb.46:
	ldr	r3, [sp, #120]                  @ 4-byte Reload
	mov	r2, lr
	movw	r1, #10000
	str	r6, [sp, #44]                   @ 4-byte Spill
	cmp	r3, lr
	mul	r1, r10, r1
	movhi	r2, r3
	ldrh	r3, [r0]
	mov	r6, #256
	str	r7, [sp, #52]                   @ 4-byte Spill
	mul	r2, r2, r3
	mov	r3, #2
	lsl	r2, r2, #4
	udiv	r1, r2, r1
	ldr	r2, [sp, #64]                   @ 4-byte Reload
	mul	r1, r1, r1
	ldr	r2, [r2, #52]
	str	r2, [sp, #60]                   @ 4-byte Spill
	ldrh	r2, [r0, #2]
	str	r2, [sp, #144]                  @ 4-byte Spill
	ldrh	r2, [r0, #6]
	ldrh	r0, [r0, #4]
	str	r2, [sp, #140]                  @ 4-byte Spill
	mvn	r2, #0
	str	r0, [sp, #136]                  @ 4-byte Spill
	mov	r0, #1
.LBB4_47:                               @ =>This Inner Loop Header: Depth=1
	mul	r7, r6, r3
	subs	r7, r7, r1
	mlsls	r7, r6, r3, r1
	add	r6, r6, #256
	cmp	r7, r2
	sublo	r0, r3, #1
	add	r3, r3, #1
	movlo	r2, r7
	cmp	r3, #66
	bne	.LBB4_47
@ %bb.48:
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	add	r3, sp, #20
	str	r4, [sp, #80]                   @ 4-byte Spill
	add	r2, r1, #94208
	stm	r3, {r0, r1, r2}
	add	r6, r1, #96256
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	add	r1, r12, #68608
	str	r0, [sp, #16]
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	str	r2, [sp, #88]                   @ 4-byte Spill
	str	r0, [sp]
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	ldr	r3, [sp, #128]                  @ 4-byte Reload
	str	r4, [sp, #12]
	mov	r4, r12
	str	r6, [sp, #32]
	str	r10, [sp, #8]
	str	lr, [sp, #4]
	str	r1, [sp, #160]                  @ 4-byte Spill
	bl	hl_map
	mov	r3, r6
	lsl	r7, r10, #1
	mov	r0, #0
	mov	r1, #0
.LBB4_49:                               @ =>This Inner Loop Header: Depth=1
	udiv	r2, r0, r7
	add	r0, r0, #256
	strb	r2, [r3, r1]
	add	r1, r1, #1
	cmp	r8, r1
	bne	.LBB4_49
@ %bb.50:
	ldr	lr, [sp, #108]                  @ 4-byte Reload
	str	r7, [sp, #96]                   @ 4-byte Spill
	cmp	lr, #0
	str	r3, [sp, #68]                   @ 4-byte Spill
	beq	.LBB4_100
@ %bb.51:
	add	r0, r4, #3328
	udiv	r11, r11, r10
	add	r0, r0, #65536
	str	r0, [sp, #156]                  @ 4-byte Spill
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	str	r11, [sp, #48]                  @ 4-byte Spill
	sub	r1, r0, #1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	str	r1, [sp, #72]                   @ 4-byte Spill
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #40]                   @ 4-byte Spill
	udiv	r0, r9, r10
	sub	r0, r0, #1
	str	r0, [sp, #56]                   @ 4-byte Spill
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	sub	r0, r0, #1
	str	r0, [sp, #76]                   @ 4-byte Spill
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	str	r0, [sp, #124]                  @ 4-byte Spill
	mov	r0, #0
	b	.LBB4_53
.LBB4_52:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	ldr	lr, [sp, #108]                  @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #124]                  @ 4-byte Spill
	ldr	r0, [sp, #132]                  @ 4-byte Reload
	add	r0, r0, #1
	cmp	r0, lr
	beq	.LBB4_100
.LBB4_53:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_57 Depth 2
                                        @     Child Loop BB4_66 Depth 2
                                        @     Child Loop BB4_77 Depth 2
                                        @       Child Loop BB4_82 Depth 3
                                        @     Child Loop BB4_95 Depth 2
	rsb	r1, r10, r0, lsl #1
	mov	r12, #0
	mov	r2, #0
	cmn	r1, #-2147483646
	str	r0, [sp, #132]                  @ 4-byte Spill
	bhi	.LBB4_55
@ %bb.54:                               @   in Loop: Header=BB4_53 Depth=1
	add	r0, r1, #1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	udiv	r2, r0, r1
	mls	r0, r2, r1, r0
	ldr	r1, [sp, #68]                   @ 4-byte Reload
	ldrb	r12, [r1, r0]
.LBB4_55:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	r8, [sp, #120]                  @ 4-byte Reload
	cmp	r2, r0
	mov	r0, #0
	movhs	r12, r0
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	cmp	r12, #0
	mov	lr, r12
	ldr	r9, [sp, #88]                   @ 4-byte Reload
	movne	lr, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	r10, r0
	bhi	.LBB4_52
@ %bb.56:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	rsb	r6, r12, #256
	mov	r3, #0
	mov	r4, r9
	cmp	r2, r0
	mov	r7, r11
	movhs	r2, r0
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	mla	r2, r11, r2, r0
.LBB4_57:                               @   Parent Loop BB4_53 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r2, lr]
	subs	r7, r7, #1
	ldrb	r1, [r2]
	add	r2, r2, #1
	smulbb	r0, r12, r0
	smlabb	r0, r6, r1, r0
	strh	r0, [r4], #2
	orr	r3, r0, r3
	bne	.LBB4_57
@ %bb.58:                               @   in Loop: Header=BB4_53 Depth=1
	cmp	r3, #0
	beq	.LBB4_52
@ %bb.59:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r7, [sp, #148]                  @ 4-byte Reload
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	ldr	r6, [sp, #132]                  @ 4-byte Reload
	ldr	r1, [r7, #16]
	add	r2, r6, r0
	ldr	r0, [r7]
	ldr	r3, [r7, #20]
	cmp	r3, #1
	bne	.LBB4_61
@ %bb.60:                               @   in Loop: Header=BB4_53 Depth=1
	mul	r2, r1, r2
	ldr	r3, [r7, #4]
	add	r2, r3, r2
	b	.LBB4_63
.LBB4_61:                               @   in Loop: Header=BB4_53 Depth=1
	mov	r3, #0
	tst	r6, #1
	str	r3, [sp, #152]                  @ 4-byte Spill
	bne	.LBB4_64
@ %bb.62:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r3, [sp, #148]                  @ 4-byte Reload
	lsr	r2, r2, #1
	ldr	r3, [r3, #4]
	mla	r2, r1, r2, r3
.LBB4_63:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r3, [sp, #104]                  @ 4-byte Reload
	add	r2, r2, r3
	str	r2, [sp, #152]                  @ 4-byte Spill
.LBB4_64:                               @   in Loop: Header=BB4_53 Depth=1
	cmp	r8, #0
	beq	.LBB4_52
@ %bb.65:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	add	r0, r0, r2
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	mla	r12, r1, r2, r0
	ldr	r2, [sp, #44]                   @ 4-byte Reload
	mov	r0, #0
	mov	r1, #2
.LBB4_66:                               @   Parent Loop BB4_53 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r12, r0]
	ldr	r7, [sp, #160]                  @ 4-byte Reload
	ldrb	r6, [r9, #1]
	ldrb	r7, [r7, r3]
	cmp	r6, r7
	bls	.LBB4_72
@ %bb.67:                               @   in Loop: Header=BB4_66 Depth=2
	sub	r7, r6, r7
	ldr	r6, [sp, #156]                  @ 4-byte Reload
	ldrb	r6, [r6, r7]
	cmp	r6, #0
	beq	.LBB4_72
@ %bb.68:                               @   in Loop: Header=BB4_66 Depth=2
	ldr	r7, [sp, #152]                  @ 4-byte Reload
	cmp	r7, #0
	beq	.LBB4_71
@ %bb.69:                               @   in Loop: Header=BB4_66 Depth=2
	ands	r7, r0, #1
	bne	.LBB4_71
@ %bb.70:                               @   in Loop: Header=BB4_66 Depth=2
	ldr	r7, [sp, #152]                  @ 4-byte Reload
	ldr	r4, [sp, #136]                  @ 4-byte Reload
	ldrb	lr, [r7, r0]!
	sub	r4, r4, lr
	mul	r4, r4, r6
	add	r4, r4, #128
	add	r4, lr, r4, lsr #8
	strb	r4, [r7]
	ldrb	lr, [r7, #1]
	ldr	r4, [sp, #140]                  @ 4-byte Reload
	sub	r4, r4, lr
	mul	r4, r4, r6
	add	r4, r4, #128
	add	r4, lr, r4, lsr #8
	strb	r4, [r7, #1]
.LBB4_71:                               @   in Loop: Header=BB4_66 Depth=2
	ldr	r4, [sp, #144]                  @ 4-byte Reload
	eor	r7, r3, #255
	mul	r7, r7, r4
	mul	r7, r7, r6
	add	r7, r7, #32768
	add	r3, r3, r7, lsr #16
	strb	r3, [r12, r0]
.LBB4_72:                               @   in Loop: Header=BB4_66 Depth=2
	add	r0, r0, #1
	add	r2, r2, #2
	cmp	r0, r8
	bhs	.LBB4_74
@ %bb.73:                               @   in Loop: Header=BB4_66 Depth=2
	add	r3, r1, #2
	cmp	r1, r10
	mov	r1, r3
	blo	.LBB4_66
.LBB4_74:                               @   in Loop: Header=BB4_53 Depth=1
	cmp	r0, r8
	bhs	.LBB4_52
@ %bb.75:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	ldr	r3, [sp, #72]                   @ 4-byte Reload
	udiv	r7, r2, r1
	cmp	r7, r3
	bhs	.LBB4_91
@ %bb.76:                               @   in Loop: Header=BB4_53 Depth=1
	mls	r3, r7, r1, r2
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	add	r2, r2, #1
	str	r2, [sp, #84]                   @ 4-byte Spill
.LBB4_77:                               @   Parent Loop BB4_53 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB4_82 Depth 3
	sub	r2, r1, r3
	add	r1, r2, #1
	add	r2, r9, r7, lsl #1
	add	r7, r7, #1
	str	r7, [sp, #112]                  @ 4-byte Spill
	add	r4, r0, r1, lsr #1
	ldrh	r2, [r2]
	add	r7, r9, r7, lsl #1
	cmp	r4, r8
	movhs	r4, r8
	str	r1, [sp, #100]                  @ 4-byte Spill
	ldrh	lr, [r7]
	orrs	r6, lr, r2
	beq	.LBB4_87
@ %bb.78:                               @   in Loop: Header=BB4_77 Depth=2
	cmp	r0, r4
	bhs	.LBB4_89
@ %bb.79:                               @   in Loop: Header=BB4_77 Depth=2
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	sub	r4, r1, r3
	mov	r1, r8
	add	r8, r0, r4, lsr #1
	cmp	r1, r8
	movlo	r8, r1
	ldr	r1, [sp, #68]                   @ 4-byte Reload
	add	r9, r1, r3
	b	.LBB4_82
.LBB4_80:                               @   in Loop: Header=BB4_82 Depth=3
	ldr	r4, [sp, #144]                  @ 4-byte Reload
	eor	r1, r11, #255
	mul	r1, r1, r4
	mul	r1, r1, r6
	add	r1, r1, #32768
	add	r1, r11, r1, lsr #16
	strb	r1, [r12, r0]
.LBB4_81:                               @   in Loop: Header=BB4_82 Depth=3
	add	r0, r0, #1
	cmp	r8, r0
	beq	.LBB4_88
.LBB4_82:                               @   Parent Loop BB4_53 Depth=1
                                        @     Parent Loop BB4_77 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r4, [r9], #2
	ldrb	r11, [r12, r0]
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	mul	r6, r4, lr
	rsb	r4, r4, #256
	mla	r4, r4, r2, r6
	ldrb	r6, [r1, r11]
	cmp	r6, r4, lsr #16
	bhs	.LBB4_81
@ %bb.83:                               @   in Loop: Header=BB4_82 Depth=3
	lsr	r4, r4, #16
	ldr	r1, [sp, #156]                  @ 4-byte Reload
	sub	r4, r4, r6
	ldrb	r6, [r1, r4]
	cmp	r6, #0
	beq	.LBB4_81
@ %bb.84:                               @   in Loop: Header=BB4_82 Depth=3
	ldr	r1, [sp, #152]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB4_80
@ %bb.85:                               @   in Loop: Header=BB4_82 Depth=3
	ands	r4, r0, #1
	bne	.LBB4_80
@ %bb.86:                               @   in Loop: Header=BB4_82 Depth=3
	ldr	r4, [sp, #84]                   @ 4-byte Reload
	ldr	r1, [sp, #140]                  @ 4-byte Reload
	ldrb	r7, [r4, r0]!
	sub	r1, r1, r7
	mul	r1, r1, r6
	add	r1, r1, #128
	add	r1, r7, r1, lsr #8
	strb	r1, [r4]
	ldrb	r1, [r4, #-1]
	ldr	r7, [sp, #136]                  @ 4-byte Reload
	sub	r7, r7, r1
	mul	r7, r7, r6
	add	r7, r7, #128
	add	r1, r1, r7, lsr #8
	strb	r1, [r4, #-1]
	b	.LBB4_80
.LBB4_87:                               @   in Loop: Header=BB4_77 Depth=2
	mov	r0, r4
	b	.LBB4_89
.LBB4_88:                               @   in Loop: Header=BB4_77 Depth=2
	mov	r0, r8
	ldr	r8, [sp, #120]                  @ 4-byte Reload
	ldr	r9, [sp, #88]                   @ 4-byte Reload
	ldr	r11, [sp, #48]                  @ 4-byte Reload
.LBB4_89:                               @   in Loop: Header=BB4_77 Depth=2
	ldr	r7, [sp, #112]                  @ 4-byte Reload
	cmp	r0, r8
	bhs	.LBB4_52
@ %bb.90:                               @   in Loop: Header=BB4_77 Depth=2
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	sub	r2, r3, r1
	ldr	r3, [sp, #100]                  @ 4-byte Reload
	bic	r3, r3, #1
	add	r3, r2, r3
	ldr	r2, [sp, #72]                   @ 4-byte Reload
	cmp	r7, r2
	blo	.LBB4_77
.LBB4_91:                               @   in Loop: Header=BB4_53 Depth=1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	ldrh	r1, [r1]
	cmp	r1, #256
	blo	.LBB4_52
@ %bb.92:                               @   in Loop: Header=BB4_53 Depth=1
	lsr	r1, r1, #8
	b	.LBB4_95
.LBB4_93:                               @   in Loop: Header=BB4_95 Depth=2
	ldr	r6, [sp, #144]                  @ 4-byte Reload
	eor	r7, r2, #255
	mul	r7, r7, r6
	mul	r3, r7, r3
	add	r3, r3, #32768
	add	r2, r2, r3, lsr #16
	strb	r2, [r12, r0]
.LBB4_94:                               @   in Loop: Header=BB4_95 Depth=2
	add	r0, r0, #1
	cmp	r8, r0
	beq	.LBB4_52
.LBB4_95:                               @   Parent Loop BB4_53 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r12, r0]
	ldr	r3, [sp, #160]                  @ 4-byte Reload
	ldrb	r3, [r3, r2]
	cmp	r1, r3
	bls	.LBB4_94
@ %bb.96:                               @   in Loop: Header=BB4_95 Depth=2
	ldr	r7, [sp, #156]                  @ 4-byte Reload
	sub	r3, r1, r3
	ldrb	r3, [r7, r3]
	cmp	r3, #0
	beq	.LBB4_94
@ %bb.97:                               @   in Loop: Header=BB4_95 Depth=2
	ldr	r7, [sp, #152]                  @ 4-byte Reload
	cmp	r7, #0
	beq	.LBB4_93
@ %bb.98:                               @   in Loop: Header=BB4_95 Depth=2
	ands	r7, r0, #1
	bne	.LBB4_93
@ %bb.99:                               @   in Loop: Header=BB4_95 Depth=2
	ldr	r7, [sp, #152]                  @ 4-byte Reload
	ldr	r4, [sp, #136]                  @ 4-byte Reload
	ldrb	r6, [r7, r0]!
	sub	r4, r4, r6
	mul	r4, r4, r3
	add	r4, r4, #128
	add	r6, r6, r4, lsr #8
	strb	r6, [r7]
	ldrb	r6, [r7, #1]
	ldr	r4, [sp, #140]                  @ 4-byte Reload
	sub	r4, r4, r6
	mul	r4, r4, r3
	add	r4, r4, #128
	add	r6, r6, r4, lsr #8
	strb	r6, [r7, #1]
	b	.LBB4_93
.LBB4_100:
	ldr	r0, [sp, #416]
	cmp	r0, #0
	beq	.LBB4_149
@ %bb.101:
	ldr	r6, [sp, #64]                   @ 4-byte Reload
	ldr	r12, [r6, #8]
	cmp	r12, #0
	beq	.LBB4_150
@ %bb.102:
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	add	r11, lr, #1
	sub	r1, lr, #1
	mov	r10, #2
	add	r8, r0, #1
	sub	r2, r0, #1
	ldr	r0, [r6, #48]
	mov	r7, #4
	mov	r3, #5
	mvn	r4, #0
	str	r0, [sp, #160]                  @ 4-byte Spill
	b	.LBB4_104
.LBB4_103:                              @   in Loop: Header=BB4_104 Depth=1
	add	r10, r10, #1
	sub	r4, r4, #1
	add	r11, r11, #1
	add	r8, r8, #1
	add	r3, r3, #2
	add	r7, r7, #2
	cmp	r10, #65
	beq	.LBB4_149
.LBB4_104:                              @ =>This Inner Loop Header: Depth=1
	add	r0, r1, r10
	udiv	r9, r0, r10
	cmp	r9, #2048
	bhi	.LBB4_103
@ %bb.105:                              @   in Loop: Header=BB4_104 Depth=1
	add	r6, r2, r10
	udiv	r0, r6, r10
	cmp	r0, #1024
	bhi	.LBB4_103
@ %bb.106:                              @   in Loop: Header=BB4_104 Depth=1
	str	r0, [sp, #156]                  @ 4-byte Spill
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	mul	r0, r9, r0
	cmp	r0, #94208
	bhi	.LBB4_103
@ %bb.107:
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	mov	r0, lr
	str	r6, [sp, #136]                  @ 4-byte Spill
	mov	r6, #2
	cmp	r1, lr
	str	r3, [sp, #68]                   @ 4-byte Spill
	movhi	r0, r1
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	mvn	r3, #0
	str	r4, [sp, #56]                   @ 4-byte Spill
	add	r1, r1, #3584
	add	r1, r1, #65536
	str	r1, [sp, #144]                  @ 4-byte Spill
	add	r1, r1, r12, lsl #1
	ldrh	r1, [r1, #4]
	mul	r0, r0, r1
	movw	r1, #10000
	mul	r1, r10, r1
	lsl	r0, r0, #4
	udiv	r0, r0, r1
	mov	r1, #1
	mul	r2, r0, r0
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	ldr	r0, [r0, #52]
	str	r0, [sp, #100]                  @ 4-byte Spill
	mov	r0, #256
.LBB4_108:                              @ =>This Inner Loop Header: Depth=1
	mul	r4, r0, r6
	subs	r4, r4, r2
	mlsls	r4, r0, r6, r2
	add	r0, r0, #256
	cmp	r4, r3
	sublo	r1, r6, #1
	add	r6, r6, #1
	movlo	r3, r4
	cmp	r6, #66
	bne	.LBB4_108
@ %bb.109:
	ldr	r0, [sp, #100]                  @ 4-byte Reload
	sub	r4, r12, #1
	str	r0, [sp, #24]
	add	r2, r0, #94208
	add	r6, r0, #96256
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	str	r0, [sp, #12]
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	str	r0, [sp]
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	str	r2, [sp, #152]                  @ 4-byte Spill
	add	r0, r0, r4, lsl #8
	str	r2, [sp, #28]
	add	r0, r0, #1536
	str	r1, [sp, #20]
	add	r1, r0, #65536
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	ldr	r3, [sp, #128]                  @ 4-byte Reload
	str	r6, [sp, #32]
	str	r9, [sp, #16]
	str	r10, [sp, #8]
	str	lr, [sp, #4]
	bl	hl_map
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	lsl	r1, r10, #1
	mov	r2, #0
	add	r0, r0, r4, lsl #1
	ldrh	r0, [r0]
	str	r0, [sp, #88]                   @ 4-byte Spill
	lsl	r0, r4, #8
	mov	r4, r1
	mov	r1, #0
.LBB4_110:                              @ =>This Inner Loop Header: Depth=1
	udiv	r3, r1, r4
	add	r1, r1, #256
	strb	r3, [r6, r2]
	add	r2, r2, #1
	cmp	r7, r2
	bne	.LBB4_110
@ %bb.111:
	ldr	r1, [sp, #108]                  @ 4-byte Reload
	str	r6, [sp, #112]                  @ 4-byte Spill
	cmp	r1, #0
	beq	.LBB4_148
@ %bb.112:
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	mov	r3, #0
	ldr	r6, [sp, #128]                  @ 4-byte Reload
	add	r0, r1, r0
	str	r4, [sp, #124]                  @ 4-byte Spill
	add	r0, r0, #2304
	add	lr, r0, #65536
	udiv	r0, r8, r10
	str	r0, [sp, #84]                   @ 4-byte Spill
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	ldr	r8, [sp, #120]                  @ 4-byte Reload
	sub	r1, r0, #1
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	str	r1, [sp, #116]                  @ 4-byte Spill
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #52]                   @ 4-byte Spill
	udiv	r0, r11, r10
	sub	r0, r0, #1
	str	r0, [sp, #80]                   @ 4-byte Spill
	sub	r0, r9, #1
	str	r0, [sp, #132]                  @ 4-byte Spill
	b	.LBB4_114
.LBB4_113:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r3, [sp, #160]                  @ 4-byte Reload
	add	r6, r6, #1
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	mov	r4, r9
	add	r3, r3, #1
	cmp	r3, r0
	beq	.LBB4_147
.LBB4_114:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_119 Depth 2
                                        @     Child Loop BB4_123 Depth 2
                                        @     Child Loop BB4_128 Depth 2
                                        @       Child Loop BB4_131 Depth 3
                                        @       Child Loop BB4_135 Depth 3
                                        @     Child Loop BB4_141 Depth 2
                                        @     Child Loop BB4_146 Depth 2
                                        @     Child Loop BB4_144 Depth 2
	rsb	r1, r10, r3, lsl #1
	mov	r9, #0
	mov	r0, #0
	cmn	r1, #-2147483646
	bhi	.LBB4_116
@ %bb.115:                              @   in Loop: Header=BB4_114 Depth=1
	add	r1, r1, #1
	ldr	r2, [sp, #112]                  @ 4-byte Reload
	udiv	r0, r1, r4
	mls	r1, r0, r4, r1
	ldrb	r9, [r2, r1]
.LBB4_116:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #132]                  @ 4-byte Reload
	str	r3, [sp, #160]                  @ 4-byte Spill
	cmp	r0, r1
	mov	r1, #0
	movhs	r9, r1
	ldr	r1, [sp, #156]                  @ 4-byte Reload
	cmp	r9, #0
	mov	r11, r9
	movne	r11, r1
	ldr	r1, [sp, #136]                  @ 4-byte Reload
	cmp	r10, r1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	add	r12, r3, r1
	bls	.LBB4_118
@ %bb.117:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #148]                  @ 4-byte Reload
	mov	r9, r4
	ldr	r0, [r1]
	ldr	r1, [r1, #16]
	mla	r0, r1, r12, r0
	cmp	r8, #0
	bne	.LBB4_143
	b	.LBB4_113
.LBB4_118:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	ldr	r2, [sp, #84]                   @ 4-byte Reload
	cmp	r0, r1
	ldr	r4, [sp, #152]                  @ 4-byte Reload
	movhs	r0, r1
	ldr	r1, [sp, #100]                  @ 4-byte Reload
	mla	r3, r2, r0, r1
	rsb	r0, r9, #256
	str	r6, [sp, #140]                  @ 4-byte Spill
	mov	r6, #0
.LBB4_119:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r3, r11]
	subs	r2, r2, #1
	ldrb	r1, [r3]
	add	r3, r3, #1
	smulbb	r7, r9, r7
	smlabb	r1, r0, r1, r7
	strh	r1, [r4], #2
	orr	r6, r1, r6
	bne	.LBB4_119
@ %bb.120:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #148]                  @ 4-byte Reload
	cmp	r6, #0
	ldr	r0, [r1]
	ldr	r1, [r1, #16]
	beq	.LBB4_142
@ %bb.121:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r9, [sp, #124]                  @ 4-byte Reload
	cmp	r8, #0
	ldr	r6, [sp, #140]                  @ 4-byte Reload
	str	r1, [sp, #96]                   @ 4-byte Spill
	beq	.LBB4_113
@ %bb.122:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	mov	r7, #0
	ldr	r9, [sp, #152]                  @ 4-byte Reload
	mov	r3, #2
	add	r1, r0, r1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	str	r1, [sp, #60]                   @ 4-byte Spill
	mla	r12, r0, r6, r1
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #88]                   @ 4-byte Reload
.LBB4_123:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r9, #1]
	add	r1, r1, #2
	ldrb	r0, [r12, r7]
	mul	r4, r4, r6
	eor	r2, r0, #255
	lsr	r4, r4, #8
	mul	r2, r4, r2
	add	r2, r2, #128
	add	r2, lr, r2, lsr #8
	ldrb	r0, [r2, r0]
	strb	r0, [r12, r7]
	add	r7, r7, #1
	cmp	r7, r8
	bhs	.LBB4_125
@ %bb.124:                              @   in Loop: Header=BB4_123 Depth=2
	add	r0, r3, #2
	cmp	r3, r10
	mov	r3, r0
	blo	.LBB4_123
.LBB4_125:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r9, [sp, #124]                  @ 4-byte Reload
	cmp	r7, r8
	ldr	r6, [sp, #140]                  @ 4-byte Reload
	bhs	.LBB4_113
@ %bb.126:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	udiv	r4, r1, r9
	mov	r2, r9
	cmp	r4, r0
	bhs	.LBB4_139
@ %bb.127:                              @   in Loop: Header=BB4_114 Depth=1
	mls	r11, r4, r2, r1
.LBB4_128:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB4_131 Depth 3
                                        @       Child Loop BB4_135 Depth 3
	sub	r0, r2, r11
	mov	r9, r2
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #144]                  @ 4-byte Spill
	add	r1, r2, r4, lsl #1
	add	r4, r4, #1
	add	r0, r7, r0, lsr #1
	add	r2, r2, r4, lsl #1
	ldrh	r1, [r1]
	cmp	r0, r8
	ldrh	r3, [r2]
	movhs	r0, r8
	orrs	r2, r3, r1
	beq	.LBB4_133
@ %bb.129:                              @   in Loop: Header=BB4_128 Depth=2
	cmp	r7, r0
	bhs	.LBB4_137
@ %bb.130:                              @   in Loop: Header=BB4_128 Depth=2
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	add	r6, r12, r7
	str	r4, [sp, #76]                   @ 4-byte Spill
	sub	r0, r0, r11
	ldr	r4, [sp, #88]                   @ 4-byte Reload
	add	r0, r7, r0, lsr #1
	cmp	r8, r0
	movlo	r0, r8
	sub	r9, r7, r0
	str	r0, [sp, #72]                   @ 4-byte Spill
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	add	r7, r0, r11
.LBB4_131:                              @   Parent Loop BB4_114 Depth=1
                                        @     Parent Loop BB4_128 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r2, [r7], #2
	adds	r9, r9, #1
	mul	r0, r2, r3
	rsb	r2, r2, #256
	mla	r0, r2, r1, r0
	ldrb	r2, [r6]
	eor	r8, r2, #255
	lsr	r0, r0, #16
	mul	r0, r0, r4
	lsr	r0, r0, #8
	mul	r0, r0, r8
	add	r0, r0, #128
	add	r0, lr, r0, lsr #8
	ldrb	r0, [r0, r2]
	strb	r0, [r6], #1
	blo	.LBB4_131
@ %bb.132:                              @   in Loop: Header=BB4_128 Depth=2
	ldr	r7, [sp, #72]                   @ 4-byte Reload
	ldr	r8, [sp, #120]                  @ 4-byte Reload
	ldr	r9, [sp, #124]                  @ 4-byte Reload
	ldr	r6, [sp, #140]                  @ 4-byte Reload
	ldr	r4, [sp, #76]                   @ 4-byte Reload
	b	.LBB4_137
.LBB4_133:                              @   in Loop: Header=BB4_128 Depth=2
	cmp	r7, r0
	bhs	.LBB4_137
@ %bb.134:                              @   in Loop: Header=BB4_128 Depth=2
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	add	r2, r12, r7
	sub	r0, r0, r11
	add	r0, r7, r0, lsr #1
	cmp	r8, r0
	movlo	r0, r8
	sub	r1, r7, r0
.LBB4_135:                              @   Parent Loop BB4_114 Depth=1
                                        @     Parent Loop BB4_128 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r3, [r2]
	adds	r1, r1, #1
	ldrb	r3, [lr, r3]
	strb	r3, [r2], #1
	blo	.LBB4_135
@ %bb.136:                              @   in Loop: Header=BB4_128 Depth=2
	mov	r7, r0
.LBB4_137:                              @   in Loop: Header=BB4_128 Depth=2
	cmp	r7, r8
	bhs	.LBB4_113
@ %bb.138:                              @   in Loop: Header=BB4_128 Depth=2
	ldr	r1, [sp, #144]                  @ 4-byte Reload
	sub	r0, r11, r9
	mov	r2, r9
	bic	r1, r1, #1
	add	r11, r0, r1
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	r4, r0
	blo	.LBB4_128
.LBB4_139:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	mov	r9, r2
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	ldrb	r0, [r0, #1]
	mul	r0, r0, r1
	lsrs	r0, r0, #8
	beq	.LBB4_145
@ %bb.140:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	ldr	r2, [sp, #60]                   @ 4-byte Reload
	mla	r1, r1, r6, r7
	add	r1, r2, r1
	sub	r2, r8, r7
.LBB4_141:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r1]
	subs	r2, r2, #1
	eor	r7, r3, #255
	mul	r7, r7, r0
	add	r7, r7, #128
	add	r7, lr, r7, lsr #8
	ldrb	r3, [r7, r3]
	strb	r3, [r1], #1
	bne	.LBB4_141
	b	.LBB4_113
.LBB4_142:                              @   in Loop: Header=BB4_114 Depth=1
	mla	r0, r1, r12, r0
	ldr	r9, [sp, #124]                  @ 4-byte Reload
	ldr	r6, [sp, #140]                  @ 4-byte Reload
	cmp	r8, #0
	beq	.LBB4_113
.LBB4_143:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	add	r0, r0, r1
	mov	r1, r8
.LBB4_144:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r0]
	subs	r1, r1, #1
	ldrb	r2, [lr, r2]
	strb	r2, [r0], #1
	bne	.LBB4_144
	b	.LBB4_113
.LBB4_145:                              @   in Loop: Header=BB4_114 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	mla	r0, r0, r6, r7
	add	r0, r1, r0
	sub	r1, r8, r7
.LBB4_146:                              @   Parent Loop BB4_114 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r0]
	subs	r1, r1, #1
	ldrb	r2, [lr, r2]
	strb	r2, [r0], #1
	bne	.LBB4_146
	b	.LBB4_113
.LBB4_147:
	ldr	lr, [sp, #108]                  @ 4-byte Reload
	b	.LBB4_149
.LBB4_148:
	mov	lr, #0
.LBB4_149:
	ldr	r6, [sp, #64]                   @ 4-byte Reload
.LBB4_150:
	ldr	r4, [sp, #148]                  @ 4-byte Reload
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	ldr	r0, [r6, #12]
	str	r0, [sp, #156]                  @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB4_160
@ %bb.151:
	ldr	r1, [r6, #88]
	ldr	r9, [r4, #12]
	sub	r0, r1, #4
	cmn	r0, #3
	ldr	r0, [r4, #8]
	movwlo	r1, #0
	cmp	r1, #1
	str	r0, [sp, #124]                  @ 4-byte Spill
	bne	.LBB4_153
@ %bb.152:
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	mov	r3, lr
	ldr	r7, [sp, #120]                  @ 4-byte Reload
	mov	r10, r2
	add	r0, r0, lr
	sub	r11, r9, r0
	b	.LBB4_157
.LBB4_153:
	ldr	r12, [sp, #120]                 @ 4-byte Reload
	cmp	r1, #2
	beq	.LBB4_156
@ %bb.154:
	ldr	r10, [sp, #128]                 @ 4-byte Reload
	mov	r7, lr
	mov	r3, r12
	mov	r11, r2
	cmp	r1, #3
	bne	.LBB4_157
@ %bb.155:
	add	r0, r2, r12
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	mov	r7, r12
	mov	r3, lr
	sub	r10, r2, r0
	ldr	r11, [sp, #128]                 @ 4-byte Reload
	b	.LBB4_157
.LBB4_156:
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	mov	r7, lr
	mov	r3, r12
	add	r0, r0, lr
	sub	r10, r9, r0
	add	r0, r2, r12
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	sub	r11, r2, r0
.LBB4_157:
	ldr	r8, [r6, #20]
	movw	r0, #2100
	str	r7, [sp, #144]                  @ 4-byte Spill
	sub	r0, r8, r0
	str	r3, [sp, #152]                  @ 4-byte Spill
	cmn	r0, #100
	blo	.LBB4_160
@ %bb.158:
	ldr	r7, [r6, #24]
	sub	r0, r7, #13
	cmn	r0, #12
	ldrhs	r12, [r6, #28]
	subhs	r0, r12, #32
	cmnhs	r0, #31
	blo	.LBB4_160
@ %bb.159:
	ldr	r0, [r6, #32]
	cmp	r0, #23
	ldrls	r2, [r6, #36]
	strls	r2, [sp, #140]                  @ 4-byte Spill
	cmpls	r2, #59
	bls	.LBB4_171
.LBB4_160:
	ldr	r1, [r6, #4]
	ldr	r3, [sp, #120]                  @ 4-byte Reload
	cmp	r1, #0
	cmpne	lr, #0
	bne	.LBB4_162
.LBB4_161:
	add	sp, sp, #380
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB4_162:
	ldr	r0, [r6, #48]
	str	r0, [sp, #144]                  @ 4-byte Spill
	add	r1, r0, r1, lsl #9
	mov	r0, #0
	str	r0, [sp, #124]                  @ 4-byte Spill
	add	r1, r1, #65024
	mov	r0, #128
	str	lr, [sp, #108]                  @ 4-byte Spill
	b	.LBB4_164
.LBB4_163:                              @   in Loop: Header=BB4_164 Depth=1
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	add	r0, r0, #128
	str	r0, [sp, #128]                  @ 4-byte Spill
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	add	r2, r2, #128
	ldr	lr, [sp, #108]                  @ 4-byte Reload
	add	r0, r0, #128
	str	r2, [sp, #124]                  @ 4-byte Spill
	cmp	r2, lr
	bhs	.LBB4_161
.LBB4_164:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_166 Depth 2
                                        @       Child Loop BB4_167 Depth 3
                                        @         Child Loop BB4_168 Depth 4
	cmp	lr, r0
	str	r0, [sp, #112]                  @ 4-byte Spill
	movlo	r0, lr
	cmp	r3, #0
	str	r0, [sp, #152]                  @ 4-byte Spill
	beq	.LBB4_163
@ %bb.165:                              @   in Loop: Header=BB4_164 Depth=1
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	ldr	r7, [sp, #104]                  @ 4-byte Reload
	str	r7, [sp, #160]                  @ 4-byte Spill
	mov	r7, #0
	lsr	r2, r0, #7
	movw	r0, #51831
	movt	r0, #34283
	mul	r2, r2, r0
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	eor	r0, r2, r0
	str	r0, [sp, #116]                  @ 4-byte Spill
	mov	r2, #128
	mov	r0, #0
.LBB4_166:                              @   Parent Loop BB4_164 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB4_167 Depth 3
                                        @         Child Loop BB4_168 Depth 4
	cmp	r3, r2
	str	r2, [sp, #140]                  @ 4-byte Spill
	movlo	r2, r3
	str	r0, [sp, #136]                  @ 4-byte Spill
	add	r0, r2, r0
	str	r0, [sp, #156]                  @ 4-byte Spill
	movw	r0, #31153
	lsr	r2, r7, #7
	movt	r0, #40503
	mul	r2, r2, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	eor	r2, r0, r2
	movw	r0, #15469
	movt	r0, #11291
	eor	r2, r2, r2, lsr #15
	mul	r2, r2, r0
	movw	r0, #11577
	movt	r0, #10618
	eor	r2, r2, r2, lsr #12
	mul	r2, r2, r0
	eor	r9, r2, r2, lsr #15
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	add	r12, r9, r7
	add	r7, r7, #128
	str	r7, [sp, #132]                  @ 4-byte Spill
	ldr	r7, [sp, #128]                  @ 4-byte Reload
.LBB4_167:                              @   Parent Loop BB4_164 Depth=1
                                        @     Parent Loop BB4_166 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB4_168 Depth 4
	ldr	r6, [r4]
	mov	r11, r12
	ldr	r3, [sp, #160]                  @ 4-byte Reload
	ldr	r0, [r4, #16]
	add	r6, r6, r3
	ldr	r3, [sp, #144]                  @ 4-byte Reload
	ldr	r8, [sp, #156]                  @ 4-byte Reload
	mla	r6, r0, r7, r6
	add	r0, r9, r2, lsl #8
	and	r0, r0, #65280
	add	lr, r3, r0
.LBB4_168:                              @   Parent Loop BB4_164 Depth=1
                                        @     Parent Loop BB4_166 Depth=2
                                        @       Parent Loop BB4_167 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	uxtab	r0, lr, r11
	ldrb	r4, [r6]
	add	r11, r11, #1
	subs	r8, r8, #1
	ldrsb	r0, [r0]
	add	r10, r1, r4, lsl #1
	mul	r0, r5, r0
	ldrsh	r3, [r10]
	mul	r0, r0, r3
	add	r0, r0, #524288
	add	r0, r4, r0, asr #20
	usat	r0, #8, r0
	strb	r0, [r6], #1
	bne	.LBB4_168
@ %bb.169:                              @   in Loop: Header=BB4_167 Depth=3
	ldr	r4, [sp, #148]                  @ 4-byte Reload
	add	r7, r7, #1
	add	r2, r2, #1
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	cmp	r2, r0
	bne	.LBB4_167
@ %bb.170:                              @   in Loop: Header=BB4_166 Depth=2
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	ldr	r2, [sp, #140]                  @ 4-byte Reload
	add	r0, r0, #128
	str	r0, [sp, #160]                  @ 4-byte Spill
	ldr	r0, [sp, #136]                  @ 4-byte Reload
	add	r2, r2, #128
	ldr	r3, [sp, #120]                  @ 4-byte Reload
	ldr	r7, [sp, #132]                  @ 4-byte Reload
	sub	r0, r0, #128
	cmp	r7, r3
	blo	.LBB4_166
	b	.LBB4_163
.LBB4_171:
	ldr	r3, [sp, #124]                  @ 4-byte Reload
	mov	r2, r9
	cmp	r3, r9
	movlo	r2, r3
	mov	r3, #46
	mul	r2, r2, r3
	movw	r3, #12000
	add	r2, r2, #500
	cmp	r2, r3
	blo	.LBB4_160
@ %bb.172:
	movw	r3, #19923
	str	r1, [sp, #160]                  @ 4-byte Spill
	movt	r3, #4194
	cmp	r7, #10
	umull	r3, r6, r2, r3
	movw	r4, #34079
	mov	r3, #13
	strb	r3, [sp, #214]
	strb	r3, [sp, #211]
	mov	r3, #10
	strb	r3, [sp, #208]
	movt	r4, #20971
	str	r10, [sp, #136]                 @ 4-byte Spill
	lsr	r1, r6, #6
	str	lr, [sp, #108]                  @ 4-byte Spill
	lsl	r3, r1, #2
	str	r9, [sp, #72]                   @ 4-byte Spill
	str	r3, [sp, #172]
	mov	r3, r7
	addhs	r3, r3, #246
	strb	r3, [sp, #213]
	cmp	r7, #9
	mov	r3, #12
	movwhi	r3, #1
	cmp	r12, #9
	strb	r3, [sp, #212]
	movw	r3, #5977
	movt	r3, #53687
	str	r1, [sp, #116]                  @ 4-byte Spill
	umull	r3, r7, r2, r3
	str	r11, [sp, #132]                 @ 4-byte Spill
	lsr	r3, r7, #12
	mov	r7, #205
	str	r3, [sp, #184]
	uxtb	r3, r12
	smulbb	r3, r3, r7
	mov	r7, #12
	str	r3, [sp, #112]                  @ 4-byte Spill
	lsrhi	r7, r3, #11
	movw	r3, #23593
	strb	r7, [sp, #215]
	mov	r7, #312
	mul	r7, r1, r7
	movt	r3, #655
	umull	r7, r6, r7, r4
	mov	r7, #220
	mul	r7, r1, r7
	lsr	r10, r6, #5
	str	r10, [sp, #188]
	umull	r7, r6, r7, r4
	lsr	lr, r6, #5
	movw	r6, #52429
	mul	r6, r8, r6
	str	lr, [sp, #176]
	lsr	r6, r6, #19
	add	r6, r6, r6, lsl #2
	sub	r6, r8, r6, lsl #1
	strb	r6, [sp, #210]
	add	r6, r1, r1, lsl #4
	lsl	r6, r6, #3
	umull	r6, r7, r6, r4
	add	r6, r1, r1, lsl #2
	lsl	r6, r6, #5
	lsr	r9, r7, #5
	umull	r6, r7, r6, r4
	rsb	r6, r1, r1, lsl #3
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	str	r9, [sp, #196]
	lsr	r11, r7, #5
	lsl	r7, r6, #2
	umull	r7, r4, r7, r3
	str	r11, [sp, #192]
	movw	r7, #17999
	cmp	r2, r7
	lsr	r2, r1, #11
	movls	r4, #4
	add	r2, r2, r2, lsl #2
	str	r4, [sp, #180]
	str	r4, [sp, #100]                  @ 4-byte Spill
	sub	r1, r12, r2, lsl #1
	strb	r1, [sp, #216]
	lsl	r1, r6, #4
	umull	r1, r2, r1, r3
	add	r1, r4, r2
	str	r1, [sp, #112]                  @ 4-byte Spill
	str	r1, [sp, #200]
	uxth	r1, r8
	lsr	r1, r1, #2
	movw	r2, #5243
	smulbb	r1, r1, r2
	mov	r2, #100
	lsr	r1, r1, #17
	mls	r1, r1, r2, r8
	mov	r2, #103
	uxth	r1, r1
	mul	r1, r1, r2
	ldr	r2, [sp, #156]                  @ 4-byte Reload
	cmp	r2, #2
	lsr	r1, r1, #10
	strb	r1, [sp, #209]
	mov	r1, #9
	bne	.LBB4_174
@ %bb.173:
	mov	r1, #11
	mov	r3, #205
	strb	r1, [sp, #221]
	mov	r1, #13
	strb	r1, [sp, #218]
	cmp	r0, #9
	strb	r1, [sp, #217]
	uxtb	r1, r0
	smulbb	r1, r1, r3
	mov	r2, #12
	lsrhi	r2, r1, #11
	lsr	r1, r1, #11
	add	r1, r1, r1, lsl #2
	strb	r2, [sp, #219]
	sub	r1, r0, r1, lsl #1
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	strb	r1, [sp, #220]
	uxtb	r1, r0
	smulbb	r1, r1, r3
	lsr	r1, r1, #11
	strb	r1, [sp, #222]
	add	r1, r1, r1, lsl #2
	sub	r0, r0, r1, lsl #1
	mov	r1, #16
	strb	r0, [sp, #223]
.LBB4_174:
	add	r0, sp, #172
	mov	r4, #0
	add	r2, r0, #52
	add	r8, r0, #116
	str	r2, [sp, #156]                  @ 4-byte Spill
	mov	r2, #0
	mov	r3, #0
	str	r1, [sp, #204]
	b	.LBB4_177
.LBB4_175:                              @   in Loop: Header=BB4_177 Depth=1
	str	lr, [r6, #116]
	mov	r7, r10
.LBB4_176:                              @   in Loop: Header=BB4_177 Depth=1
	add	r3, r3, #1
	add	r4, r7, r4
	cmp	r1, r3
	beq	.LBB4_182
.LBB4_177:                              @ =>This Inner Loop Header: Depth=1
	add	r6, r0, r3, lsl #2
	add	r7, r0, r3
	str	r4, [r6, #52]
	ldrb	r12, [r7, #36]
	cmp	r12, #10
	blo	.LBB4_175
@ %bb.178:                              @   in Loop: Header=BB4_177 Depth=1
	cmp	r12, #12
	beq	.LBB4_175
@ %bb.179:                              @   in Loop: Header=BB4_177 Depth=1
	cmp	r12, #13
	bne	.LBB4_181
@ %bb.180:                              @   in Loop: Header=BB4_177 Depth=1
	str	r2, [r6, #116]
	mov	r7, r11
	b	.LBB4_176
.LBB4_181:                              @   in Loop: Header=BB4_177 Depth=1
	mov	r7, r9
	str	r9, [r6, #116]
	b	.LBB4_176
.LBB4_182:
	ldr	r9, [sp, #136]                  @ 4-byte Reload
	mov	r2, #110
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	movw	r3, #23593
	movt	r3, #655
	ldr	r7, [sp, #156]                  @ 4-byte Reload
	add	r12, r9, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	movw	r6, #34079
	ldr	r4, [sp, #148]                  @ 4-byte Reload
	movt	r6, #20971
	mul	r2, r0, r2
	umull	r2, r3, r2, r3
	add	r2, r3, r0
	mvn	r3, #3
	add	r1, r3, r1, lsl #2
	sub	r2, r12, r2
	ldr	r3, [r8, r1]
	ldr	r1, [r7, r1]
	ldr	r7, [sp, #152]                  @ 4-byte Reload
	add	r10, r3, r1
	str	r2, [sp, #356]
	add	r1, r10, #3
	asr	r3, r1, #31
	add	r3, r1, r3, lsr #30
	ldr	r1, [sp, #132]                  @ 4-byte Reload
	add	r8, r1, r7
	mov	r7, #140
	mul	r7, r0, r7
	umull	r7, r6, r7, r6
	sub	r7, r8, r6, lsr #5
	sub	r7, r7, r3, asr #2
	add	r3, r1, r0
	cmp	r7, r3
	str	r7, [sp, #352]
	addge	r3, r9, r0
	cmpge	r2, r3
	bge	.LBB4_184
.LBB4_183:
	ldr	lr, [sp, #108]                  @ 4-byte Reload
	ldr	r6, [sp, #64]                   @ 4-byte Reload
	b	.LBB4_160
.LBB4_184:
	ldr	r11, [sp, #112]                 @ 4-byte Reload
	mov	r6, #16777216
	ldr	lr, [sp, #100]                  @ 4-byte Reload
	mul	r3, r11, r11
	str	r3, [sp, #368]
	udiv	r3, r6, r3
	str	r3, [sp, #376]
	subs	r3, lr, #2
	movlo	r3, #0
	mul	r6, r3, r3
	str	r6, [sp, #360]
	add	r6, lr, #2
	mul	r6, r6, r6
	mls	r3, r3, r3, r6
	str	r6, [sp, #364]
	mov	r6, #16777216
	sdiv	r3, r6, r3
	str	r3, [sp, #372]
	rsb	r3, r0, r0, lsl #4
	lsl	r3, r3, #2
	add	r3, r11, r3, lsr #7
	add	r3, r3, r10
	add	r3, r3, #3
	asr	r6, r3, #31
	add	r3, r3, r6, lsr #30
	mov	r6, #2
	add	r6, r6, r11, lsr #2
	add	r3, r6, r3, asr #2
	add	r3, r3, r7
	cmp	r3, r8
	movlt	r8, r3
	sub	r3, r2, r6
	cmp	r3, r9
	movgt	r9, r3
	sub	r3, r7, r6
	cmp	r3, r1
	movgt	r1, r3
	add	r3, r6, r0
	add	r2, r3, r2
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r2, r12
	movlt	r12, r2
	cmp	r0, #1
	bne	.LBB4_186
@ %bb.185:
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	sub	r2, r0, r1
	sub	r3, r0, r8
	b	.LBB4_191
.LBB4_186:
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #2
	beq	.LBB4_189
@ %bb.187:
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #3
	bne	.LBB4_190
@ %bb.188:
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	mov	r2, r8
	mov	r3, r1
	sub	r7, r0, r9
	sub	r9, r0, r12
	mov	r12, r7
	b	.LBB4_191
.LBB4_189:
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	sub	r2, r0, r9
	sub	r3, r0, r12
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	sub	r12, r0, r1
	sub	r9, r0, r8
	b	.LBB4_191
.LBB4_190:
	mov	r2, r12
	mov	r3, r9
	mov	r12, r8
	mov	r9, r1
.LBB4_191:
	add	r1, r2, #1
	bic	r3, r3, #1
	bic	r0, r1, #1
	str	r0, [sp, #80]                   @ 4-byte Spill
	cmp	r3, r0
	bge	.LBB4_183
@ %bb.192:
	add	r0, r12, #1
	bic	r2, r9, #1
	bic	r0, r0, #1
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	str	r0, [sp, #152]                  @ 4-byte Spill
	mvn	r0, r2
	add	r0, r0, r1
	str	r0, [sp, #68]                   @ 4-byte Spill
	add	r0, r3, #1
	mov	r10, #128
	str	r0, [sp, #84]                   @ 4-byte Spill
	add	r0, r2, #1
	str	r2, [sp, #76]                   @ 4-byte Spill
	str	r0, [sp, #60]                   @ 4-byte Spill
	b	.LBB4_194
.LBB4_193:                              @   in Loop: Header=BB4_194 Depth=1
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	ldr	r3, [sp, #144]                  @ 4-byte Reload
	add	r0, r0, #2
	str	r0, [sp, #84]                   @ 4-byte Spill
	add	r3, r3, #2
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	cmp	r3, r0
	bge	.LBB4_183
.LBB4_194:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_199 Depth 2
	ldr	r0, [r4, #16]
	asr	r1, r3, #1
	ldr	r2, [r4, #20]
	str	r3, [sp, #144]                  @ 4-byte Spill
	cmp	r2, #1
	mul	r1, r0, r1
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	muleq	r1, r0, r3
	ldr	r3, [sp, #152]                  @ 4-byte Reload
	cmp	r2, r3
	bge	.LBB4_193
@ %bb.195:                              @   in Loop: Header=BB4_194 Depth=1
	ldr	r3, [r4, #4]
	ldr	r2, [r4]
	add	r1, r3, r1
	ldr	r3, [sp, #144]                  @ 4-byte Reload
	str	r1, [sp, #140]                  @ 4-byte Spill
	add	r1, r1, r0
	str	r1, [sp, #88]                   @ 4-byte Spill
	mla	r1, r0, r3, r2
	ldr	r8, [sp, #68]                   @ 4-byte Reload
	ldr	r9, [sp, #60]                   @ 4-byte Reload
	str	r1, [sp, #136]                  @ 4-byte Spill
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	mla	r0, r0, r1, r2
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	str	r0, [sp, #132]                  @ 4-byte Spill
	mvn	r0, #1
	eor	r0, r3, r0
	add	r0, r0, r1
	str	r0, [sp, #116]                  @ 4-byte Spill
	mvn	r0, r3
	add	r0, r1, r0
	str	r0, [sp, #112]                  @ 4-byte Spill
	orr	r0, r3, #1
	str	r0, [sp, #100]                  @ 4-byte Spill
	b	.LBB4_199
.LBB4_196:                              @   in Loop: Header=BB4_199 Depth=2
	add	r1, r6, r1
	add	r0, r1, r0
	add	r0, r0, #2
	lsr	r1, r0, #2
	ldr	r0, [sp, #140]                  @ 4-byte Reload
.LBB4_197:                              @   in Loop: Header=BB4_199 Depth=2
	ldrb	r2, [r0, r9]!
	rsb	r3, r2, #199
	smlabb	r3, r3, r1, r10
	add	r2, r2, r3, lsr #8
	strb	r2, [r0]
	ldrb	r2, [r0, #-1]
	rsb	r3, r2, #61
	smlabb	r1, r3, r1, r10
	add	r1, r2, r1, lsr #8
	strb	r1, [r0, #-1]
.LBB4_198:                              @   in Loop: Header=BB4_199 Depth=2
	add	r0, r9, #2
	sub	r8, r8, #2
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	add	r1, r9, #1
	mov	r9, r0
	cmp	r1, r2
	bge	.LBB4_193
.LBB4_199:                              @   Parent Loop BB4_194 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	sub	r6, r9, #1
	cmp	r0, #3
	beq	.LBB4_204
@ %bb.200:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #2
	beq	.LBB4_203
@ %bb.201:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #1
	bne	.LBB4_205
@ %bb.202:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r7, [sp, #112]                  @ 4-byte Reload
	add	r11, sp, #172
	mov	r2, r6
	mov	r0, r11
	mov	r1, r7
	bl	stamp_w
	str	r0, [sp, #156]                  @ 4-byte Spill
	mov	r0, r11
	mov	r1, r7
	mov	r2, r9
	bl	stamp_w
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	mov	r11, r0
	add	r0, sp, #172
	mov	r2, r6
	mov	r1, r7
	bl	stamp_w
	mov	r6, r0
	add	r0, sp, #172
	mov	r1, r7
	mov	r2, r9
	b	.LBB4_207
.LBB4_203:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r7, [sp, #112]                  @ 4-byte Reload
	add	r10, sp, #172
	mov	r1, r8
	mov	r0, r10
	mov	r2, r7
	bl	stamp_w
	str	r0, [sp, #156]                  @ 4-byte Spill
	mvn	r0, #1
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	eor	r0, r6, r0
	mov	r2, r7
	add	r1, r0, r1
	mov	r0, r10
	str	r1, [sp, #96]                   @ 4-byte Spill
	bl	stamp_w
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	mov	r11, r0
	mov	r0, r10
	mov	r1, r8
	mov	r2, r7
	bl	stamp_w
	mov	r6, r0
	mov	r0, r10
	mov	r10, #128
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	b	.LBB4_206
.LBB4_204:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r7, [sp, #144]                  @ 4-byte Reload
	add	r11, sp, #172
	mov	r2, r8
	mov	r0, r11
	mov	r1, r7
	bl	stamp_w
	str	r0, [sp, #156]                  @ 4-byte Spill
	mvn	r0, #1
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	eor	r0, r6, r0
	mov	r6, r11
	add	r10, r0, r1
	mov	r0, r11
	mov	r1, r7
	mov	r2, r10
	bl	stamp_w
	ldr	r7, [sp, #100]                  @ 4-byte Reload
	mov	r11, r0
	mov	r0, r6
	mov	r2, r8
	mov	r1, r7
	bl	stamp_w
	mov	r6, r0
	mov	r2, r10
	add	r0, sp, #172
	mov	r1, r7
	mov	r10, #128
	b	.LBB4_207
.LBB4_205:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r7, [sp, #144]                  @ 4-byte Reload
	add	r10, sp, #172
	mov	r1, r6
	mov	r0, r10
	mov	r2, r7
	bl	stamp_w
	str	r0, [sp, #156]                  @ 4-byte Spill
	mov	r0, r10
	mov	r1, r9
	mov	r2, r7
	bl	stamp_w
	ldr	r7, [sp, #100]                  @ 4-byte Reload
	mov	r11, r0
	mov	r0, r10
	mov	r1, r6
	mov	r2, r7
	bl	stamp_w
	mov	r6, r0
	mov	r0, r10
	mov	r10, #128
	mov	r1, r9
.LBB4_206:                              @   in Loop: Header=BB4_199 Depth=2
	mov	r2, r7
.LBB4_207:                              @   in Loop: Header=BB4_199 Depth=2
	bl	stamp_w
	ldr	r7, [sp, #156]                  @ 4-byte Reload
	orr	r1, r7, r6
	orr	r1, r1, r11
	orrs	r1, r1, r0
	beq	.LBB4_198
@ %bb.208:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r1, [sp, #136]                  @ 4-byte Reload
	ldrb	r2, [r1, r9]!
	rsb	r3, r2, #155
	smlabb	r3, r3, r11, r10
	add	r2, r2, r3, lsr #8
	strb	r2, [r1]
	ldrb	r2, [r1, #-1]
	rsb	r3, r2, #155
	smlabb	r3, r3, r7, r10
	add	r2, r2, r3, lsr #8
	strb	r2, [r1, #-1]
	ldr	r1, [sp, #132]                  @ 4-byte Reload
	ldrb	r2, [r1, r9]!
	rsb	r3, r2, #155
	smlabb	r3, r3, r0, r10
	add	r2, r2, r3, lsr #8
	strb	r2, [r1]
	ldrb	r2, [r1, #-1]
	rsb	r3, r2, #155
	smlabb	r3, r3, r6, r10
	add	r2, r2, r3, lsr #8
	strb	r2, [r1, #-1]
	ldr	r2, [r4, #20]
	add	r1, r11, r7
	cmp	r2, #1
	bne	.LBB4_196
@ %bb.209:                              @   in Loop: Header=BB4_199 Depth=2
	ldr	r2, [sp, #140]                  @ 4-byte Reload
	add	r1, r1, #1
	add	r0, r0, r6
	lsr	r1, r1, #1
	add	r0, r0, #1
	ldrb	r3, [r2, r9]!
	rsb	r7, r3, #199
	smlabb	r7, r7, r1, r10
	add	r3, r3, r7, lsr #8
	strb	r3, [r2]
	ldrb	r3, [r2, #-1]
	rsb	r7, r3, #61
	smlabb	r1, r7, r1, r10
	add	r1, r3, r1, lsr #8
	strb	r1, [r2, #-1]
	lsr	r1, r0, #1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	b	.LBB4_197
.Lfunc_end4:
	.size	process, .Lfunc_end4-process
                                        @ -- End function
	.p2align	2                               @ -- Begin function hl_map
	.type	hl_map,%function
hl_map:                                 @ @hl_map
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #32
	stm	sp, {r0, r2}                    @ 8-byte Folded Spill
	str	r3, [sp, #20]                   @ 4-byte Spill
	ldr	r3, [sp, #100]
	ldr	r2, [sp, #92]
	ldr	r6, [sp, #88]
	ldr	r10, [sp, #80]
	ldr	r0, [sp, #84]
	cmp	r0, #0
	beq	.LBB5_45
@ %bb.1:
	ldr	r8, [sp, #96]
	mov	r3, #0
	ldr	lr, [sp, #76]
	mov	r11, r2
	ldr	r4, [sp, #68]
	mov	r7, #0
	b	.LBB5_3
.LBB5_2:                                @   in Loop: Header=BB5_3 Depth=1
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	add	r11, r11, r10
	ldr	r7, [sp, #8]                    @ 4-byte Reload
	mov	r3, #0
	add	r0, r0, lr
	ldr	r6, [sp, #88]
	str	r0, [sp, #20]                   @ 4-byte Spill
	add	r7, r7, #1
	ldr	r0, [sp, #84]
	cmp	r7, r0
	beq	.LBB5_17
.LBB5_3:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_4 Depth 2
                                        @     Child Loop BB5_8 Depth 2
                                        @       Child Loop BB5_11 Depth 3
                                        @         Child Loop BB5_13 Depth 4
                                        @     Child Loop BB5_16 Depth 2
	mla	r2, r7, lr, lr
	ldr	r0, [sp, #72]
	str	r11, [sp, #12]                  @ 4-byte Spill
	cmp	r2, r0
	movhs	r2, r0
	mov	r0, r8
	str	r2, [sp, #28]                   @ 4-byte Spill
	mov	r2, r10
	cmp	r10, #0
	beq	.LBB5_5
.LBB5_4:                                @   Parent Loop BB5_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strh	r3, [r0], #2
	subs	r2, r2, #1
	bne	.LBB5_4
.LBB5_5:                                @   in Loop: Header=BB5_3 Depth=1
	mul	r2, r7, lr
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	str	r7, [sp, #8]                    @ 4-byte Spill
	str	r2, [sp, #16]                   @ 4-byte Spill
	cmp	r0, r2
	bls	.LBB5_14
@ %bb.6:                                @   in Loop: Header=BB5_3 Depth=1
	ldr	r2, [sp]                        @ 4-byte Reload
	ldr	r3, [sp, #4]                    @ 4-byte Reload
	ldr	r0, [r2]
	ldr	r2, [r2, #16]
	add	r0, r0, r3
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	mla	r0, r2, r3, r0
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	lsl	r2, r2, #1
	str	r2, [sp, #24]                   @ 4-byte Spill
	b	.LBB5_8
.LBB5_7:                                @   in Loop: Header=BB5_8 Depth=2
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	add	r3, r3, #2
	add	r0, r0, r2
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	cmp	r3, r2
	bhs	.LBB5_14
.LBB5_8:                                @   Parent Loop BB5_3 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_11 Depth 3
                                        @         Child Loop BB5_13 Depth 4
	cmp	r10, #0
	beq	.LBB5_7
@ %bb.9:                                @   in Loop: Header=BB5_8 Depth=2
	mov	r2, #0
	mov	r11, r0
	b	.LBB5_11
.LBB5_10:                               @   in Loop: Header=BB5_11 Depth=3
	add	r6, r8, r2, lsl #1
	add	r2, r2, #1
	add	r11, r11, lr
	cmp	r2, r10
	ldrh	r5, [r6]
	add	r7, r5, r7
	strh	r7, [r6]
	beq	.LBB5_7
.LBB5_11:                               @   Parent Loop BB5_3 Depth=1
                                        @     Parent Loop BB5_8 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB5_13 Depth 4
	mla	r12, r2, lr, lr
	mov	r7, #0
	mul	r6, r2, lr
	cmp	r12, r4
	movhs	r12, r4
	cmp	r6, r12
	bhs	.LBB5_10
@ %bb.12:                               @   in Loop: Header=BB5_11 Depth=3
	mov	r9, r11
.LBB5_13:                               @   Parent Loop BB5_3 Depth=1
                                        @     Parent Loop BB5_8 Depth=2
                                        @       Parent Loop BB5_11 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r5, [r9], #2
	add	r6, r6, #2
	cmp	r6, r12
	ldrb	r5, [r1, r5]
	add	r7, r7, r5
	blo	.LBB5_13
	b	.LBB5_10
.LBB5_14:                               @   in Loop: Header=BB5_3 Depth=1
	ldr	r11, [sp, #12]                  @ 4-byte Reload
	cmp	r10, #0
	beq	.LBB5_2
@ %bb.15:                               @   in Loop: Header=BB5_3 Depth=1
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r3, r11
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	mov	r5, lr
	mov	r7, r8
	mov	r6, r10
	sub	r0, r0, r2
	mov	r2, #1
	add	r0, r0, #1
	lsr	r12, r0, #1
.LBB5_16:                               @   Parent Loop BB5_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	cmp	r4, r5
	add	r9, r5, lr
	movlo	r5, r4
	ldrh	r0, [r7], #2
	add	r5, r5, r2
	sub	r2, r2, lr
	subs	r6, r6, #1
	lsr	r5, r5, #1
	mul	r5, r5, r12
	add	r0, r0, r5, lsr #1
	udiv	r0, r0, r5
	mov	r5, r9
	strb	r0, [r3], #1
	bne	.LBB5_16
	b	.LBB5_2
.LBB5_17:
	ldr	r3, [sp, #100]
	sub	lr, r10, #1
	mov	r0, #1
	cmp	r6, lr
	add	r1, r6, #1
	ldr	r7, [sp, #92]
	movlo	lr, r6
	sub	r12, r3, r6
	orr	r0, r0, r6, lsl #1
	add	r8, r3, r1
	add	r9, lr, #1
	mov	r11, #0
	b	.LBB5_19
.LBB5_18:                               @   in Loop: Header=BB5_19 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB5_26
.LBB5_19:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_21 Depth 2
                                        @     Child Loop BB5_23 Depth 2
                                        @     Child Loop BB5_25 Depth 2
	cmp	r10, #0
	beq	.LBB5_18
@ %bb.20:                               @   in Loop: Header=BB5_19 Depth=1
	mov	r6, #0
.LBB5_21:                               @   Parent Loop BB5_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r7, r6]
	strb	r2, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB5_21
@ %bb.22:                               @   in Loop: Header=BB5_19 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB5_23:                               @   Parent Loop BB5_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB5_23
@ %bb.24:                               @   in Loop: Header=BB5_19 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB5_25:                               @   Parent Loop BB5_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r5, r6
	udiv	r2, r2, r0
	strb	r2, [r7, r4]
	add	r2, r1, r4
	cmp	r2, r10
	ldrblo	r2, [r8, r4]
	addlo	r5, r5, r2
	cmp	r4, r6
	ldrbhs	r2, [r12, r4]
	add	r4, r4, #1
	subhs	r5, r5, r2
	cmp	r10, r4
	bne	.LBB5_25
	b	.LBB5_18
.LBB5_26:
	ldr	r7, [sp, #92]
	add	r9, lr, #1
	mov	r11, #0
	b	.LBB5_28
.LBB5_27:                               @   in Loop: Header=BB5_28 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB5_35
.LBB5_28:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_30 Depth 2
                                        @     Child Loop BB5_32 Depth 2
                                        @     Child Loop BB5_34 Depth 2
	cmp	r10, #0
	beq	.LBB5_27
@ %bb.29:                               @   in Loop: Header=BB5_28 Depth=1
	mov	r6, #0
.LBB5_30:                               @   Parent Loop BB5_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7, r6]
	strb	r5, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB5_30
@ %bb.31:                               @   in Loop: Header=BB5_28 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB5_32:                               @   Parent Loop BB5_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB5_32
@ %bb.33:                               @   in Loop: Header=BB5_28 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB5_34:                               @   Parent Loop BB5_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r5, r6
	udiv	r2, r2, r0
	strb	r2, [r7, r4]
	add	r2, r1, r4
	cmp	r2, r10
	ldrblo	r2, [r8, r4]
	addlo	r5, r5, r2
	cmp	r4, r6
	ldrbhs	r2, [r12, r4]
	add	r4, r4, #1
	subhs	r5, r5, r2
	cmp	r10, r4
	bne	.LBB5_34
	b	.LBB5_27
.LBB5_35:
	ldr	r4, [sp, #92]
	add	lr, lr, #1
	ldr	r11, [sp, #84]
	mov	r9, #0
	b	.LBB5_37
.LBB5_36:                               @   in Loop: Header=BB5_37 Depth=1
	add	r9, r9, #1
	add	r4, r4, r10
	cmp	r9, r11
	beq	.LBB5_44
.LBB5_37:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_39 Depth 2
                                        @     Child Loop BB5_41 Depth 2
                                        @     Child Loop BB5_43 Depth 2
	cmp	r10, #0
	beq	.LBB5_36
@ %bb.38:                               @   in Loop: Header=BB5_37 Depth=1
	mov	r7, #0
.LBB5_39:                               @   Parent Loop BB5_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r4, r7]
	strb	r2, [r3, r7]
	add	r7, r7, #1
	cmp	r10, r7
	bne	.LBB5_39
@ %bb.40:                               @   in Loop: Header=BB5_37 Depth=1
	mov	r7, #0
	mov	r6, r3
	mov	r5, lr
.LBB5_41:                               @   Parent Loop BB5_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r5, r5, #1
	add	r7, r7, r2
	bne	.LBB5_41
@ %bb.42:                               @   in Loop: Header=BB5_37 Depth=1
	ldr	r6, [sp, #88]
	mov	r5, #0
.LBB5_43:                               @   Parent Loop BB5_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r7, r6
	udiv	r2, r2, r0
	strb	r2, [r4, r5]
	add	r2, r1, r5
	cmp	r2, r10
	ldrblo	r2, [r8, r5]
	addlo	r7, r7, r2
	cmp	r5, r6
	ldrbhs	r2, [r12, r5]
	add	r5, r5, #1
	subhs	r7, r7, r2
	cmp	r10, r5
	bne	.LBB5_43
	b	.LBB5_36
.LBB5_44:
	sub	r7, r11, #1
	ldr	r2, [sp, #92]
	cmp	r6, r7
	movlo	r7, r6
	cmp	r10, #0
	bne	.LBB5_47
	b	.LBB5_74
.LBB5_45:
	cmp	r10, #0
	beq	.LBB5_74
@ %bb.46:
	mov	r0, #1
	add	r1, r6, #1
	orr	r0, r0, r6, lsl #1
	mov	r7, r6
.LBB5_47:
	add	r12, r3, r1
	sub	r8, r3, r6
	add	r9, r7, #1
	mov	lr, r2
	mov	r11, #0
	str	r7, [sp, #28]                   @ 4-byte Spill
	b	.LBB5_49
.LBB5_48:                               @   in Loop: Header=BB5_49 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB5_56
.LBB5_49:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_51 Depth 2
                                        @     Child Loop BB5_53 Depth 2
                                        @     Child Loop BB5_55 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB5_48
@ %bb.50:                               @   in Loop: Header=BB5_49 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB5_51:                               @   Parent Loop BB5_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB5_51
@ %bb.52:                               @   in Loop: Header=BB5_49 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB5_53:                               @   Parent Loop BB5_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB5_53
@ %bb.54:                               @   in Loop: Header=BB5_49 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB5_55:                               @   Parent Loop BB5_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r6, r5, r6
	udiv	r6, r6, r0
	strb	r6, [r7]
	add	r6, r1, r4
	cmp	r6, r2
	ldr	r2, [sp, #84]
	ldrblo	r6, [r12, r4]
	add	r7, r7, r10
	addlo	r5, r5, r6
	ldr	r6, [sp, #88]
	cmp	r4, r6
	ldrbhs	r6, [r8, r4]
	add	r4, r4, #1
	subhs	r5, r5, r6
	ldrhs	r6, [sp, #88]
	cmp	r2, r4
	bne	.LBB5_55
	b	.LBB5_48
.LBB5_56:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r11, #0
	ldr	lr, [sp, #92]
	add	r9, r2, #1
	b	.LBB5_58
.LBB5_57:                               @   in Loop: Header=BB5_58 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB5_65
.LBB5_58:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_60 Depth 2
                                        @     Child Loop BB5_62 Depth 2
                                        @     Child Loop BB5_64 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB5_57
@ %bb.59:                               @   in Loop: Header=BB5_58 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB5_60:                               @   Parent Loop BB5_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB5_60
@ %bb.61:                               @   in Loop: Header=BB5_58 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB5_62:                               @   Parent Loop BB5_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB5_62
@ %bb.63:                               @   in Loop: Header=BB5_58 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB5_64:                               @   Parent Loop BB5_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r6, r5, r6
	udiv	r6, r6, r0
	strb	r6, [r7]
	add	r6, r1, r4
	cmp	r6, r2
	ldr	r2, [sp, #84]
	ldrblo	r6, [r12, r4]
	add	r7, r7, r10
	addlo	r5, r5, r6
	ldr	r6, [sp, #88]
	cmp	r4, r6
	ldrbhs	r6, [r8, r4]
	add	r4, r4, #1
	subhs	r5, r5, r6
	ldrhs	r6, [sp, #88]
	cmp	r2, r4
	bne	.LBB5_64
	b	.LBB5_57
.LBB5_65:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r9, #0
	ldr	r11, [sp, #92]
	add	lr, r2, #1
	ldr	r2, [sp, #84]
	b	.LBB5_67
.LBB5_66:                               @   in Loop: Header=BB5_67 Depth=1
	add	r9, r9, #1
	add	r11, r11, #1
	cmp	r9, r10
	beq	.LBB5_74
.LBB5_67:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_69 Depth 2
                                        @     Child Loop BB5_71 Depth 2
                                        @     Child Loop BB5_73 Depth 2
	cmp	r2, #0
	beq	.LBB5_66
@ %bb.68:                               @   in Loop: Header=BB5_67 Depth=1
	mov	r7, #0
	mov	r6, r11
.LBB5_69:                               @   Parent Loop BB5_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB5_69
@ %bb.70:                               @   in Loop: Header=BB5_67 Depth=1
	mov	r4, #0
	mov	r7, r3
	mov	r6, lr
.LBB5_71:                               @   Parent Loop BB5_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7], #1
	subs	r6, r6, #1
	add	r4, r4, r5
	bne	.LBB5_71
@ %bb.72:                               @   in Loop: Header=BB5_67 Depth=1
	ldr	r6, [sp, #88]
	mov	r7, #0
	mov	r5, r11
.LBB5_73:                               @   Parent Loop BB5_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r6, r4, r6
	udiv	r6, r6, r0
	strb	r6, [r5]
	add	r6, r1, r7
	cmp	r6, r2
	add	r5, r5, r10
	ldrblo	r6, [r12, r7]
	addlo	r4, r4, r6
	ldr	r6, [sp, #88]
	cmp	r7, r6
	ldrbhs	r6, [r8, r7]
	add	r7, r7, #1
	subhs	r4, r4, r6
	ldrhs	r6, [sp, #88]
	cmp	r2, r7
	bne	.LBB5_73
	b	.LBB5_66
.LBB5_74:
	add	sp, sp, #32
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end5:
	.size	hl_map, .Lfunc_end5-hl_map
                                        @ -- End function
	.p2align	2                               @ -- Begin function stamp_w
	.type	stamp_w,%function
stamp_w:                                @ @stamp_w
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #36
	ldr	r10, [r0, #32]
	cmp	r10, #0
	beq	.LBB6_30
@ %bb.1:
	ldr	r6, [r0, #184]
	movw	r4, #34079
	ldr	r7, [r0, #180]
	movt	r4, #20971
	sub	r2, r2, r6
	ldr	r3, [r0]
	sub	r1, r1, r7
	mov	r7, #2
	orr	r6, r7, r2, lsl #2
	mov	r12, #0
	sub	r2, r3, r6
	orr	r1, r7, r1, lsl #2
	str	r3, [sp, #20]                   @ 4-byte Spill
	rsb	r2, r2, r2, lsl #4
	ldr	lr, [r0, #28]
	str	r6, [sp, #32]                   @ 4-byte Spill
	sub	r2, r1, r2, asr #7
	add	r1, r3, r3, lsl #3
	lsl	r1, r1, #3
	smmul	r1, r1, r4
	asr	r5, r1, #5
	add	r1, r5, r1, lsr #31
	subs	r5, r6, r1
	movle	r5, r12
	sublt	r5, r1, r6
	rsb	r1, r3, r3, lsl #4
	lsl	r1, r1, #1
	mul	r7, r5, r5
	smmul	r1, r1, r4
	asr	r5, r1, #5
	add	r1, r5, r1, lsr #31
	subs	r5, r6, r1
	movle	r5, r12
	sublt	r5, r1, r6
	mul	r1, r5, r5
	cmp	r1, r7
	movlo	r7, r1
	mov	r1, #22
	mul	r1, r3, r1
	str	r7, [sp, #4]                    @ 4-byte Spill
	smmul	r1, r1, r4
	asr	r4, r1, #5
	add	r1, r4, r1, lsr #31
	subs	r1, r6, r1
	movle	r1, r12
	str	r1, [sp]                        @ 4-byte Spill
	add	r1, r3, r3, lsr #31
	sub	r4, r6, r1, asr #1
	asr	r1, r1, #1
	mov	r6, #0
	str	r1, [sp, #28]                   @ 4-byte Spill
	mul	r3, r4, r4
	mov	r4, #-2147483648
	str	r3, [sp, #12]                   @ 4-byte Spill
	b	.LBB6_4
.LBB6_2:                                @   in Loop: Header=BB6_4 Depth=1
	mov	r4, r5
.LBB6_3:                                @   in Loop: Header=BB6_4 Depth=1
	add	r6, r6, #1
	cmp	r10, r6
	beq	.LBB6_31
.LBB6_4:                                @ =>This Inner Loop Header: Depth=1
	add	r1, r0, r6
	mov	r5, r4
	ldrb	r1, [r1, #36]
	and	r4, r1, #254
	cmp	r4, #12
	beq	.LBB6_2
@ %bb.5:                                @   in Loop: Header=BB6_4 Depth=1
	add	r4, r0, r6, lsl #2
	ldr	r7, [r4, #52]
	sub	r3, r7, lr
	cmp	r2, r3
	blt	.LBB6_2
@ %bb.6:                                @   in Loop: Header=BB6_4 Depth=1
	ldr	r4, [r4, #116]
	add	r3, r7, lr
	add	r3, r3, r4
	cmp	r2, r3
	bgt	.LBB6_2
@ %bb.7:                                @   in Loop: Header=BB6_4 Depth=1
	cmp	r1, #9
	bhi	.LBB6_12
@ %bb.8:                                @   in Loop: Header=BB6_4 Depth=1
	ldr	r4, [r0, #8]
	ldr	r3, [r0, #4]
	add	r8, r4, r7
	sub	r7, r7, r4
	ldr	r9, [r0, #12]
	add	r12, r7, r3
	movw	r3, :lower16:(glyph_d2.SEG7-(.LPC6_0+8))
	movt	r3, :upper16:(glyph_d2.SEG7-(.LPC6_0+8))
.LPC6_0:
	add	r3, pc, r3
	ldrb	r11, [r3, r1]
	mov	r1, #-2147483648
	tst	r11, #1
	beq	.LBB6_10
@ %bb.9:                                @   in Loop: Header=BB6_4 Depth=1
	sub	r1, r12, r9
	mov	r3, #0
	subs	r1, r2, r1
	add	r7, r9, r8
	movle	r1, r3
	subs	r7, r7, r2
	movle	r7, r1
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	sub	r1, r1, r4
	mul	r1, r1, r1
	mla	r1, r7, r7, r1
.LBB6_10:                               @   in Loop: Header=BB6_4 Depth=1
	tst	r11, #2
	str	r8, [sp, #24]                   @ 4-byte Spill
	bne	.LBB6_15
@ %bb.11:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r7, r1
	b	.LBB6_16
.LBB6_12:                               @   in Loop: Header=BB6_4 Depth=1
	cmp	r1, #11
	beq	.LBB6_27
@ %bb.13:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r4, #-2147483648
	cmp	r1, #10
	bne	.LBB6_29
@ %bb.14:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r1, [r0, #8]
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	ldr	r3, [r0, #24]
	subs	r1, r1, r4
	ldr	r4, [sp]                        @ 4-byte Reload
	add	r3, r3, r3, lsr #31
	movle	r1, r4
	sub	r4, r2, r7
	sub	r3, r4, r3, asr #1
	mul	r3, r3, r3
	b	.LBB6_28
.LBB6_15:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	ldr	r8, [sp, #32]                   @ 4-byte Reload
	sub	r7, r3, r9
	mov	r3, #0
	subs	r7, r8, r7
	movle	r7, r3
	add	r3, r9, r4
	subs	r3, r3, r8
	movle	r3, r7
	sub	r7, r2, r12
	mul	r7, r7, r7
	mla	r7, r3, r3, r7
	cmp	r1, r7
	movlo	r7, r1
.LBB6_16:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	tst	r11, #4
	str	r4, [sp, #16]                   @ 4-byte Spill
	sub	r8, r1, r4
	bne	.LBB6_22
@ %bb.17:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r1, r7
	tst	r11, #8
	beq	.LBB6_23
.LBB6_18:                               @   in Loop: Header=BB6_4 Depth=1
	sub	r3, r12, r9
	ldr	r4, [sp, #24]                   @ 4-byte Reload
	subs	r3, r2, r3
	mov	r7, #0
	movle	r3, r7
	add	r7, r9, r4
	subs	r7, r7, r2
	movle	r7, r3
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	sub	r3, r3, r8
	mul	r3, r3, r3
	mla	r7, r7, r7, r3
	cmp	r1, r7
	movlo	r7, r1
	tst	r11, #16
	beq	.LBB6_24
.LBB6_19:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	sub	r1, r8, r9
	mov	r3, #0
	ldr	r8, [sp, #24]                   @ 4-byte Reload
	subs	r1, r4, r1
	movle	r1, r3
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	add	r3, r9, r3
	subs	r3, r3, r4
	movle	r3, r1
	sub	r1, r2, r8
	mul	r1, r1, r1
	mla	r1, r3, r3, r1
	cmp	r7, r1
	movlo	r1, r7
	tst	r11, #32
	beq	.LBB6_25
.LBB6_20:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	mov	r7, #0
	ldr	r4, [sp, #16]                   @ 4-byte Reload
	str	r12, [sp, #8]                   @ 4-byte Spill
	sub	r3, r3, r9
	ldr	r12, [sp, #32]                  @ 4-byte Reload
	add	r4, r9, r4
	subs	r3, r12, r3
	movle	r3, r7
	subs	r4, r4, r12
	movle	r4, r3
	sub	r3, r2, r8
	ldr	r12, [sp, #8]                   @ 4-byte Reload
	mul	r3, r3, r3
	mla	r7, r4, r4, r3
	cmp	r1, r7
	movlo	r7, r1
	tst	r11, #64
	beq	.LBB6_26
.LBB6_21:                               @   in Loop: Header=BB6_4 Depth=1
	sub	r1, r12, r9
	mov	r3, #0
	subs	r1, r2, r1
	movle	r1, r3
	add	r3, r9, r8
	subs	r3, r3, r2
	movle	r3, r1
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	mla	r4, r3, r3, r1
	cmp	r7, r4
	movlo	r4, r7
	b	.LBB6_29
.LBB6_22:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	sub	r1, r8, r9
	mov	r3, #0
	subs	r1, r4, r1
	movle	r1, r3
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	add	r3, r9, r3
	subs	r3, r3, r4
	movle	r3, r1
	sub	r1, r2, r12
	mul	r1, r1, r1
	mla	r1, r3, r3, r1
	cmp	r7, r1
	movlo	r1, r7
	tst	r11, #8
	bne	.LBB6_18
.LBB6_23:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r7, r1
	tst	r11, #16
	bne	.LBB6_19
.LBB6_24:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r1, r7
	ldr	r8, [sp, #24]                   @ 4-byte Reload
	tst	r11, #32
	bne	.LBB6_20
.LBB6_25:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r7, r1
	tst	r11, #64
	bne	.LBB6_21
.LBB6_26:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r4, r7
	b	.LBB6_29
.LBB6_27:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r3, [r0, #24]
	sub	r1, r2, r7
	add	r3, r3, r3, lsr #31
	sub	r1, r1, r3, asr #1
	ldr	r3, [sp, #4]                    @ 4-byte Reload
.LBB6_28:                               @   in Loop: Header=BB6_4 Depth=1
	mla	r4, r1, r1, r3
.LBB6_29:                               @   in Loop: Header=BB6_4 Depth=1
	cmp	r5, r4
	movlo	r4, r5
	b	.LBB6_3
.LBB6_30:
	mov	r4, #-2147483648
.LBB6_31:
	ldr	r2, [r0, #196]
	mov	r1, #0
	cmp	r4, r2
	bhs	.LBB6_36
@ %bb.32:
	ldr	r2, [r0, #188]
	mov	r1, #256
	cmp	r4, r2
	mov	r2, #256
	ble	.LBB6_35
@ %bb.33:
	ldr	r3, [r0, #192]
	mov	r2, #0
	cmp	r3, r4
	ble	.LBB6_35
@ %bb.34:
	sub	r2, r3, r4
	ldr	r3, [r0, #200]
	mul	r2, r3, r2
	asr	r2, r2, #16
.LBB6_35:
	ldr	r0, [r0, #204]
	mov	r3, #90
	bic	r2, r2, r2, asr #31
	mul	r0, r0, r4
	sub	r0, r1, r0, asr #16
	bic	r0, r0, r0, asr #31
	cmp	r0, #256
	movge	r0, r1
	cmp	r1, r2
	mul	r0, r0, r0
	lsr	r0, r0, #8
	mul	r0, r0, r3
	rsb	r3, r2, #256
	movlo	r3, #0
	sub	r0, r1, r0, lsr #8
	mul	r0, r0, r3
	sub	r1, r1, r0, lsr #8
.LBB6_36:
	mov	r0, r1
	add	sp, sp, #36
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end6:
	.size	stamp_w, .Lfunc_end6-stamp_w
                                        @ -- End function
	.type	active_rect.AR,%object          @ @active_rect.AR
    .p2align 4                          @ 原来的只读常量段，并进 .text
active_rect.AR:
	.ascii	"\003\002"
	.ascii	"\004\003"
	.zero	2,1
	.ascii	"/\024"
	.ascii	"\020\t"
	.ascii	"\004\005"
	.ascii	"\006\007"
	.ascii	"A\030"
	.size	active_rect.AR, 16

	.type	glyph_d2.SEG7,%object           @ @glyph_d2.SEG7
    .p2align 4                          @ 原来的只读常量段，并进 .text
glyph_d2.SEG7:
	.ascii	"?\006[Ofm}\007\177o"
	.size	glyph_d2.SEG7, 10

