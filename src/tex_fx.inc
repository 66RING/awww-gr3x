@ 由 tools/build_tex.py 从 src/tex_fx.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror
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
	sub	sp, sp, #164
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
	ldr	r5, [r7, #52]
	movw	r1, #2888
	str	r0, [sp, #36]                   @ 4-byte Spill
	mov	r0, r5
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_14
@ %bb.11:
	ldrb	r0, [r5, #2777]
	ldrb	r6, [r5, #2880]
	ldrb	r1, [r5, #2788]
	orr	r0, r6, r0
	ldrb	r2, [r5, #2789]
	orr	r0, r0, r1
	ldrb	r3, [r5, #2790]
	orr	r0, r0, r2
	ldrb	r1, [r5, #2791]
	orr	r0, r0, r3
	orr	r0, r0, r1
	ldrb	r1, [r5, #2792]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2793]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2794]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2795]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2796]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2797]
	orr	r0, r0, r1
	ldrb	r1, [r5, #2798]
	orrs	r0, r0, r1
	ldr	r0, [sp, #36]                   @ 4-byte Reload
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
	ldr	r1, [sp, #36]                   @ 4-byte Reload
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
	ldr	r5, [r7, #56]
	mov	r1, #16
	ldr	r4, [r7, #76]
	mov	r0, r5
	bl	ram_ok
	cmp	r0, #0
	ldrbne	r0, [r5, #12]
	cmpne	r0, #0
	bne	.LBB0_23
.LBB0_19:
	mov	r1, #229
.LBB0_20:
	ldr	r0, [sp, #36]                   @ 4-byte Reload
.LBB0_21:
	str	r1, [r0, #60]
.LBB0_22:
	add	sp, sp, #164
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
	add	r8, sp, #68
	mov	r0, r10
	mov	r2, #640
	mov	r3, #480
	mov	r1, r8
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB0_57
@ %bb.26:
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	movw	r6, #34079
	add	r11, r7, #64
	add	r5, sp, #40
	mov	r9, #1
	mov	r4, #0
	movt	r6, #20971
	add	r0, r8, #20
	str	r0, [sp, #12]                   @ 4-byte Spill
	str	r10, [sp, #16]                  @ 4-byte Spill
	str	r11, [sp, #8]                   @ 4-byte Spill
	b	.LBB0_29
.LBB0_27:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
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
	ldr	r1, [sp, #76]
	ldr	r7, [sp, #80]
	ldr	r3, [sp, #52]
	mul	r0, r1, r7
	umull	r2, r0, r0, r6
	ldr	r2, [sp, #48]
	mul	r7, r7, r2
	mls	r1, r1, r3, r7
	cmp	r1, #0
	rsbmi	r1, r1, #0
	cmp	r1, r0, lsr #5
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	bhi	.LBB0_28
@ %bb.32:                               @   in Loop: Header=BB0_29 Depth=1
	cmp	r9, #0
	beq	.LBB0_40
@ %bb.33:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r7, [sp, #60]
	mvn	r0, #0
	str	r4, [sp, #20]                   @ 4-byte Spill
	subs	r7, r7, #1
	ldr	r6, [sp, #44]
	movwne	r7, #1
	ldr	r4, [sp, #40]
	ldr	r1, [sp, #56]
	add	r7, r0, r3, lsr r7
	sub	r3, r3, #1
	str	r6, [sp, #32]                   @ 4-byte Spill
	add	r6, r2, r6
	add	r2, r2, r4
	mla	r5, r1, r3, r2
	mov	r3, r9
	str	r9, [sp, #24]                   @ 4-byte Spill
	mla	r0, r7, r1, r6
	ldr	r6, [sp, #12]                   @ 4-byte Reload
	mov	r7, #0
	str	r0, [sp, #28]                   @ 4-byte Spill
	b	.LBB0_35
.LBB0_34:                               @   in Loop: Header=BB0_35 Depth=2
	orr	r7, r2, r7
	add	r6, r6, #24
	subs	r3, r3, #1
	beq	.LBB0_39
.LBB0_35:                               @   Parent Loop BB0_29 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	lr, [r6, #-8]
	ldr	r9, [r6, #-20]
	ldr	r1, [r6, #-12]
	sub	r0, lr, #1
	ldr	r12, [r6, #-4]
	cmp	r5, r9
	add	r2, r1, r9
	ldr	r8, [r6, #-16]
	mla	r10, r0, r12, r2
	mov	r2, #1
	cmphi	r10, r4
	bhi	.LBB0_34
@ %bb.36:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [r6]
	mvn	r11, #0
	add	r1, r1, r8
	subs	r0, r0, #1
	movwne	r0, #1
	cmp	r5, r8
	add	r0, r11, lr, lsr r0
	mla	r1, r0, r12, r1
	cmphi	r1, r4
	bhi	.LBB0_34
@ %bb.37:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	cmp	r10, r0
	ldrhi	r0, [sp, #28]                   @ 4-byte Reload
	cmphi	r0, r9
	bhi	.LBB0_34
@ %bb.38:                               @   in Loop: Header=BB0_35 Depth=2
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	cmp	r0, r8
	mov	r0, #0
	movwhi	r0, #1
	cmp	r1, r2
	mov	r1, #0
	movwhi	r1, #1
	and	r2, r1, r0
	b	.LBB0_34
.LBB0_39:                               @   in Loop: Header=BB0_29 Depth=1
	ldr	r9, [sp, #24]                   @ 4-byte Reload
	add	r8, sp, #68
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r5, sp, #40
	ldr	r10, [sp, #16]                  @ 4-byte Reload
	cmp	r7, #0
	ldr	r11, [sp, #8]                   @ 4-byte Reload
	ldr	r4, [sp, #20]                   @ 4-byte Reload
	bne	.LBB0_41
.LBB0_40:                               @   in Loop: Header=BB0_29 Depth=1
	add	r0, r9, r9, lsl #1
	mov	lr, r1
	mov	r1, r5
	add	r9, r9, #1
	add	r12, r8, r0, lsl #3
	ldm	r1, {r0, r2, r3, r5, r6, r7}
	mov	r1, lr
	stm	r12, {r0, r2, r3, r5, r6, r7}
	add	r5, sp, #40
.LBB0_41:                               @   in Loop: Header=BB0_29 Depth=1
	movw	r6, #34079
	movt	r6, #20971
	b	.LBB0_28
.LBB0_42:
	ldr	r0, [r1, #52]
	mov	r2, #0
	str	r2, [sp, #28]                   @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB0_45
@ %bb.43:
	tst	r0, #3
	bne	.LBB0_45
@ %bb.44:
	mov	r1, #98304
	bl	ram_ok
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	str	r0, [sp, #28]                   @ 4-byte Spill
.LBB0_45:
	cmp	r9, #0
	beq	.LBB0_56
@ %bb.46:
	mov	r5, r1
	ldr	r0, [r1, #44]
	ldr	r3, [r5, #20]
	movw	r4, #4185
	ldr	r7, [r5, #24]
	mov	r2, #1000
	ldr	r1, [r1, #40]
	movw	r12, #15469
	mul	r3, r3, r4
	movw	r4, #44640
	ldr	r6, [r5, #28]
	mul	r7, r7, r4
	movt	r12, #11291
	mov	r10, #0
	mla	r0, r1, r2, r0
	movw	r1, #17767
	movt	r1, #291
	movw	r2, #11577
	str	r9, [sp, #24]                   @ 4-byte Spill
	add	r3, r7, r3, lsl #7
	mov	r7, #1440
	mla	r3, r6, r7, r3
	movt	r2, #10618
	add	r0, r0, r1
	ldr	r1, [r5, #32]
	eor	r0, r0, r0, lsr #15
	rsb	r7, r1, r1, lsl #4
	mul	r0, r0, r12
	add	r3, r3, r7, lsl #2
	ldr	r7, [r5, #36]
	add	r3, r3, r7
	eor	r3, r3, r3, lsr #15
	eor	r0, r0, r0, lsr #12
	mul	r1, r3, r12
	mul	r0, r0, r2
	eor	r1, r1, r1, lsr #12
	mul	r1, r1, r2
	eor	r2, r0, r1
	eor	r1, r1, r2, lsr #15
	eor	r0, r1, r0
	str	r0, [sp, #20]                   @ 4-byte Spill
	mov	r1, r5
	ldr	r0, [sp, #76]
	str	r0, [sp, #16]                   @ 4-byte Spill
	b	.LBB0_50
.LBB0_47:                               @   in Loop: Header=BB0_50 Depth=1
	mov	r6, #0
.LBB0_48:                               @   in Loop: Header=BB0_50 Depth=1
	cmp	r6, #64
	mov	r0, #256
	movls	r6, #64
	cmp	r6, #256
	movhs	r6, r0
	mov	r1, r7
.LBB0_49:                               @   in Loop: Header=BB0_50 Depth=1
	ldr	r7, [r5, #12]
	ldr	r9, [r5, #16]
	sub	r2, r7, #1
	ldr	r0, [r5]
	str	r0, [sp, #32]                   @ 4-byte Spill
	mla	r4, r2, r9, r11
	ldr	r2, [r1, #56]
	mov	r1, r4
	blx	r2
	ldr	r0, [r5, #20]
	mvn	r1, #0
	ldr	r8, [r5, #4]
	subs	r0, r0, #1
	movwne	r0, #1
	add	r0, r1, r7, lsr r0
	mla	r9, r0, r9, r11
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [r0, #56]
	mov	r0, r8
	mov	r1, r9
	blx	r2
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	r2, r6
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	str	r0, [sp]
	mov	r0, r5
	bl	process
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	mov	r1, r4
	ldr	r2, [r0, #56]
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	blx	r2
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	mov	r1, r9
	ldr	r2, [r0, #56]
	mov	r0, r8
	add	r8, sp, #68
	blx	r2
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r10, r10, #1
	ldr	r9, [sp, #24]                   @ 4-byte Reload
	cmp	r10, r9
	beq	.LBB0_56
.LBB0_50:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_52 Depth 2
                                        @     Child Loop BB0_55 Depth 2
	add	r0, r10, r10, lsl #1
	mov	r6, #256
	cmp	r10, #0
	add	r5, r8, r0, lsl #3
	ldr	r11, [r5, #8]
	beq	.LBB0_49
@ %bb.51:                               @   in Loop: Header=BB0_50 Depth=1
	mov	r7, r1
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	lsl	r0, r11, #16
	mov	r2, #1073741824
	udiv	r0, r0, r1
.LBB0_52:                               @   Parent Loop BB0_50 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r2
	lsr	r2, r2, #2
	cmp	r1, r0
	bhi	.LBB0_52
@ %bb.53:                               @   in Loop: Header=BB0_50 Depth=1
	cmp	r1, #0
	beq	.LBB0_47
@ %bb.54:                               @   in Loop: Header=BB0_50 Depth=1
	mov	r2, #0
.LBB0_55:                               @   Parent Loop BB0_50 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r3, r2, r1
	add	r6, r1, r2, lsr #1
	cmp	r0, r3
	lsrlo	r6, r2, #1
	subhs	r0, r0, r3
	lsrs	r1, r1, #2
	mov	r2, r6
	bne	.LBB0_55
	b	.LBB0_48
.LBB0_56:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r2, r1
	orr	r0, r0, r9, lsl #8
	orr	r1, r0, #160
	b	.LBB0_58
.LBB0_57:
	mov	r1, #228
	ldr	r2, [sp, #36]                   @ 4-byte Reload
.LBB0_58:
	str	r1, [r2, #60]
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
	ands	r2, r5, #15
	bne	.LBB2_9
@ %bb.15:
	ldr	r9, [r12, #8]
	ldr	r10, [r12, #4]
	orr	r2, r9, r10
	tst	r2, #15
	popne	{r4, r5, r6, r7, r8, r9, r10, pc}
.LBB2_16:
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
	.p2align	2                               @ -- Begin function process
	.type	process,%function
process:                                @ @process
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #340
	mov	r9, r0
	mov	r0, #0
	str	r0, [sp, #92]                   @ 4-byte Spill
	mov	r12, r1
	ldr	r6, [r9, #8]
	ldr	r4, [r9, #12]
	ldr	r0, [r1, #16]
	ldr	lr, [sp, #376]
	str	r3, [sp, #52]                   @ 4-byte Spill
	mov	r3, #0
	str	r3, [sp, #128]
	str	r3, [sp, #124]
	sub	r3, r0, #8
	cmn	r3, #7
	bhs	.LBB3_15
@ %bb.1:
	cmp	r0, #0
	mov	r0, #0
	mov	r11, r4
	str	r0, [sp, #96]                   @ 4-byte Spill
	beq	.LBB3_88
@ %bb.2:
	cmp	r4, #0
	beq	.LBB3_21
.LBB3_3:
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	mov	r10, r6
	mov	r7, #0
	add	r1, r0, r6
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	mov	r6, #0
	add	r3, r0, r11
	b	.LBB3_5
.LBB3_4:                                @   in Loop: Header=BB3_5 Depth=1
	ldr	r0, [r9, #12]
	add	r6, r6, #1
	cmp	r6, r0
	bhs	.LBB3_22
.LBB3_5:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_14 Depth 2
                                        @     Child Loop BB3_9 Depth 2
                                        @     Child Loop BB3_12 Depth 2
	ldr	r5, [r9, #16]
	ldr	r0, [r9]
	mla	r4, r5, r6, r0
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	cmp	r6, r0
	blo	.LBB3_13
@ %bb.6:                                @   in Loop: Header=BB3_5 Depth=1
	cmp	r6, r3
	bhs	.LBB3_13
@ %bb.7:                                @   in Loop: Header=BB3_5 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB3_10
@ %bb.8:                                @   in Loop: Header=BB3_5 Depth=1
	ldr	r5, [sp, #96]                   @ 4-byte Reload
	mov	r0, r4
.LBB3_9:                                @   Parent Loop BB3_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r0], #1
	subs	r5, r5, #1
	bne	.LBB3_9
.LBB3_10:                               @   in Loop: Header=BB3_5 Depth=1
	ldr	r0, [r9, #8]
	subs	r5, r0, r1
	beq	.LBB3_4
@ %bb.11:                               @   in Loop: Header=BB3_5 Depth=1
	sub	r5, r1, r0
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	add	r0, r4, r0
	add	r0, r0, r10
.LBB3_12:                               @   Parent Loop BB3_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r0], #1
	adds	r5, r5, #1
	blo	.LBB3_12
	b	.LBB3_4
.LBB3_13:                               @   in Loop: Header=BB3_5 Depth=1
	ldr	r5, [r9, #8]
	cmp	r5, #0
	beq	.LBB3_4
.LBB3_14:                               @   Parent Loop BB3_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r4], #1
	subs	r5, r5, #1
	bne	.LBB3_14
	b	.LBB3_4
.LBB3_15:
	movw	r7, :lower16:(active_rect.AR-(.LPC3_0+8))
	movt	r7, :upper16:(active_rect.AR-(.LPC3_0+8))
.LPC3_0:
	add	r7, pc, r7
	ldrb	r0, [r7, r0, lsl #1]!
	ldrb	r7, [r7, #1]
	mul	r3, r4, r0
	mul	r5, r6, r7
	cmp	r5, r3
	bls	.LBB3_18
@ %bb.16:
	add	r0, r7, r3, lsl #1
	lsl	r3, r7, #1
	udiv	r0, r0, r3
	bic	r7, r0, #1
	mov	r0, #0
	cmp	r6, r7
	str	r0, [sp, #92]                   @ 4-byte Spill
	bls	.LBB3_89
@ %bb.17:
	sub	r0, r6, r7
	add	r3, sp, #128
	mov	r6, r7
	mov	r11, r4
	b	.LBB3_20
.LBB3_18:
	add	r3, r0, r5, lsl #1
	lsl	r0, r0, #1
	udiv	r0, r3, r0
	mov	r7, r6
	bic	r11, r0, #1
	mov	r0, #0
	cmp	r4, r11
	str	r0, [sp, #92]                   @ 4-byte Spill
	bls	.LBB3_90
@ %bb.19:
	sub	r0, r4, r11
	add	r3, sp, #124
	mov	r6, r7
.LBB3_20:
	mvn	r7, #1
	and	r0, r7, r0, lsr #1
	str	r0, [r3]
	ldr	r0, [sp, #124]
	str	r0, [sp, #92]                   @ 4-byte Spill
	ldr	r0, [sp, #128]
	str	r0, [sp, #96]                   @ 4-byte Spill
	cmp	r4, #0
	bne	.LBB3_3
.LBB3_21:
	mov	r10, r6
	mov	r0, #0
.LBB3_22:
	ldr	r1, [r9, #20]
	subs	r1, r1, #1
	movwne	r1, #1
	lsrs	r1, r0, r1
	beq	.LBB3_35
@ %bb.23:
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	mov	r6, #0
	mov	r5, #128
	add	r8, r0, r10
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	add	lr, r0, r11
	b	.LBB3_25
.LBB3_24:                               @   in Loop: Header=BB3_25 Depth=1
	add	r6, r6, #1
	cmp	r6, r1
	beq	.LBB3_34
.LBB3_25:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_30 Depth 2
                                        @     Child Loop BB3_33 Depth 2
                                        @     Child Loop BB3_27 Depth 2
	ldr	r4, [r9, #16]
	ldr	r0, [r9, #4]
	ldr	r3, [r9, #20]
	mla	r7, r4, r6, r0
	subs	r0, r3, #1
	ldr	r3, [sp, #92]                   @ 4-byte Reload
	movwne	r0, #1
	cmp	r3, r6, lsl r0
	lslls	r0, r6, r0
	cmpls	r0, lr
	blo	.LBB3_28
@ %bb.26:                               @   in Loop: Header=BB3_25 Depth=1
	ldr	r4, [r9, #8]
	cmp	r4, #0
	beq	.LBB3_24
.LBB3_27:                               @   Parent Loop BB3_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r5, [r7], #1
	subs	r4, r4, #1
	bne	.LBB3_27
	b	.LBB3_24
.LBB3_28:                               @   in Loop: Header=BB3_25 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB3_31
@ %bb.29:                               @   in Loop: Header=BB3_25 Depth=1
	ldr	r4, [sp, #96]                   @ 4-byte Reload
	mov	r0, r7
.LBB3_30:                               @   Parent Loop BB3_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r5, [r0], #1
	subs	r4, r4, #1
	bne	.LBB3_30
.LBB3_31:                               @   in Loop: Header=BB3_25 Depth=1
	ldr	r0, [r9, #8]
	subs	r3, r0, r8
	beq	.LBB3_24
@ %bb.32:                               @   in Loop: Header=BB3_25 Depth=1
	sub	r4, r8, r0
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	add	r0, r7, r0
	add	r0, r0, r10
.LBB3_33:                               @   Parent Loop BB3_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r5, [r0], #1
	adds	r4, r4, #1
	blo	.LBB3_33
	b	.LBB3_24
.LBB3_34:
	ldr	lr, [sp, #376]
.LBB3_35:
	mov	r6, r10
.LBB3_36:
	cmp	lr, #0
	str	r9, [sp, #112]                  @ 4-byte Spill
	ldrne	r7, [r12, #8]
	str	r6, [sp, #100]                  @ 4-byte Spill
	cmpne	r7, #0
	str	r11, [sp, #68]                  @ 4-byte Spill
	beq	.LBB3_165
@ %bb.37:
	sub	r3, r7, #1
	add	r8, r11, #1
	add	r10, r6, #1
	sub	lr, r11, #1
	sub	r1, r6, #1
	str	r3, [sp, #32]                   @ 4-byte Spill
	mvn	r0, #1
	mov	r9, #2
	mov	r3, #4
	mov	r5, #5
	mvn	r4, #0
	mov	r7, r6
	str	r12, [sp, #20]                  @ 4-byte Spill
	str	r0, [sp, #84]                   @ 4-byte Spill
	str	r11, [sp, #80]                  @ 4-byte Spill
	b	.LBB3_39
.LBB3_38:                               @   in Loop: Header=BB3_39 Depth=1
	ldr	r7, [sp, #72]                   @ 4-byte Reload
	add	r9, r9, #1
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	sub	r4, r4, #1
	add	r8, r8, #1
	add	r10, r10, #1
	add	r5, r5, #2
	add	r3, r3, #2
	sub	r0, r0, #1
	cmp	r9, #65
	str	r0, [sp, #84]                   @ 4-byte Spill
	beq	.LBB3_164
.LBB3_39:                               @ =>This Inner Loop Header: Depth=1
	ldr	r12, [sp, #80]                  @ 4-byte Reload
	add	r0, lr, r9
	str	r0, [sp, #88]                   @ 4-byte Spill
	udiv	r0, r0, r9
	add	r12, r12, #1
	add	r7, r7, #1
	cmp	r0, #2048
	str	r12, [sp, #80]                  @ 4-byte Spill
	str	r7, [sp, #72]                   @ 4-byte Spill
	str	r0, [sp, #76]                   @ 4-byte Spill
	bhi	.LBB3_38
@ %bb.40:                               @   in Loop: Header=BB3_39 Depth=1
	add	r7, r1, r9
	str	r7, [sp, #116]                  @ 4-byte Spill
	udiv	r7, r7, r9
	cmp	r7, #1024
	bhi	.LBB3_38
@ %bb.41:                               @   in Loop: Header=BB3_39 Depth=1
	str	r7, [sp, #108]                  @ 4-byte Spill
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	mul	r7, r0, r7
	cmp	r7, #94208
	bhi	.LBB3_38
@ %bb.42:
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	stmib	sp, {r3, r4}                    @ 8-byte Folded Spill
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	ldr	r0, [r1, #48]
	ldr	r1, [r1, #52]
	add	r0, r0, r3, lsl #8
	str	r0, [sp, #12]                   @ 4-byte Spill
	add	r0, r1, #94208
	str	r0, [sp, #120]                  @ 4-byte Spill
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	str	r10, [sp, #28]                  @ 4-byte Spill
	cmp	r9, r0
	str	r8, [sp, #16]                   @ 4-byte Spill
	str	r5, [sp, #24]                   @ 4-byte Spill
	str	r1, [sp, #56]                   @ 4-byte Spill
	bls	.LBB3_91
.LBB3_43:
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	movw	r1, #2304
	movt	r1, #1
	mov	r8, #1
	add	r0, r0, r1
	str	r0, [sp, #64]                   @ 4-byte Spill
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	mov	r7, #256
	ldr	r1, [sp, #100]                  @ 4-byte Reload
	add	r0, r0, #96256
	str	r0, [sp, #104]                  @ 4-byte Spill
	cmp	r1, r11
	mov	r0, r11
	movhi	r0, r1
	movw	r1, :lower16:(hdf.SIG-(.LPC3_1+8))
	movt	r1, :upper16:(hdf.SIG-(.LPC3_1+8))
	ldr	r3, [sp, #32]                   @ 4-byte Reload
.LPC3_1:
	add	r1, pc, r1
	ldrb	r1, [r1, r3]
	mov	r3, #2
	mul	r0, r0, r1
	movw	r1, #10000
	mul	r1, r9, r1
	lsl	r0, r0, #4
	udiv	r0, r0, r1
	mvn	r1, #0
	mul	r0, r0, r0
.LBB3_44:                               @ =>This Inner Loop Header: Depth=1
	mul	r6, r7, r3
	subs	r6, r6, r0
	mlsls	r6, r7, r3, r0
	add	r7, r7, #256
	cmp	r6, r1
	sublo	r8, r3, #1
	add	r3, r3, #1
	movlo	r1, r6
	cmp	r3, #66
	bne	.LBB3_44
@ %bb.45:
	mov	r0, #1
	mov	r1, #1
	str	r0, [sp, #84]                   @ 4-byte Spill
	orr	r11, r1, r8, lsl #1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	cmp	r9, r0
	bls	.LBB3_109
.LBB3_46:
	ldr	r6, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	r9, r0
	bls	.LBB3_118
.LBB3_47:
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	lsl	r5, r9, #1
	sub	r0, r7, #1
	str	r0, [sp, #48]                   @ 4-byte Spill
	sub	r0, r6, #1
	str	r0, [sp, #60]                   @ 4-byte Spill
	movw	r0, :lower16:(hdf.S256-(.LPC3_2+8))
	movt	r0, :upper16:(hdf.S256-(.LPC3_2+8))
	ldr	r1, [sp, #32]                   @ 4-byte Reload
.LPC3_2:
	add	r0, pc, r0
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	ldr	r6, [sp, #4]                    @ 4-byte Reload
	ldrb	r11, [r0, r1]
	mov	r0, #0
	mov	r1, #0
.LBB3_48:                               @ =>This Inner Loop Header: Depth=1
	udiv	r3, r0, r5
	add	r0, r0, #256
	strb	r3, [r10, r1]
	add	r1, r1, #1
	cmp	r6, r1
	bne	.LBB3_48
@ %bb.49:
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	cmp	r0, #0
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	beq	.LBB3_163
@ %bb.50:
	udiv	r0, r0, r9
	ldr	r3, [sp, #48]                   @ 4-byte Reload
	str	r0, [sp, #40]                   @ 4-byte Spill
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	str	r5, [sp, #80]                   @ 4-byte Spill
	add	r0, r0, r3, lsl #1
	str	r0, [sp, #4]                    @ 4-byte Spill
	udiv	r0, r1, r9
	mov	r1, #0
	sub	r0, r0, #1
	str	r0, [sp, #36]                   @ 4-byte Spill
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	add	r0, r0, #96256
	str	r0, [sp, #16]                   @ 4-byte Spill
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	str	r0, [sp, #88]                   @ 4-byte Spill
	b	.LBB3_52
.LBB3_51:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	add	r0, r0, #1
	ldr	r5, [sp, #80]                   @ 4-byte Reload
	str	r0, [sp, #88]                   @ 4-byte Spill
	add	r1, r1, #1
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	cmp	r1, r0
	beq	.LBB3_164
.LBB3_52:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_57 Depth 2
                                        @     Child Loop BB3_61 Depth 2
                                        @     Child Loop BB3_66 Depth 2
                                        @       Child Loop BB3_69 Depth 3
                                        @       Child Loop BB3_73 Depth 3
                                        @     Child Loop BB3_81 Depth 2
                                        @     Child Loop BB3_87 Depth 2
                                        @     Child Loop BB3_85 Depth 2
	rsb	r0, r9, r1, lsl #1
	mov	lr, #0
	mov	r4, #0
	cmn	r0, #-2147483646
	bhi	.LBB3_54
@ %bb.53:                               @   in Loop: Header=BB3_52 Depth=1
	add	r0, r0, #1
	udiv	r4, r0, r5
	mls	r0, r4, r5, r0
	ldrb	lr, [r10, r0]
.LBB3_54:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	str	r1, [sp, #84]                   @ 4-byte Spill
	cmp	r4, r0
	mov	r0, #0
	movhs	lr, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	lr, #0
	mov	r8, lr
	movne	r8, r7
	cmp	r9, r0
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	add	r12, r1, r0
	bls	.LBB3_56
@ %bb.55:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	ldr	r0, [r1]
	ldr	r1, [r1, #16]
	mla	r0, r1, r12, r0
	b	.LBB3_83
.LBB3_56:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	cmp	r1, #1
	ldr	r7, [sp, #120]                  @ 4-byte Reload
	mov	r5, r1
	movls	r5, #1
	cmp	r4, r0
	movhs	r4, r0
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	mla	r3, r1, r4, r0
	rsb	r1, lr, #256
	mov	r4, #0
.LBB3_57:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r3, r8]
	subs	r5, r5, #1
	ldrb	r0, [r3]
	add	r3, r3, #1
	smulbb	r6, lr, r6
	smlabb	r0, r1, r0, r6
	strh	r0, [r7], #2
	orr	r4, r0, r4
	bne	.LBB3_57
@ %bb.58:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	cmp	r4, #0
	ldr	r0, [r1]
	ldr	r1, [r1, #16]
	beq	.LBB3_82
@ %bb.59:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	ldr	r4, [sp, #64]                   @ 4-byte Reload
	cmp	r6, #0
	str	r1, [sp, #44]                   @ 4-byte Spill
	beq	.LBB3_51
@ %bb.60:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	mov	lr, r7
	mov	r12, #0
	add	r3, r0, r1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	str	r3, [sp, #12]                   @ 4-byte Spill
	mla	r8, r1, r0, r3
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	mov	r3, #2
.LBB3_61:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	r5, [sp, #120]                  @ 4-byte Reload
	mov	r7, #128
	ldrb	r1, [r8, r12]
	add	r0, r0, #2
	ldrb	r5, [r5, #1]
	eor	r6, r1, #255
	smulbb	r5, r5, r11
	lsr	r5, r5, #8
	smlabb	r6, r5, r6, r7
	add	r6, r4, r6, lsr #8
	ldrb	r1, [r6, r1]
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	strb	r1, [r8, r12]
	add	r12, r12, #1
	cmp	r12, r6
	bhs	.LBB3_63
@ %bb.62:                               @   in Loop: Header=BB3_61 Depth=2
	add	r1, r3, #2
	cmp	r3, r9
	mov	r3, r1
	blo	.LBB3_61
.LBB3_63:                               @   in Loop: Header=BB3_52 Depth=1
	mov	r7, lr
	cmp	r12, r6
	bhs	.LBB3_51
@ %bb.64:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r3, [sp, #80]                   @ 4-byte Reload
	ldr	r1, [sp, #48]                   @ 4-byte Reload
	udiv	r5, r0, r3
	cmp	r5, r1
	bhs	.LBB3_79
@ %bb.65:                               @   in Loop: Header=BB3_52 Depth=1
	mls	r1, r5, r3, r0
.LBB3_66:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB3_69 Depth 3
                                        @       Child Loop BB3_73 Depth 3
	sub	r0, r3, r1
	ldr	r3, [sp, #120]                  @ 4-byte Reload
	add	r4, r0, #1
	str	r1, [sp, #76]                   @ 4-byte Spill
	add	r0, r3, r5, lsl #1
	add	r5, r5, #1
	add	r1, r12, r4, lsr #1
	str	r4, [sp, #72]                   @ 4-byte Spill
	add	r3, r3, r5, lsl #1
	ldrh	r0, [r0]
	cmp	r1, r6
	ldrh	lr, [r3]
	movhs	r1, r6
	orrs	r3, lr, r0
	beq	.LBB3_71
@ %bb.67:                               @   in Loop: Header=BB3_66 Depth=2
	cmp	r12, r1
	bhs	.LBB3_75
@ %bb.68:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	ldr	r3, [sp, #76]                   @ 4-byte Reload
	ldr	r10, [sp, #64]                  @ 4-byte Reload
	sub	r1, r1, r3
	str	r5, [sp, #32]                   @ 4-byte Spill
	add	r5, r8, r12
	add	r1, r12, r1, lsr #1
	cmp	r6, r1
	movlo	r1, r6
	sub	r4, r12, r1
	str	r1, [sp, #28]                   @ 4-byte Spill
	mov	r12, #128
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	add	r3, r1, r3
.LBB3_69:                               @   Parent Loop BB3_52 Depth=1
                                        @     Parent Loop BB3_66 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r1, [r3], #2
	adds	r4, r4, #1
	mul	r6, r1, lr
	rsb	r1, r1, #256
	mla	r1, r1, r0, r6
	ldrb	r6, [r5]
	eor	r7, r6, #255
	lsr	r1, r1, #16
	smulbb	r1, r1, r11
	lsr	r1, r1, #8
	smlabb	r1, r1, r7, r12
	add	r1, r10, r1, lsr #8
	ldrb	r1, [r1, r6]
	strb	r1, [r5], #1
	blo	.LBB3_69
@ %bb.70:                               @   in Loop: Header=BB3_66 Depth=2
	mov	r4, r10
	ldr	r12, [sp, #28]                  @ 4-byte Reload
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	ldr	r5, [sp, #32]                   @ 4-byte Reload
	b	.LBB3_76
.LBB3_71:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	r4, [sp, #64]                   @ 4-byte Reload
	cmp	r12, r1
	bhs	.LBB3_76
@ %bb.72:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	add	r3, r8, r12
	ldr	lr, [sp, #76]                   @ 4-byte Reload
	sub	r0, r0, lr
	add	r0, r12, r0, lsr #1
	cmp	r6, r0
	movlo	r0, r6
	sub	r1, r12, r0
.LBB3_73:                               @   Parent Loop BB3_52 Depth=1
                                        @     Parent Loop BB3_66 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r6, [r3]
	adds	r1, r1, #1
	ldrb	r6, [r4, r6]
	strb	r6, [r3], #1
	blo	.LBB3_73
@ %bb.74:                               @   in Loop: Header=BB3_66 Depth=2
	mov	r12, r0
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	b	.LBB3_77
.LBB3_75:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	r4, [sp, #64]                   @ 4-byte Reload
.LBB3_76:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	lr, [sp, #76]                   @ 4-byte Reload
.LBB3_77:                               @   in Loop: Header=BB3_66 Depth=2
	cmp	r12, r6
	bhs	.LBB3_51
@ %bb.78:                               @   in Loop: Header=BB3_66 Depth=2
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	ldr	r3, [sp, #80]                   @ 4-byte Reload
	bic	r1, r1, #1
	sub	r0, lr, r3
	add	r1, r0, r1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	cmp	r5, r0
	blo	.LBB3_66
.LBB3_79:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r0, [sp, #4]                    @ 4-byte Reload
	ldrb	r0, [r0, #1]
	smulbb	r0, r0, r11
	lsrs	r0, r0, #8
	beq	.LBB3_86
@ %bb.80:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	ldr	r3, [sp, #44]                   @ 4-byte Reload
	mla	r1, r3, r1, r12
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	add	r1, r3, r1
	sub	r3, r6, r12
.LBB3_81:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r1]
	mov	r5, #128
	subs	r3, r3, #1
	eor	r6, r7, #255
	smlabb	r6, r6, r0, r5
	add	r6, r4, r6, lsr #8
	ldrb	r7, [r6, r7]
	strb	r7, [r1], #1
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	bne	.LBB3_81
	b	.LBB3_51
.LBB3_82:                               @   in Loop: Header=BB3_52 Depth=1
	mla	r0, r1, r12, r0
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldr	r7, [sp, #108]                  @ 4-byte Reload
.LBB3_83:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	cmp	r6, #0
	beq	.LBB3_51
@ %bb.84:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	add	r0, r0, r1
	mov	r1, r6
.LBB3_85:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r0]
	subs	r1, r1, #1
	ldrb	r3, [r5, r3]
	strb	r3, [r0], #1
	bne	.LBB3_85
	b	.LBB3_51
.LBB3_86:                               @   in Loop: Header=BB3_52 Depth=1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	mla	r0, r1, r0, r12
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	add	r0, r1, r0
	sub	r1, r6, r12
.LBB3_87:                               @   Parent Loop BB3_52 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r0]
	subs	r1, r1, #1
	ldrb	r3, [r4, r3]
	strb	r3, [r0], #1
	bne	.LBB3_87
	b	.LBB3_51
.LBB3_88:
	str	r0, [sp, #96]                   @ 4-byte Spill
	mov	r11, r4
	b	.LBB3_36
.LBB3_89:
	str	r0, [sp, #96]                   @ 4-byte Spill
	mov	r11, r4
	cmp	r4, #0
	bne	.LBB3_3
	b	.LBB3_21
.LBB3_90:
	str	r0, [sp, #96]                   @ 4-byte Spill
	mov	r11, r4
	mov	r6, r7
	cmp	r4, #0
	bne	.LBB3_3
	b	.LBB3_21
.LBB3_91:
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	mov	r3, #0
	mov	r5, #0
	add	r0, r0, #1536
	add	r7, r0, #65536
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	udiv	r1, r0, r9
	mov	r0, #1
	cmp	r1, #1
	movls	r1, r0
	str	r1, [sp, #36]                   @ 4-byte Spill
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	udiv	r8, r1, r9
	cmp	r8, #1
	movls	r8, r0
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	udiv	r0, r0, r9
	str	r0, [sp, #48]                   @ 4-byte Spill
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	str	r0, [sp, #64]                   @ 4-byte Spill
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	str	r0, [sp, #60]                   @ 4-byte Spill
	b	.LBB3_93
.LBB3_92:                               @   in Loop: Header=BB3_93 Depth=1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r3, #0
	ldr	r1, [sp, #64]                   @ 4-byte Reload
	ldr	r5, [sp, #44]                   @ 4-byte Reload
	add	r1, r1, r0
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	ldr	r11, [sp, #68]                  @ 4-byte Reload
	add	r5, r5, #1
	add	r0, r0, r9
	str	r0, [sp, #60]                   @ 4-byte Spill
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	str	r1, [sp, #64]                   @ 4-byte Spill
	cmp	r5, r0
	beq	.LBB3_43
.LBB3_93:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_95 Depth 2
                                        @     Child Loop BB3_99 Depth 2
                                        @       Child Loop BB3_102 Depth 3
                                        @         Child Loop BB3_104 Depth 4
                                        @     Child Loop BB3_108 Depth 2
	mla	r0, r5, r9, r9
	cmp	r0, r11
	movhs	r0, r11
	str	r0, [sp, #104]                  @ 4-byte Spill
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	r9, r0
	bhi	.LBB3_96
@ %bb.94:                               @   in Loop: Header=BB3_93 Depth=1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r1, #1
	ldr	r6, [sp, #120]                  @ 4-byte Reload
	cmp	r0, #1
	movhi	r1, r0
.LBB3_95:                               @   Parent Loop BB3_93 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strh	r3, [r6], #2
	subs	r1, r1, #1
	bne	.LBB3_95
.LBB3_96:                               @   in Loop: Header=BB3_93 Depth=1
	mul	r1, r5, r9
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	str	r5, [sp, #44]                   @ 4-byte Spill
	str	r1, [sp, #40]                   @ 4-byte Spill
	cmp	r0, r1
	ldr	r0, [sp, #100]                  @ 4-byte Reload
	bls	.LBB3_106
@ %bb.97:                               @   in Loop: Header=BB3_93 Depth=1
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	ldr	r10, [sp, #40]                  @ 4-byte Reload
	ldr	r6, [r0, #16]
	ldr	r1, [r0]
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	lsl	r3, r6, #1
	add	r1, r1, r0
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	mla	r12, r6, r0, r1
	ldr	r0, [sp, #100]                  @ 4-byte Reload
	b	.LBB3_99
.LBB3_98:                               @   in Loop: Header=BB3_99 Depth=2
	add	r12, r12, r3
	add	r10, r10, #2
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	cmp	r10, r1
	bhs	.LBB3_106
.LBB3_99:                               @   Parent Loop BB3_93 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB3_102 Depth 3
                                        @         Child Loop BB3_104 Depth 4
	ldr	r1, [sp, #116]                  @ 4-byte Reload
	cmp	r9, r1
	bhi	.LBB3_98
@ %bb.100:                              @   in Loop: Header=BB3_99 Depth=2
	mov	r11, #0
	mov	lr, r12
	b	.LBB3_102
.LBB3_101:                              @   in Loop: Header=BB3_102 Depth=3
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	add	lr, lr, r9
	add	r1, r1, r11, lsl #1
	add	r11, r11, #1
	cmp	r11, r8
	ldrh	r5, [r1]
	add	r4, r5, r4
	strh	r4, [r1]
	beq	.LBB3_98
.LBB3_102:                              @   Parent Loop BB3_93 Depth=1
                                        @     Parent Loop BB3_99 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB3_104 Depth 4
	mla	r1, r11, r9, r9
	mov	r4, #0
	mul	r5, r11, r9
	cmp	r1, r0
	movhs	r1, r0
	cmp	r5, r1
	bhs	.LBB3_101
@ %bb.103:                              @   in Loop: Header=BB3_102 Depth=3
	mov	r6, lr
.LBB3_104:                              @   Parent Loop BB3_93 Depth=1
                                        @     Parent Loop BB3_99 Depth=2
                                        @       Parent Loop BB3_102 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r0, [r6], #2
	add	r5, r5, #2
	cmp	r5, r1
	ldrb	r0, [r7, r0]
	add	r4, r4, r0
	blo	.LBB3_104
@ %bb.105:                              @   in Loop: Header=BB3_102 Depth=3
	ldr	r0, [sp, #100]                  @ 4-byte Reload
	b	.LBB3_101
.LBB3_106:                              @   in Loop: Header=BB3_93 Depth=1
	ldr	r11, [sp, #84]                  @ 4-byte Reload
	ldr	r1, [sp, #116]                  @ 4-byte Reload
	cmp	r9, r1
	bhi	.LBB3_92
@ %bb.107:                              @   in Loop: Header=BB3_93 Depth=1
	mov	r10, r0
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	mov	r5, #1
	ldr	r4, [sp, #64]                   @ 4-byte Reload
	mov	r6, r9
	sub	r0, r0, r1
	mov	r1, #1
	add	r0, r0, #1
	lsr	r12, r0, #1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	cmp	r0, #1
	movhi	r5, r0
	ldr	r0, [sp, #120]                  @ 4-byte Reload
.LBB3_108:                              @   Parent Loop BB3_93 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	cmp	r10, r6
	add	lr, r6, r9
	movlo	r6, r10
	ldrh	r3, [r0], #2
	add	r6, r6, r1
	add	r1, r1, r11
	subs	r5, r5, #1
	lsr	r6, r6, #1
	mul	r6, r6, r12
	add	r3, r3, r6, lsr #1
	udiv	r3, r3, r6
	mov	r6, lr
	strb	r3, [r4], #1
	bne	.LBB3_108
	b	.LBB3_92
.LBB3_109:
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	mov	r7, #96256
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	mov	r6, #0
	udiv	r0, r0, r9
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	cmp	r0, #1
	movhi	r1, r0
	add	r0, r3, r8
	add	r0, r0, #1
	str	r1, [sp, #84]                   @ 4-byte Spill
	add	lr, r0, #96256
	sub	r0, r3, r8
	add	r5, r0, #96256
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r1, #0
	udiv	r10, r0, r9
	sub	r0, r10, #1
	str	r0, [sp, #60]                   @ 4-byte Spill
	mov	r0, r3
	b	.LBB3_111
.LBB3_110:                              @   in Loop: Header=BB3_111 Depth=1
	ldr	r6, [sp, #80]                   @ 4-byte Reload
	add	r0, r0, r10
	add	r1, r1, r10
	ldr	r3, [sp, #84]                   @ 4-byte Reload
	add	r6, r6, #1
	cmp	r6, r3
	beq	.LBB3_127
.LBB3_111:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_113 Depth 2
                                        @     Child Loop BB3_115 Depth 2
                                        @     Child Loop BB3_117 Depth 2
	ldr	r3, [sp, #116]                  @ 4-byte Reload
	str	r6, [sp, #80]                   @ 4-byte Spill
	cmp	r9, r3
	bhi	.LBB3_110
@ %bb.112:                              @   in Loop: Header=BB3_111 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	mov	r6, r10
.LBB3_113:                              @   Parent Loop BB3_111 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r3, r1]
	subs	r6, r6, #1
	strb	r4, [r3, r7]
	add	r3, r3, #1
	bne	.LBB3_113
@ %bb.114:                              @   in Loop: Header=BB3_111 Depth=1
	ldr	r3, [sp, #60]                   @ 4-byte Reload
	mov	r12, #0
	ldr	r4, [sp, #104]                  @ 4-byte Reload
	cmp	r8, r3
	movlo	r3, r8
	mvn	r3, r3
.LBB3_115:                              @   Parent Loop BB3_111 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r4], #1
	adds	r3, r3, #1
	add	r12, r12, r6
	blo	.LBB3_115
@ %bb.116:                              @   in Loop: Header=BB3_111 Depth=1
	mov	r3, #0
.LBB3_117:                              @   Parent Loop BB3_111 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r12, r8
	ldr	r6, [sp, #108]                  @ 4-byte Reload
	udiv	r4, r4, r11
	strb	r4, [r0, r3]
	add	r4, r8, r3
	add	r4, r4, #1
	cmp	r4, r6
	ldrblo	r4, [lr, r3]
	addlo	r12, r12, r4
	cmp	r3, r8
	ldrbhs	r4, [r5, r3]
	add	r3, r3, #1
	subhs	r12, r12, r4
	cmp	r10, r3
	bne	.LBB3_117
	b	.LBB3_110
.LBB3_118:
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	add	r5, r8, #1
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	udiv	r0, r0, r9
	str	r1, [sp, #80]                   @ 4-byte Spill
	cmp	r0, #1
	movls	r0, #1
	str	r0, [sp, #84]                   @ 4-byte Spill
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	udiv	r3, r0, r9
	add	r0, r1, r8
	add	r0, r0, #1
	add	r12, r0, #96256
	sub	r0, r1, r8
	add	lr, r0, #96256
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	udiv	r0, r0, r9
	sub	r4, r0, #1
	str	r4, [sp, #60]                   @ 4-byte Spill
	mov	r4, #0
	b	.LBB3_120
.LBB3_119:                              @   in Loop: Header=BB3_120 Depth=1
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #80]                   @ 4-byte Spill
	add	r4, r4, #1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	cmp	r4, r1
	beq	.LBB3_136
.LBB3_120:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_122 Depth 2
                                        @     Child Loop BB3_124 Depth 2
                                        @     Child Loop BB3_126 Depth 2
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	str	r4, [sp, #72]                   @ 4-byte Spill
	cmp	r9, r1
	bhi	.LBB3_119
@ %bb.121:                              @   in Loop: Header=BB3_120 Depth=1
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	mov	r6, r0
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	mov	r4, r10
.LBB3_122:                              @   Parent Loop BB3_120 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r1], r3
	subs	r6, r6, #1
	strb	r7, [r4], #1
	bne	.LBB3_122
@ %bb.123:                              @   in Loop: Header=BB3_120 Depth=1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	mov	r7, #0
	mov	r4, r10
	cmp	r8, r1
	movlo	r1, r8
	mvn	r1, r1
.LBB3_124:                              @   Parent Loop BB3_120 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r4], #1
	adds	r1, r1, #1
	add	r7, r7, r6
	blo	.LBB3_124
@ %bb.125:                              @   in Loop: Header=BB3_120 Depth=1
	ldr	r10, [sp, #80]                  @ 4-byte Reload
	mov	r1, #0
	ldr	r6, [sp, #76]                   @ 4-byte Reload
.LBB3_126:                              @   Parent Loop BB3_120 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r7, r8
	udiv	r4, r4, r11
	strb	r4, [r10]
	add	r4, r5, r1
	cmp	r4, r6
	add	r10, r10, r3
	ldrblo	r4, [r12, r1]
	addlo	r7, r7, r4
	cmp	r1, r8
	ldrbhs	r4, [lr, r1]
	add	r1, r1, #1
	subhs	r7, r7, r4
	cmp	r0, r1
	bne	.LBB3_126
	b	.LBB3_119
.LBB3_127:
	ldr	r12, [sp, #56]                  @ 4-byte Reload
	mov	r1, #0
	mov	r6, #96256
	mov	r3, #0
	b	.LBB3_129
.LBB3_128:                              @   in Loop: Header=BB3_129 Depth=1
	ldr	r3, [sp, #80]                   @ 4-byte Reload
	add	r12, r12, r10
	add	r1, r1, r10
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	add	r3, r3, #1
	cmp	r3, r0
	beq	.LBB3_145
.LBB3_129:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_131 Depth 2
                                        @     Child Loop BB3_133 Depth 2
                                        @     Child Loop BB3_135 Depth 2
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	str	r3, [sp, #80]                   @ 4-byte Spill
	cmp	r9, r0
	bhi	.LBB3_128
@ %bb.130:                              @   in Loop: Header=BB3_129 Depth=1
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	mov	r3, r10
.LBB3_131:                              @   Parent Loop BB3_129 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r0, r1]
	subs	r3, r3, #1
	strb	r4, [r0, r6]
	add	r0, r0, #1
	bne	.LBB3_131
@ %bb.132:                              @   in Loop: Header=BB3_129 Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	ldr	r4, [sp, #104]                  @ 4-byte Reload
	cmp	r8, r0
	movlo	r0, r8
	mvn	r3, r0
	mov	r0, #0
.LBB3_133:                              @   Parent Loop BB3_129 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r4], #1
	adds	r3, r3, #1
	add	r0, r0, r7
	blo	.LBB3_133
@ %bb.134:                              @   in Loop: Header=BB3_129 Depth=1
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	mov	r3, #0
.LBB3_135:                              @   Parent Loop BB3_129 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r0, r8
	udiv	r4, r4, r11
	strb	r4, [r12, r3]
	add	r4, r8, r3
	add	r4, r4, #1
	cmp	r4, r7
	ldrblo	r4, [lr, r3]
	addlo	r0, r0, r4
	cmp	r3, r8
	ldrbhs	r4, [r5, r3]
	add	r3, r3, #1
	subhs	r0, r0, r4
	cmp	r10, r3
	bne	.LBB3_135
	b	.LBB3_128
.LBB3_136:
	mov	r4, #0
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	str	r1, [sp, #80]                   @ 4-byte Spill
	b	.LBB3_138
.LBB3_137:                              @   in Loop: Header=BB3_138 Depth=1
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #80]                   @ 4-byte Spill
	add	r4, r4, #1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	cmp	r4, r1
	beq	.LBB3_154
.LBB3_138:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_140 Depth 2
                                        @     Child Loop BB3_142 Depth 2
                                        @     Child Loop BB3_144 Depth 2
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	str	r4, [sp, #72]                   @ 4-byte Spill
	cmp	r9, r1
	bhi	.LBB3_137
@ %bb.139:                              @   in Loop: Header=BB3_138 Depth=1
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	mov	r6, r0
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	mov	r4, r10
.LBB3_140:                              @   Parent Loop BB3_138 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r1], r3
	subs	r6, r6, #1
	strb	r7, [r4], #1
	bne	.LBB3_140
@ %bb.141:                              @   in Loop: Header=BB3_138 Depth=1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	mov	r7, #0
	mov	r4, r10
	cmp	r8, r1
	movlo	r1, r8
	mvn	r1, r1
.LBB3_142:                              @   Parent Loop BB3_138 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r4], #1
	adds	r1, r1, #1
	add	r7, r7, r6
	blo	.LBB3_142
@ %bb.143:                              @   in Loop: Header=BB3_138 Depth=1
	ldr	r10, [sp, #80]                  @ 4-byte Reload
	mov	r1, #0
	ldr	r6, [sp, #76]                   @ 4-byte Reload
.LBB3_144:                              @   Parent Loop BB3_138 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r7, r8
	udiv	r4, r4, r11
	strb	r4, [r10]
	add	r4, r5, r1
	cmp	r4, r6
	add	r10, r10, r3
	ldrblo	r4, [r12, r1]
	addlo	r7, r7, r4
	cmp	r1, r8
	ldrbhs	r4, [lr, r1]
	add	r1, r1, #1
	subhs	r7, r7, r4
	cmp	r0, r1
	bne	.LBB3_144
	b	.LBB3_137
.LBB3_145:
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	mov	r1, #0
	mov	r6, #96256
	mov	r7, #0
	b	.LBB3_147
.LBB3_146:                              @   in Loop: Header=BB3_147 Depth=1
	ldr	r7, [sp, #80]                   @ 4-byte Reload
	add	r0, r0, r10
	add	r1, r1, r10
	ldr	r3, [sp, #84]                   @ 4-byte Reload
	add	r7, r7, #1
	cmp	r7, r3
	beq	.LBB3_46
.LBB3_147:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_149 Depth 2
                                        @     Child Loop BB3_151 Depth 2
                                        @     Child Loop BB3_153 Depth 2
	ldr	r3, [sp, #116]                  @ 4-byte Reload
	str	r7, [sp, #80]                   @ 4-byte Spill
	cmp	r9, r3
	bhi	.LBB3_146
@ %bb.148:                              @   in Loop: Header=BB3_147 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	mov	r7, r10
.LBB3_149:                              @   Parent Loop BB3_147 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r3, r1]
	subs	r7, r7, #1
	strb	r4, [r3, r6]
	add	r3, r3, #1
	bne	.LBB3_149
@ %bb.150:                              @   in Loop: Header=BB3_147 Depth=1
	ldr	r3, [sp, #60]                   @ 4-byte Reload
	mov	r12, #0
	ldr	r4, [sp, #104]                  @ 4-byte Reload
	cmp	r8, r3
	movlo	r3, r8
	mvn	r3, r3
.LBB3_151:                              @   Parent Loop BB3_147 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r4], #1
	adds	r3, r3, #1
	add	r12, r12, r7
	blo	.LBB3_151
@ %bb.152:                              @   in Loop: Header=BB3_147 Depth=1
	ldr	r7, [sp, #108]                  @ 4-byte Reload
	mov	r3, #0
.LBB3_153:                              @   Parent Loop BB3_147 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r12, r8
	udiv	r4, r4, r11
	strb	r4, [r0, r3]
	add	r4, r8, r3
	add	r4, r4, #1
	cmp	r4, r7
	ldrblo	r4, [lr, r3]
	addlo	r12, r12, r4
	cmp	r3, r8
	ldrbhs	r4, [r5, r3]
	add	r3, r3, #1
	subhs	r12, r12, r4
	cmp	r10, r3
	bne	.LBB3_153
	b	.LBB3_146
.LBB3_154:
	mov	r4, #0
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	str	r1, [sp, #80]                   @ 4-byte Spill
	b	.LBB3_156
.LBB3_155:                              @   in Loop: Header=BB3_156 Depth=1
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #80]                   @ 4-byte Spill
	add	r4, r4, #1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	cmp	r4, r1
	beq	.LBB3_47
.LBB3_156:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_158 Depth 2
                                        @     Child Loop BB3_160 Depth 2
                                        @     Child Loop BB3_162 Depth 2
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	str	r4, [sp, #72]                   @ 4-byte Spill
	cmp	r9, r1
	bhi	.LBB3_155
@ %bb.157:                              @   in Loop: Header=BB3_156 Depth=1
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	mov	r6, r0
	ldr	r1, [sp, #80]                   @ 4-byte Reload
	mov	r4, r10
.LBB3_158:                              @   Parent Loop BB3_156 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r1], r3
	subs	r6, r6, #1
	strb	r7, [r4], #1
	bne	.LBB3_158
@ %bb.159:                              @   in Loop: Header=BB3_156 Depth=1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	mov	r7, #0
	mov	r4, r10
	cmp	r8, r1
	movlo	r1, r8
	mvn	r1, r1
.LBB3_160:                              @   Parent Loop BB3_156 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r6, [r4], #1
	adds	r1, r1, #1
	add	r7, r7, r6
	blo	.LBB3_160
@ %bb.161:                              @   in Loop: Header=BB3_156 Depth=1
	ldr	r10, [sp, #80]                  @ 4-byte Reload
	mov	r1, #0
	ldr	r6, [sp, #76]                   @ 4-byte Reload
.LBB3_162:                              @   Parent Loop BB3_156 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r7, r8
	udiv	r4, r4, r11
	strb	r4, [r10]
	add	r4, r5, r1
	cmp	r4, r6
	add	r10, r10, r3
	ldrblo	r4, [r12, r1]
	addlo	r7, r7, r4
	cmp	r1, r8
	ldrbhs	r4, [lr, r1]
	add	r1, r1, #1
	subhs	r7, r7, r4
	cmp	r0, r1
	bne	.LBB3_162
	b	.LBB3_155
.LBB3_163:
	mov	r0, #0
	str	r0, [sp, #68]                   @ 4-byte Spill
.LBB3_164:
	ldr	r9, [sp, #112]                  @ 4-byte Reload
	ldr	r12, [sp, #20]                  @ 4-byte Reload
.LBB3_165:
	ldr	r8, [r12, #12]
	cmp	r8, #0
	beq	.LBB3_169
@ %bb.166:
	ldr	r10, [r12, #20]
	movw	r0, #2100
	sub	r0, r10, r0
	cmn	r0, #100
	blo	.LBB3_169
@ %bb.167:
	ldr	r5, [r12, #24]
	sub	r0, r5, #13
	cmn	r0, #12
	ldrhs	r11, [r12, #28]
	subhs	r3, r11, #32
	cmnhs	r3, #31
	blo	.LBB3_169
@ %bb.168:
	ldr	r7, [r12, #32]
	cmp	r7, #23
	ldrls	r0, [r12, #36]
	cmpls	r0, #59
	bls	.LBB3_180
.LBB3_169:
	ldr	r3, [r12, #4]
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	cmp	r3, #0
	cmpne	r0, #0
	bne	.LBB3_171
.LBB3_170:
	add	sp, sp, #340
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB3_171:
	ldr	r1, [r12, #48]
	mov	r7, #128
	str	r1, [sp, #104]                  @ 4-byte Spill
	add	r1, r1, r3, lsl #9
	ldr	r3, [sp, #124]
	str	r3, [sp, #80]                   @ 4-byte Spill
	add	r1, r1, #65024
	ldr	r3, [sp, #128]
	str	r3, [sp, #64]                   @ 4-byte Spill
	mov	r3, #0
	str	r3, [sp, #84]                   @ 4-byte Spill
	b	.LBB3_173
.LBB3_172:                              @   in Loop: Header=BB3_173 Depth=1
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	ldr	r7, [sp, #72]                   @ 4-byte Reload
	add	r0, r0, #128
	ldr	r3, [sp, #84]                   @ 4-byte Reload
	str	r0, [sp, #80]                   @ 4-byte Spill
	add	r7, r7, #128
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	add	r3, r3, #128
	str	r3, [sp, #84]                   @ 4-byte Spill
	cmp	r3, r0
	bhs	.LBB3_170
.LBB3_173:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_175 Depth 2
                                        @       Child Loop BB3_176 Depth 3
                                        @         Child Loop BB3_177 Depth 4
	cmp	r0, r7
	str	r7, [sp, #72]                   @ 4-byte Spill
	movlo	r7, r0
	cmp	r6, #0
	str	r7, [sp, #108]                  @ 4-byte Spill
	beq	.LBB3_172
@ %bb.174:                              @   in Loop: Header=BB3_173 Depth=1
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	ldr	r7, [sp, #64]                   @ 4-byte Reload
	str	r7, [sp, #120]                  @ 4-byte Spill
	mov	r7, #0
	lsr	r3, r0, #7
	movw	r0, #51831
	movt	r0, #34283
	mul	r3, r3, r0
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	eor	r0, r3, r0
	str	r0, [sp, #76]                   @ 4-byte Spill
	mov	r3, #128
	mov	r0, #0
.LBB3_175:                              @   Parent Loop BB3_173 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB3_176 Depth 3
                                        @         Child Loop BB3_177 Depth 4
	cmp	r6, r3
	str	r3, [sp, #96]                   @ 4-byte Spill
	movlo	r3, r6
	str	r0, [sp, #92]                   @ 4-byte Spill
	add	r0, r3, r0
	str	r0, [sp, #116]                  @ 4-byte Spill
	movw	r0, #31153
	lsr	r3, r7, #7
	movt	r0, #40503
	ldr	r12, [sp, #80]                  @ 4-byte Reload
	mul	r3, r3, r0
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	lr, [sp, #84]                   @ 4-byte Reload
	eor	r3, r0, r3
	movw	r0, #15469
	movt	r0, #11291
	eor	r3, r3, r3, lsr #15
	mul	r3, r3, r0
	movw	r0, #11577
	movt	r0, #10618
	eor	r3, r3, r3, lsr #12
	mul	r3, r3, r0
	eor	r9, r3, r3, lsr #15
	add	r8, r9, r7
	add	r7, r7, #128
	str	r7, [sp, #88]                   @ 4-byte Spill
.LBB3_176:                              @   Parent Loop BB3_173 Depth=1
                                        @     Parent Loop BB3_175 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB3_177 Depth 4
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	ldr	r3, [r0]
	ldr	r4, [r0, #16]
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	add	r3, r3, r0
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	mla	r4, r4, r12, r3
	add	r3, r9, lr, lsl #8
	and	r3, r3, #65280
	add	r11, r0, r3
	mov	r3, r8
.LBB3_177:                              @   Parent Loop BB3_173 Depth=1
                                        @     Parent Loop BB3_175 Depth=2
                                        @       Parent Loop BB3_176 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	uxtab	r0, r11, r3
	ldrb	r5, [r4]
	add	r3, r3, #1
	subs	r7, r7, #1
	ldrsb	r0, [r0]
	add	r10, r1, r5, lsl #1
	mul	r0, r2, r0
	ldrsh	r6, [r10]
	mul	r0, r0, r6
	add	r0, r0, #524288
	add	r0, r5, r0, asr #20
	usat	r0, #8, r0
	strb	r0, [r4], #1
	bne	.LBB3_177
@ %bb.178:                              @   in Loop: Header=BB3_176 Depth=3
	add	r12, r12, #1
	add	lr, lr, #1
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	cmp	lr, r0
	bne	.LBB3_176
@ %bb.179:                              @   in Loop: Header=BB3_175 Depth=2
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	ldr	r3, [sp, #96]                   @ 4-byte Reload
	add	r0, r0, #128
	str	r0, [sp, #120]                  @ 4-byte Spill
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	add	r3, r3, #128
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldr	r7, [sp, #88]                   @ 4-byte Reload
	sub	r0, r0, #128
	cmp	r7, r6
	blo	.LBB3_175
	b	.LBB3_172
.LBB3_180:
	ldr	r3, [r9, #8]
	ldr	r4, [r9, #12]
	cmp	r3, r4
	movlo	r4, r3
	mov	r3, #46
	mul	r3, r4, r3
	add	r9, r3, #500
	movw	r3, #12000
	cmp	r9, r3
	blo	.LBB3_169
@ %bb.181:
	cmp	r5, #10
	mov	r6, r5
	addhs	r6, r6, #246
	strb	r6, [sp, #173]
	cmp	r5, #9
	mov	r6, #12
	movwhi	r6, #1
	ldr	r1, [sp, #124]
	strb	r6, [sp, #172]
	movw	r6, #5977
	movt	r6, #53687
	movw	r3, #19923
	umull	r6, r5, r9, r6
	str	r1, [sp, #116]                  @ 4-byte Spill
	ldr	r1, [sp, #128]
	movt	r3, #4194
	str	r1, [sp, #120]                  @ 4-byte Spill
	mov	r1, #205
	umull	r3, r4, r9, r3
	cmp	r11, #9
	str	r0, [sp, #96]                   @ 4-byte Spill
	lsr	r6, r5, #12
	str	r6, [sp, #144]
	uxtb	r6, r11
	smulbb	r1, r6, r1
	mov	r6, #12
	str	r12, [sp, #20]                  @ 4-byte Spill
	movw	r3, #23593
	lsr	r0, r4, #6
	mov	r4, #13
	str	r1, [sp, #104]                  @ 4-byte Spill
	movt	r3, #655
	strb	r4, [sp, #174]
	lsrhi	r6, r1, #11
	movw	r1, #34079
	strb	r6, [sp, #175]
	mov	r6, #312
	mul	r6, r0, r6
	movt	r1, #20971
	strb	r4, [sp, #171]
	mov	r4, #10
	str	r7, [sp, #84]                   @ 4-byte Spill
	strb	r4, [sp, #168]
	lsl	r4, r0, #2
	str	r4, [sp, #132]
	str	r0, [sp, #108]                  @ 4-byte Spill
	umull	r6, r5, r6, r1
	lsr	r6, r5, #5
	mov	r5, #220
	mul	r5, r0, r5
	str	r6, [sp, #148]
	umull	r5, r4, r5, r1
	movw	r5, #52429
	mul	r5, r10, r5
	lsr	r12, r4, #5
	str	r12, [sp, #136]
	lsr	r5, r5, #19
	add	r5, r5, r5, lsl #2
	sub	r5, r10, r5, lsl #1
	strb	r5, [sp, #170]
	add	r5, r0, r0, lsl #4
	lsl	r5, r5, #3
	umull	r5, r4, r5, r1
	lsr	lr, r4, #5
	add	r4, r0, r0, lsl #2
	str	lr, [sp, #156]
	lsl	r4, r4, #5
	umull	r4, r5, r4, r1
	rsb	r4, r0, r0, lsl #3
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	lsr	r7, r5, #5
	lsl	r5, r4, #2
	umull	r5, r1, r5, r3
	str	r7, [sp, #152]
	movw	r5, #17999
	cmp	r9, r5
	lsr	r5, r0, #11
	movls	r1, #4
	add	r5, r5, r5, lsl #2
	str	r1, [sp, #140]
	str	r1, [sp, #88]                   @ 4-byte Spill
	cmp	r8, #2
	sub	r0, r11, r5, lsl #1
	strb	r0, [sp, #176]
	lsl	r0, r4, #4
	mov	r5, #9
	umull	r0, r4, r0, r3
	add	r0, r1, r4
	str	r0, [sp, #92]                   @ 4-byte Spill
	str	r0, [sp, #160]
	uxth	r0, r10
	lsr	r0, r0, #2
	movw	r4, #5243
	smulbb	r0, r0, r4
	mov	r4, #100
	lsr	r0, r0, #17
	mls	r0, r0, r4, r10
	mov	r4, #103
	uxth	r0, r0
	mul	r0, r0, r4
	lsr	r0, r0, #10
	strb	r0, [sp, #169]
	bne	.LBB3_183
@ %bb.182:
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	mov	r0, #11
	strb	r0, [sp, #181]
	movw	r0, #3341
	strh	r0, [sp, #177]
	mov	r4, #205
	uxtb	r0, r1
	cmp	r1, #9
	smulbb	r0, r0, r4
	mov	r3, #12
	mov	r5, #16
	lsrhi	r3, r0, #11
	lsr	r0, r0, #11
	add	r0, r0, r0, lsl #2
	strb	r3, [sp, #179]
	sub	r0, r1, r0, lsl #1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	strb	r0, [sp, #180]
	uxtb	r0, r1
	smulbb	r0, r0, r4
	lsr	r0, r0, #11
	strb	r0, [sp, #182]
	add	r0, r0, r0, lsl #2
	sub	r0, r1, r0, lsl #1
	strb	r0, [sp, #183]
.LBB3_183:
	add	r1, sp, #132
	ldr	r9, [sp, #108]                  @ 4-byte Reload
	add	r0, r1, #116
	str	r0, [sp, #96]                   @ 4-byte Spill
	add	r0, r1, #52
	str	r0, [sp, #104]                  @ 4-byte Spill
	mov	r8, #0
	mov	r0, #0
	mov	r11, #0
	str	r5, [sp, #164]
	b	.LBB3_186
.LBB3_184:                              @   in Loop: Header=BB3_186 Depth=1
	str	r12, [r4, #116]
	mov	r4, r6
.LBB3_185:                              @   in Loop: Header=BB3_186 Depth=1
	add	r11, r11, #1
	add	r0, r4, r0
	cmp	r5, r11
	beq	.LBB3_191
.LBB3_186:                              @ =>This Inner Loop Header: Depth=1
	add	r4, r1, r11, lsl #2
	add	r3, r1, r11
	str	r0, [r4, #52]
	ldrb	r10, [r3, #36]
	cmp	r10, #10
	blo	.LBB3_184
@ %bb.187:                              @   in Loop: Header=BB3_186 Depth=1
	cmp	r10, #12
	beq	.LBB3_184
@ %bb.188:                              @   in Loop: Header=BB3_186 Depth=1
	cmp	r10, #13
	bne	.LBB3_190
@ %bb.189:                              @   in Loop: Header=BB3_186 Depth=1
	str	r8, [r4, #116]
	mov	r4, r7
	b	.LBB3_185
.LBB3_190:                              @   in Loop: Header=BB3_186 Depth=1
	str	lr, [r4, #116]
	mov	r4, lr
	b	.LBB3_185
.LBB3_191:
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	movw	r1, #23593
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	movt	r1, #655
	str	r2, [sp, #72]                   @ 4-byte Spill
	movw	r3, #34079
	add	lr, r7, r0
	mov	r0, #110
	mul	r0, r9, r0
	movt	r3, #20971
	umull	r0, r1, r0, r1
	add	r0, r9, r1
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	sub	r12, lr, r0
	mvn	r0, #3
	add	r0, r0, r5, lsl #2
	mov	r5, #140
	mul	r5, r9, r5
	ldr	r2, [r1, r0]
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	str	r12, [sp, #316]
	ldr	r0, [r1, r0]
	umull	r5, r4, r5, r3
	add	r10, r2, r0
	add	r0, r10, #3
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	asr	r2, r0, #31
	add	r0, r0, r2, lsr #30
	ldr	r2, [sp, #100]                  @ 4-byte Reload
	add	r2, r1, r2
	sub	r5, r2, r4, lsr #5
	sub	r0, r5, r0, asr #2
	add	r5, r9, r1
	cmp	r0, r5
	str	r0, [sp, #312]
	addge	r5, r9, r7
	cmpge	r12, r5
	bge	.LBB3_193
.LBB3_192:
	ldr	r2, [sp, #72]                   @ 4-byte Reload
	ldr	r12, [sp, #20]                  @ 4-byte Reload
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	b	.LBB3_169
.LBB3_193:
	ldr	r5, [sp, #92]                   @ 4-byte Reload
	mov	r8, #16777216
	ldr	r6, [sp, #88]                   @ 4-byte Reload
	mul	r3, r5, r5
	str	r3, [sp, #328]
	udiv	r3, r8, r3
	str	r3, [sp, #336]
	subs	r3, r6, #2
	movlo	r3, #0
	mul	r4, r3, r3
	str	r4, [sp, #320]
	add	r4, r6, #2
	mul	r4, r4, r4
	mls	r3, r3, r3, r4
	str	r4, [sp, #324]
	sdiv	r3, r8, r3
	str	r3, [sp, #332]
	rsb	r3, r9, r9, lsl #4
	lsl	r3, r3, #2
	add	r3, r5, r3, lsr #7
	add	r3, r3, r10
	add	r3, r3, #3
	asr	r6, r3, #31
	add	r3, r3, r6, lsr #30
	mov	r6, #2
	add	r6, r6, r5, lsr #2
	add	r3, r6, r3, asr #2
	add	r3, r3, r0
	sub	r0, r0, r6
	cmp	r3, r2
	movlt	r2, r3
	add	r3, r12, r9
	add	r3, r3, r6
	cmp	r3, lr
	movlt	lr, r3
	cmp	r0, r1
	movgt	r1, r0
	sub	r0, r12, r6
	cmp	r0, r7
	add	r3, lr, #1
	movgt	r7, r0
	bic	r10, r7, #1
	bic	r3, r3, #1
	str	r3, [sp, #84]                   @ 4-byte Spill
	cmp	r10, r3
	bge	.LBB3_192
@ %bb.194:
	add	r0, r2, #1
	bic	r0, r0, #1
	str	r0, [sp, #120]                  @ 4-byte Spill
	bic	r0, r1, #1
	add	r1, r10, #1
	str	r0, [sp, #80]                   @ 4-byte Spill
	add	r0, r0, #1
	str	r1, [sp, #88]                   @ 4-byte Spill
	str	r0, [sp, #76]                   @ 4-byte Spill
	b	.LBB3_196
.LBB3_195:                              @   in Loop: Header=BB3_196 Depth=1
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	add	r10, r10, #2
	add	r0, r0, #2
	str	r0, [sp, #88]                   @ 4-byte Spill
	ldr	r0, [sp, #84]                   @ 4-byte Reload
	cmp	r10, r0
	bge	.LBB3_192
.LBB3_196:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_201 Depth 2
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	ldr	r3, [sp, #80]                   @ 4-byte Reload
	ldr	r0, [r1, #16]
	ldr	r2, [r1, #20]
	asr	r1, r10, #1
	cmp	r2, #1
	mul	r1, r0, r1
	ldr	r2, [sp, #120]                  @ 4-byte Reload
	muleq	r1, r0, r10
	cmp	r3, r2
	bge	.LBB3_195
@ %bb.197:                              @   in Loop: Header=BB3_196 Depth=1
	ldr	r3, [sp, #112]                  @ 4-byte Reload
	ldr	r6, [sp, #76]                   @ 4-byte Reload
	ldr	r2, [r3]
	ldr	r3, [r3, #4]
	add	r1, r3, r1
	str	r1, [sp, #108]                  @ 4-byte Spill
	add	r1, r1, r0
	str	r1, [sp, #92]                   @ 4-byte Spill
	mla	r1, r0, r10, r2
	str	r1, [sp, #104]                  @ 4-byte Spill
	ldr	r1, [sp, #88]                   @ 4-byte Reload
	mla	r0, r0, r1, r2
	str	r0, [sp, #96]                   @ 4-byte Spill
	orr	r0, r10, #1
	str	r0, [sp, #116]                  @ 4-byte Spill
	b	.LBB3_201
.LBB3_198:                              @   in Loop: Header=BB3_201 Depth=2
	add	r1, r1, r11
	add	r0, r1, r0
	add	r0, r0, #2
	lsr	r1, r0, #2
	ldr	r0, [sp, #108]                  @ 4-byte Reload
.LBB3_199:                              @   in Loop: Header=BB3_201 Depth=2
	ldrb	r2, [r0, r6]!
	rsb	r3, r2, #199
	smlabb	r3, r3, r1, r5
	add	r2, r2, r3, lsr #8
	strb	r2, [r0]
	ldrb	r2, [r0, #-1]
	rsb	r3, r2, #61
	smlabb	r1, r3, r1, r5
	add	r1, r2, r1, lsr #8
	strb	r1, [r0, #-1]
.LBB3_200:                              @   in Loop: Header=BB3_201 Depth=2
	add	r0, r6, #2
	ldr	r2, [sp, #120]                  @ 4-byte Reload
	add	r1, r6, #1
	mov	r6, r0
	cmp	r1, r2
	bge	.LBB3_195
.LBB3_201:                              @   Parent Loop BB3_196 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r5, r6, #1
	add	r9, sp, #132
	mov	r2, r10
	mov	r0, r9
	mov	r1, r5
	bl	stamp_w
	mov	r8, r0
	mov	r0, r9
	mov	r1, r6
	mov	r2, r10
	bl	stamp_w
	mov	r1, r5
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	mov	r7, r0
	orr	r4, r0, r8
	mov	r0, r9
	mov	r2, r5
	bl	stamp_w
	mov	r11, r0
	orr	r4, r4, r0
	mov	r0, r9
	mov	r1, r6
	mov	r2, r5
	bl	stamp_w
	mov	r5, #128
	orrs	r1, r4, r0
	beq	.LBB3_200
@ %bb.202:                              @   in Loop: Header=BB3_201 Depth=2
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	ldrb	r2, [r1, r6]!
	rsb	r3, r2, #155
	smlabb	r3, r3, r7, r5
	add	r2, r2, r3, lsr #8
	strb	r2, [r1]
	ldrb	r2, [r1, #-1]
	rsb	r3, r2, #155
	smlabb	r3, r3, r8, r5
	add	r2, r2, r3, lsr #8
	strb	r2, [r1, #-1]
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	ldrb	r2, [r1, r6]!
	rsb	r3, r2, #155
	smlabb	r3, r3, r0, r5
	add	r2, r2, r3, lsr #8
	strb	r2, [r1]
	ldrb	r2, [r1, #-1]
	rsb	r3, r2, #155
	smlabb	r3, r3, r11, r5
	add	r2, r2, r3, lsr #8
	strb	r2, [r1, #-1]
	ldr	r2, [sp, #112]                  @ 4-byte Reload
	add	r1, r7, r8
	ldr	r2, [r2, #20]
	cmp	r2, #1
	bne	.LBB3_198
@ %bb.203:                              @   in Loop: Header=BB3_201 Depth=2
	ldr	r2, [sp, #108]                  @ 4-byte Reload
	add	r1, r1, #1
	add	r0, r0, r11
	lsr	r1, r1, #1
	add	r0, r0, #1
	ldrb	r3, [r2, r6]!
	rsb	r7, r3, #199
	smlabb	r7, r7, r1, r5
	add	r3, r3, r7, lsr #8
	strb	r3, [r2]
	ldrb	r3, [r2, #-1]
	rsb	r7, r3, #61
	smlabb	r1, r7, r1, r5
	add	r1, r3, r1, lsr #8
	strb	r1, [r2, #-1]
	lsr	r1, r0, #1
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	b	.LBB3_199
.Lfunc_end3:
	.size	process, .Lfunc_end3-process
                                        @ -- End function
	.p2align	2                               @ -- Begin function stamp_w
	.type	stamp_w,%function
stamp_w:                                @ @stamp_w
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #36
	ldr	r10, [r0, #32]
	cmp	r10, #0
	beq	.LBB4_30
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
	b	.LBB4_4
.LBB4_2:                                @   in Loop: Header=BB4_4 Depth=1
	mov	r4, r5
.LBB4_3:                                @   in Loop: Header=BB4_4 Depth=1
	add	r6, r6, #1
	cmp	r10, r6
	beq	.LBB4_31
.LBB4_4:                                @ =>This Inner Loop Header: Depth=1
	add	r1, r0, r6
	mov	r5, r4
	ldrb	r1, [r1, #36]
	and	r4, r1, #254
	cmp	r4, #12
	beq	.LBB4_2
@ %bb.5:                                @   in Loop: Header=BB4_4 Depth=1
	add	r4, r0, r6, lsl #2
	ldr	r7, [r4, #52]
	sub	r3, r7, lr
	cmp	r2, r3
	blt	.LBB4_2
@ %bb.6:                                @   in Loop: Header=BB4_4 Depth=1
	ldr	r4, [r4, #116]
	add	r3, r7, lr
	add	r3, r3, r4
	cmp	r2, r3
	bgt	.LBB4_2
@ %bb.7:                                @   in Loop: Header=BB4_4 Depth=1
	cmp	r1, #9
	bhi	.LBB4_12
@ %bb.8:                                @   in Loop: Header=BB4_4 Depth=1
	ldr	r4, [r0, #8]
	ldr	r3, [r0, #4]
	add	r8, r4, r7
	sub	r7, r7, r4
	ldr	r9, [r0, #12]
	add	r12, r7, r3
	movw	r3, :lower16:(glyph_d2.SEG7-(.LPC4_0+8))
	movt	r3, :upper16:(glyph_d2.SEG7-(.LPC4_0+8))
.LPC4_0:
	add	r3, pc, r3
	ldrb	r11, [r3, r1]
	mov	r1, #-2147483648
	tst	r11, #1
	beq	.LBB4_10
@ %bb.9:                                @   in Loop: Header=BB4_4 Depth=1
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
.LBB4_10:                               @   in Loop: Header=BB4_4 Depth=1
	tst	r11, #2
	str	r8, [sp, #24]                   @ 4-byte Spill
	bne	.LBB4_15
@ %bb.11:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r7, r1
	b	.LBB4_16
.LBB4_12:                               @   in Loop: Header=BB4_4 Depth=1
	cmp	r1, #11
	beq	.LBB4_27
@ %bb.13:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r4, #-2147483648
	cmp	r1, #10
	bne	.LBB4_29
@ %bb.14:                               @   in Loop: Header=BB4_4 Depth=1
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
	b	.LBB4_28
.LBB4_15:                               @   in Loop: Header=BB4_4 Depth=1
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
.LBB4_16:                               @   in Loop: Header=BB4_4 Depth=1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	tst	r11, #4
	str	r4, [sp, #16]                   @ 4-byte Spill
	sub	r8, r1, r4
	bne	.LBB4_22
@ %bb.17:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r1, r7
	tst	r11, #8
	beq	.LBB4_23
.LBB4_18:                               @   in Loop: Header=BB4_4 Depth=1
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
	beq	.LBB4_24
.LBB4_19:                               @   in Loop: Header=BB4_4 Depth=1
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
	beq	.LBB4_25
.LBB4_20:                               @   in Loop: Header=BB4_4 Depth=1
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
	beq	.LBB4_26
.LBB4_21:                               @   in Loop: Header=BB4_4 Depth=1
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
	b	.LBB4_29
.LBB4_22:                               @   in Loop: Header=BB4_4 Depth=1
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
	bne	.LBB4_18
.LBB4_23:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r7, r1
	tst	r11, #16
	bne	.LBB4_19
.LBB4_24:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r1, r7
	ldr	r8, [sp, #24]                   @ 4-byte Reload
	tst	r11, #32
	bne	.LBB4_20
.LBB4_25:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r7, r1
	tst	r11, #64
	bne	.LBB4_21
.LBB4_26:                               @   in Loop: Header=BB4_4 Depth=1
	mov	r4, r7
	b	.LBB4_29
.LBB4_27:                               @   in Loop: Header=BB4_4 Depth=1
	ldr	r3, [r0, #24]
	sub	r1, r2, r7
	add	r3, r3, r3, lsr #31
	sub	r1, r1, r3, asr #1
	ldr	r3, [sp, #4]                    @ 4-byte Reload
.LBB4_28:                               @   in Loop: Header=BB4_4 Depth=1
	mla	r4, r1, r1, r3
.LBB4_29:                               @   in Loop: Header=BB4_4 Depth=1
	cmp	r5, r4
	movlo	r4, r5
	b	.LBB4_3
.LBB4_30:
	mov	r4, #-2147483648
.LBB4_31:
	ldr	r2, [r0, #196]
	mov	r1, #0
	cmp	r4, r2
	bhs	.LBB4_36
@ %bb.32:
	ldr	r2, [r0, #188]
	mov	r1, #256
	cmp	r4, r2
	mov	r2, #256
	ble	.LBB4_35
@ %bb.33:
	ldr	r3, [r0, #192]
	mov	r2, #0
	cmp	r3, r4
	ble	.LBB4_35
@ %bb.34:
	sub	r2, r3, r4
	ldr	r3, [r0, #200]
	mul	r2, r3, r2
	asr	r2, r2, #16
.LBB4_35:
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
.LBB4_36:
	mov	r0, r1
	add	sp, sp, #36
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end4:
	.size	stamp_w, .Lfunc_end4-stamp_w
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

	.type	hdf.S256,%object                @ @hdf.S256
    .p2align 4                          @ 原来的只读常量段，并进 .text
hdf.S256:
	.ascii	"M\200\300"
	.size	hdf.S256, 3

	.type	hdf.SIG,%object                 @ @hdf.SIG
hdf.SIG:
	.ascii	"-Fd"
	.size	hdf.SIG, 3

	.type	glyph_d2.SEG7,%object           @ @glyph_d2.SEG7
glyph_d2.SEG7:
	.ascii	"?\006[Ofm}\007\177o"
	.size	glyph_d2.SEG7, 10

