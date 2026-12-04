@ 由 tools/build_tex.py 从 src/tex_fx11.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	tex_run                         @ -- Begin function tex_run
	.p2align	2
	.type	tex_run,%function
tex_run:                                @ @tex_run
@ %bb.0:
	ldr	r1, [r0, #4]
	cmp	r1, #3
	bhi	.LBB0_2
@ %bb.1:
	ldr	r1, [r0, #8]
	cmp	r1, #3
	ldrls	r1, [r0, #12]
	cmpls	r1, #2
	bls	.LBB0_3
.LBB0_2:
	mov	r1, #225
	str	r1, [r0, #60]
	mov	r0, r1
	bx	lr
.LBB0_3:
	ldr	r1, [r0, #16]
	cmp	r1, #7
	ldrls	r1, [r0, #104]
	cmpls	r1, #4
	bhs	.LBB0_2
@ %bb.4:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #172
	ldr	r5, [r0]
	tst	r5, #3
	beq	.LBB0_8
.LBB0_5:
	mov	r1, #225
.LBB0_6:
	str	r1, [r0, #60]
.LBB0_7:
	add	sp, sp, #172
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	mov	r0, r1
	bx	lr
.LBB0_8:
	str	r0, [sp, #44]                   @ 4-byte Spill
	mov	r0, r5
	mov	r1, #92
	bl	ram_ok
	mov	r1, r0
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB0_5
@ %bb.9:
	ldr	r4, [r5, #52]
	movw	r1, #2888
	mov	r0, r4
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_12
@ %bb.10:
	ldrb	r0, [r4, #2777]
	ldrb	r7, [r4, #2880]
	ldrb	r1, [r4, #2788]
	orr	r0, r7, r0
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
	beq	.LBB0_13
@ %bb.11:
	mov	r1, #227
	b	.LBB0_6
.LBB0_12:
	mov	r1, #226
	b	.LBB0_18
.LBB0_13:
	ldr	r10, [r5, #60]
	tst	r10, #3
	bne	.LBB0_16
@ %bb.14:
	mov	r0, r10
	mov	r1, #24
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_16
@ %bb.15:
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
.LBB0_16:
	ldr	r7, [r5, #56]
	mov	r1, #16
	ldr	r6, [r5, #76]
	mov	r0, r7
	bl	ram_ok
	cmp	r0, #0
	ldrbne	r0, [r7, #12]
	cmpne	r0, #0
	bne	.LBB0_19
.LBB0_17:
	mov	r1, #229
.LBB0_18:
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	b	.LBB0_6
.LBB0_19:
	mov	r0, r6
	mov	r1, #20
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB0_17
@ %bb.20:
	ldrb	r0, [r6, #16]
	cmp	r0, #1
	bne	.LBB0_17
@ %bb.21:
	add	r1, sp, #76
	mov	r0, r10
	mov	r2, #640
	mov	r3, #480
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB0_59
@ %bb.22:
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	movw	r4, #34079
	add	r9, r5, #64
	add	r11, sp, #48
	mov	r6, #0
	mov	r8, #1
	movt	r4, #20971
	b	.LBB0_25
.LBB0_23:                               @   in Loop: Header=BB0_25 Depth=1
	ldr	lr, [sp, #44]                   @ 4-byte Reload
.LBB0_24:                               @   in Loop: Header=BB0_25 Depth=1
	add	r6, r6, #1
	cmp	r6, #3
	beq	.LBB0_34
.LBB0_25:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_30 Depth 2
	ldr	r0, [r9, r6, lsl #2]
	cmp	r0, r10
	beq	.LBB0_24
@ %bb.26:                               @   in Loop: Header=BB0_25 Depth=1
	mov	r1, r11
	mov	r2, #320
	mov	r3, #160
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB0_23
@ %bb.27:                               @   in Loop: Header=BB0_25 Depth=1
	ldr	r1, [sp, #84]
	ldr	r2, [sp, #88]
	ldr	r7, [sp, #60]
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	mul	r0, r1, r2
	umull	r3, r0, r0, r4
	ldr	r3, [sp, #56]
	mul	r2, r2, r3
	mls	r1, r1, r7, r2
	cmp	r1, #0
	rsbmi	r1, r1, #0
	cmp	r1, r0, lsr #5
	bhi	.LBB0_24
@ %bb.28:                               @   in Loop: Header=BB0_25 Depth=1
	cmp	r8, #0
	beq	.LBB0_32
@ %bb.29:                               @   in Loop: Header=BB0_25 Depth=1
	add	r7, sp, #76
	mov	r4, #0
	mov	r5, r8
.LBB0_30:                               @   Parent Loop BB0_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r0, r11
	mov	r1, r7
	bl	img_overlap
	orr	r4, r0, r4
	add	r7, r7, #24
	subs	r8, r8, #1
	bne	.LBB0_30
@ %bb.31:                               @   in Loop: Header=BB0_25 Depth=1
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	mov	r8, r5
	cmp	r4, #0
	bne	.LBB0_33
.LBB0_32:                               @   in Loop: Header=BB0_25 Depth=1
	add	r0, r8, r8, lsl #1
	add	r1, sp, #76
	add	r8, r8, #1
	add	r12, r1, r0, lsl #3
	mov	r1, r11
	ldm	r1, {r0, r2, r3, r4, r5, r7}
	stm	r12, {r0, r2, r3, r4, r5, r7}
.LBB0_33:                               @   in Loop: Header=BB0_25 Depth=1
	movw	r4, #34079
	movt	r4, #20971
	b	.LBB0_24
.LBB0_34:
	ldr	r0, [lr, #52]
	mov	r1, #0
	str	r1, [sp, #28]                   @ 4-byte Spill
	cmp	r0, #0
	str	r1, [sp, #32]                   @ 4-byte Spill
	beq	.LBB0_37
@ %bb.35:
	tst	r0, #3
	str	r1, [sp, #32]                   @ 4-byte Spill
	bne	.LBB0_37
@ %bb.36:
	mov	r1, #111616
	bl	ram_ok
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	str	r0, [sp, #32]                   @ 4-byte Spill
.LBB0_37:
	ldr	r0, [sp, #84]
	ldr	r4, [sp, #88]
	str	r0, [sp, #12]                   @ 4-byte Spill
	ldr	r0, [lr, #96]
	str	r0, [sp, #24]                   @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB0_40
@ %bb.38:
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	tst	r0, #3
	bne	.LBB0_40
@ %bb.39:
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	mov	r1, #16
	bl	ram_ok
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	str	r0, [sp, #28]                   @ 4-byte Spill
.LBB0_40:
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	cmp	r8, #0
	orr	r0, r0, r4, lsl #16
	str	r0, [sp, #8]                    @ 4-byte Spill
	beq	.LBB0_56
@ %bb.41:
	ldr	r3, [lr, #20]
	movw	r4, #4185
	ldr	r7, [lr, #24]
	mov	r2, #1000
	ldr	r6, [lr, #28]
	mov	r11, #0
	mul	r3, r3, r4
	movw	r4, #44640
	ldr	r1, [lr, #40]
	mul	r7, r7, r4
	ldr	r5, [lr, #32]
	ldr	r0, [lr, #44]
	mla	r0, r1, r2, r0
	movw	r1, #17767
	movt	r1, #291
	movw	r2, #11577
	str	r8, [sp, #20]                   @ 4-byte Spill
	add	r3, r7, r3, lsl #7
	mov	r7, #1440
	mla	r3, r6, r7, r3
	rsb	r7, r5, r5, lsl #4
	add	r0, r0, r1
	movw	r1, #15469
	movt	r2, #10618
	eor	r0, r0, r0, lsr #15
	movt	r1, #11291
	add	r3, r3, r7, lsl #2
	ldr	r7, [lr, #36]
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
	str	r0, [sp, #16]                   @ 4-byte Spill
	b	.LBB0_43
.LBB0_42:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	mov	r2, r6
	str	r0, [sp]
	mov	r0, r4
	ldr	r4, [sp, #44]                   @ 4-byte Reload
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	mov	r1, r4
	bl	process
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [r4, #56]
	blx	r2
	ldr	r2, [r4, #56]
	mov	r0, r5
	mov	r1, r9
	blx	r2
	ldr	r8, [sp, #20]                   @ 4-byte Reload
	add	r11, r11, #1
	mov	lr, r4
	cmp	r11, r8
	beq	.LBB0_56
.LBB0_43:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_45 Depth 2
                                        @     Child Loop BB0_48 Depth 2
	add	r0, r11, r11, lsl #1
	add	r1, sp, #76
	ldr	r12, [sp, #28]                  @ 4-byte Reload
	mov	r6, #256
	add	r4, r1, r0, lsl #3
	cmp	r11, #0
	ldr	r9, [r4, #8]
	beq	.LBB0_50
@ %bb.44:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	lsl	r0, r9, #16
	mov	r3, #1073741824
	udiv	r0, r0, r1
.LBB0_45:                               @   Parent Loop BB0_43 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	lsr	r3, r3, #2
	cmp	r1, r0
	bhi	.LBB0_45
@ %bb.46:                               @   in Loop: Header=BB0_43 Depth=1
	mov	r12, #0
	mov	r6, #0
	cmp	r1, #0
	beq	.LBB0_49
@ %bb.47:                               @   in Loop: Header=BB0_43 Depth=1
	mov	r3, #0
.LBB0_48:                               @   Parent Loop BB0_43 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r3, r1
	add	r6, r1, r3, lsr #1
	cmp	r0, r2
	lsrlo	r6, r3, #1
	subhs	r0, r0, r2
	lsrs	r1, r1, #2
	mov	r3, r6
	bne	.LBB0_48
.LBB0_49:                               @   in Loop: Header=BB0_43 Depth=1
	cmp	r6, #64
	mov	r0, #256
	movls	r6, #64
	cmp	r6, #256
	movhs	r6, r0
.LBB0_50:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r7, [r4, #12]
	mov	r10, lr
	ldr	r5, [r4, #16]
	mov	r8, r12
	sub	r1, r7, #1
	ldr	r0, [r4]
	ldr	r2, [lr, #56]
	mla	r1, r1, r5, r9
	str	r0, [sp, #40]                   @ 4-byte Spill
	str	r1, [sp, #36]                   @ 4-byte Spill
	blx	r2
	ldr	r0, [r4, #20]
	mvn	r1, #0
	ldr	r2, [r4, #4]
	subs	r0, r0, #1
	movwne	r0, #1
	add	r0, r1, r7, lsr r0
	mla	r9, r0, r5, r9
	mov	r5, r2
	ldr	r2, [r10, #56]
	mov	r0, r5
	mov	r1, r9
	blx	r2
	cmp	r8, #0
	beq	.LBB0_42
@ %bb.51:                               @   in Loop: Header=BB0_43 Depth=1
	mov	r0, r4
	bl	fp
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	ldr	r2, [sp, #8]                    @ 4-byte Reload
	ldr	r1, [r1, #4]
	cmp	r1, r2
	bne	.LBB0_42
@ %bb.52:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	ldr	r1, [r1, #8]
	cmp	r1, r0
	bne	.LBB0_42
@ %bb.53:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	ldr	r2, [sp, #44]                   @ 4-byte Reload
	ldr	r1, [r1, #12]
	ldr	r2, [r2, #92]
	sub	r2, r2, r1
	lsr	r2, r2, #4
	cmp	r2, #124
	bhi	.LBB0_42
@ %bb.54:                               @   in Loop: Header=BB0_43 Depth=1
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	ldr	r2, [r2]
	eor	r2, r3, r2
	eor	r0, r2, r0
	eor	r0, r0, r1
	movw	r1, #58889
	movt	r1, #16727
	cmp	r0, r1
	bne	.LBB0_42
@ %bb.55:
	mov	r1, #230
	b	.LBB0_60
.LBB0_56:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB0_58
@ %bb.57:
	add	r0, sp, #76
	bl	fp
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	ldr	lr, [sp, #44]                   @ 4-byte Reload
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	str	r0, [r2, #8]
	str	r3, [r2, #4]
	ldr	r1, [lr, #92]
	str	r1, [r2, #12]
	eor	r0, r0, r1
	movw	r1, #58889
	eor	r0, r0, r3
	movt	r1, #16727
	eor	r0, r0, r1
	str	r0, [r2]
.LBB0_58:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	orr	r0, r0, r8, lsl #8
	orr	r1, r0, #160
	b	.LBB0_61
.LBB0_59:
	mov	r1, #228
.LBB0_60:
	ldr	lr, [sp, #44]                   @ 4-byte Reload
.LBB0_61:
	str	r1, [lr, #60]
	b	.LBB0_7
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
	.p2align	2                               @ -- Begin function img_overlap
	.type	img_overlap,%function
img_overlap:                            @ @img_overlap
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #8
	ldr	r7, [r1, #12]
	mov	r2, r0
	ldr	r4, [r1, #16]
	ldr	lr, [r1]
	sub	r5, r7, #1
	ldr	r6, [r1, #8]
	ldr	r0, [r1, #4]
	str	r0, [sp, #4]                    @ 4-byte Spill
	add	r0, r6, lr
	ldr	r11, [r2, #12]
	mla	r8, r5, r4, r0
	ldr	r9, [r2, #16]
	ldr	r5, [r2]
	sub	r3, r11, #1
	ldr	r10, [r2, #8]
	ldr	r0, [r2, #4]
	str	r0, [sp]                        @ 4-byte Spill
	add	r0, r10, r5
	mla	r12, r3, r9, r0
	mov	r0, #1
	cmp	r12, lr
	cmphi	r8, r5
	bhi	.LBB3_4
@ %bb.1:
	ldr	r1, [r1, #20]
	mvn	r3, #0
	subs	r1, r1, #1
	movwne	r1, #1
	add	r1, r3, r7, lsr r1
	ldr	r7, [sp, #4]                    @ 4-byte Reload
	add	r3, r6, r7
	cmp	r12, r7
	mla	r1, r1, r4, r3
	mov	r6, r7
	cmphi	r1, r5
	bhi	.LBB3_4
@ %bb.2:
	ldr	r2, [r2, #20]
	mvn	r3, #0
	ldr	r7, [sp]                        @ 4-byte Reload
	subs	r2, r2, #1
	movwne	r2, #1
	cmp	r8, r7
	add	r2, r3, r11, lsr r2
	add	r3, r10, r7
	mla	r2, r2, r9, r3
	cmphi	r2, lr
	bhi	.LBB3_4
@ %bb.3:
	cmp	r2, r6
	mov	r2, #0
	movwhi	r2, #1
	mov	r0, #0
	cmp	r1, r7
	movwhi	r0, #1
	and	r0, r0, r2
.LBB3_4:
	add	sp, sp, #8
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end3:
	.size	img_overlap, .Lfunc_end3-img_overlap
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
.LBB4_1:                                @ =>This Inner Loop Header: Depth=1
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
	bne	.LBB4_1
@ %bb.2:
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end4:
	.size	fp, .Lfunc_end4-fp
                                        @ -- End function
	.p2align	2                               @ -- Begin function process
	.type	process,%function
process:                                @ @process
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #532
	str	r1, [sp, #184]                  @ 4-byte Spill
	mov	r9, #0
	ldr	r1, [r1, #16]
	ldr	lr, [r0, #8]
	ldr	r6, [r0, #12]
	sub	r7, r1, #8
	cmn	r7, #7
	str	r9, [sp, #528]
	str	r9, [sp, #524]
	str	r3, [sp, #156]                  @ 4-byte Spill
	str	r2, [sp, #148]                  @ 4-byte Spill
	bhs	.LBB5_15
@ %bb.1:
	mov	r8, #0
	mov	r12, r6
	cmp	r1, #0
	beq	.LBB5_36
@ %bb.2:
	cmp	r6, #0
	beq	.LBB5_22
.LBB5_3:
	add	r4, r8, lr
	add	r1, r9, r12
	mov	r2, #0
	mov	r3, #0
	b	.LBB5_5
.LBB5_4:                                @   in Loop: Header=BB5_5 Depth=1
	ldr	r7, [r0, #12]
	add	r3, r3, #1
	cmp	r3, r7
	bhs	.LBB5_23
.LBB5_5:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_14 Depth 2
                                        @     Child Loop BB5_9 Depth 2
                                        @     Child Loop BB5_12 Depth 2
	ldr	r6, [r0, #16]
	cmp	r3, r9
	ldr	r7, [r0]
	mla	r5, r6, r3, r7
	blo	.LBB5_13
@ %bb.6:                                @   in Loop: Header=BB5_5 Depth=1
	cmp	r3, r1
	bhs	.LBB5_13
@ %bb.7:                                @   in Loop: Header=BB5_5 Depth=1
	cmp	r8, #0
	beq	.LBB5_10
@ %bb.8:                                @   in Loop: Header=BB5_5 Depth=1
	mov	r6, r8
	mov	r7, r5
.LBB5_9:                                @   Parent Loop BB5_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r7], #1
	subs	r6, r6, #1
	bne	.LBB5_9
.LBB5_10:                               @   in Loop: Header=BB5_5 Depth=1
	ldr	r7, [r0, #8]
	subs	r6, r7, r4
	beq	.LBB5_4
@ %bb.11:                               @   in Loop: Header=BB5_5 Depth=1
	sub	r6, r4, r7
	add	r7, r5, r8
	add	r7, r7, lr
.LBB5_12:                               @   Parent Loop BB5_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r7], #1
	adds	r6, r6, #1
	blo	.LBB5_12
	b	.LBB5_4
.LBB5_13:                               @   in Loop: Header=BB5_5 Depth=1
	ldr	r6, [r0, #8]
	cmp	r6, #0
	beq	.LBB5_4
.LBB5_14:                               @   Parent Loop BB5_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r2, [r5], #1
	subs	r6, r6, #1
	bne	.LBB5_14
	b	.LBB5_4
.LBB5_15:
	movw	r7, :lower16:(active_rect.AR-(.LPC5_0+8))
	movt	r7, :upper16:(active_rect.AR-(.LPC5_0+8))
.LPC5_0:
	add	r7, pc, r7
	ldrb	r1, [r7, r1, lsl #1]!
	ldrb	r5, [r7, #1]
	mul	r4, r6, r1
	mul	r7, lr, r5
	cmp	r7, r4
	bls	.LBB5_18
@ %bb.16:
	add	r1, r5, r4, lsl #1
	lsl	r2, r5, #1
	udiv	r1, r1, r2
	bic	r7, r1, #1
	cmp	lr, r7
	bls	.LBB5_21
@ %bb.17:
	sub	r1, lr, r7
	add	r2, sp, #528
	mov	lr, r7
	mov	r12, r6
	b	.LBB5_20
.LBB5_18:
	add	r2, r1, r7, lsl #1
	lsl	r1, r1, #1
	udiv	r1, r2, r1
	bic	r12, r1, #1
	cmp	r6, r12
	bls	.LBB5_21
@ %bb.19:
	sub	r1, r6, r12
	add	r2, sp, #524
.LBB5_20:
	mvn	r4, #1
	and	r1, r4, r1, lsr #1
	str	r1, [r2]
	ldr	r9, [sp, #524]
	ldr	r8, [sp, #528]
	cmp	r6, #0
	bne	.LBB5_3
	b	.LBB5_22
.LBB5_21:
	mov	r8, #0
	mov	r12, r6
	cmp	r6, #0
	bne	.LBB5_3
.LBB5_22:
	mov	r7, #0
.LBB5_23:
	ldr	r1, [r0, #20]
	subs	r1, r1, #1
	movwne	r1, #1
	lsrs	r11, r7, r1
	beq	.LBB5_37
@ %bb.24:
	mov	r2, r8
	mov	r8, lr
	mov	r10, r12
	add	lr, r2, lr
	add	r12, r9, r12
	mov	r1, r2
	mov	r3, #0
	mov	r7, #128
	b	.LBB5_26
.LBB5_25:                               @   in Loop: Header=BB5_26 Depth=1
	add	r3, r3, #1
	cmp	r3, r11
	beq	.LBB5_35
.LBB5_26:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_31 Depth 2
                                        @     Child Loop BB5_34 Depth 2
                                        @     Child Loop BB5_28 Depth 2
	ldr	r5, [r0, #16]
	ldr	r6, [r0, #4]
	ldr	r2, [r0, #20]
	mla	r4, r5, r3, r6
	subs	r6, r2, #1
	movwne	r6, #1
	cmp	r9, r3, lsl r6
	lslls	r2, r3, r6
	cmpls	r2, r12
	blo	.LBB5_29
@ %bb.27:                               @   in Loop: Header=BB5_26 Depth=1
	ldr	r5, [r0, #8]
	cmp	r5, #0
	beq	.LBB5_25
.LBB5_28:                               @   Parent Loop BB5_26 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r4], #1
	subs	r5, r5, #1
	bne	.LBB5_28
	b	.LBB5_25
.LBB5_29:                               @   in Loop: Header=BB5_26 Depth=1
	cmp	r1, #0
	beq	.LBB5_32
@ %bb.30:                               @   in Loop: Header=BB5_26 Depth=1
	mov	r5, r1
	mov	r6, r4
.LBB5_31:                               @   Parent Loop BB5_26 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r6], #1
	subs	r5, r5, #1
	bne	.LBB5_31
.LBB5_32:                               @   in Loop: Header=BB5_26 Depth=1
	ldr	r6, [r0, #8]
	subs	r2, r6, lr
	beq	.LBB5_25
@ %bb.33:                               @   in Loop: Header=BB5_26 Depth=1
	add	r2, r4, r1
	sub	r5, lr, r6
	add	r6, r2, r8
.LBB5_34:                               @   Parent Loop BB5_26 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r6], #1
	adds	r5, r5, #1
	blo	.LBB5_34
	b	.LBB5_25
.LBB5_35:
	mov	lr, r8
	mov	r12, r10
	mov	r8, r1
	b	.LBB5_37
.LBB5_36:
	mov	r12, r6
.LBB5_37:
	str	r0, [sp, #268]                  @ 4-byte Spill
	ldr	r0, [sp, #184]                  @ 4-byte Reload
	ldr	r1, [sp, #568]
	str	r9, [sp, #208]                  @ 4-byte Spill
	ldr	r0, [r0, #100]
	str	lr, [sp, #216]                  @ 4-byte Spill
	cmp	r0, #10
	str	r12, [sp, #192]                 @ 4-byte Spill
	str	r8, [sp, #212]                  @ 4-byte Spill
	bne	.LBB5_40
@ %bb.38:
	cmp	r1, #0
	bne	.LBB5_42
@ %bb.39:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	mov	r11, #0
                                        @ implicit-def: $r8
	ldr	r10, [sp, #268]                 @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	mov	r0, #0
	str	r0, [sp, #188]                  @ 4-byte Spill
	b	.LBB5_113
.LBB5_40:
	cmp	r1, #0
	beq	.LBB5_101
@ %bb.41:
	cmp	r0, #36
	bne	.LBB5_101
.LBB5_42:
	ldr	r0, [sp, #184]                  @ 4-byte Reload
	add	r4, r12, #1
	add	r11, lr, #1
	sub	r1, r12, #1
	sub	r2, lr, #1
	mov	r6, #2
	ldr	r0, [r0, #48]
	mov	r9, #4
	str	r0, [sp, #272]                  @ 4-byte Spill
	mov	r5, #5
	add	r0, r0, #524
	mvn	r7, #0
	add	r0, r0, #68608
	b	.LBB5_44
.LBB5_43:                               @   in Loop: Header=BB5_44 Depth=1
	add	r6, r6, #1
	sub	r7, r7, #1
	add	r4, r4, #1
	add	r11, r11, #1
	add	r5, r5, #2
	add	r9, r9, #2
	cmp	r6, #65
	beq	.LBB5_101
.LBB5_44:                               @ =>This Inner Loop Header: Depth=1
	add	r3, r1, r6
	udiv	r10, r3, r6
	cmp	r10, #2048
	bhi	.LBB5_43
@ %bb.45:                               @   in Loop: Header=BB5_44 Depth=1
	add	r3, r2, r6
	str	r3, [sp, #236]                  @ 4-byte Spill
	udiv	r3, r3, r6
	cmp	r3, #1024
	bhi	.LBB5_43
@ %bb.46:                               @   in Loop: Header=BB5_44 Depth=1
	str	r3, [sp, #240]                  @ 4-byte Spill
	ldr	r3, [sp, #240]                  @ 4-byte Reload
	mul	r3, r10, r3
	cmp	r3, #94208
	bhi	.LBB5_43
@ %bb.47:
	ldrh	r3, [r0]
	cmp	lr, r12
	mov	r2, r12
	movw	r1, #10000
	movhi	r2, lr
	mul	r1, r6, r1
	str	r7, [sp, #168]                  @ 4-byte Spill
	mul	r2, r2, r3
	mov	r3, #2
	mov	r7, #256
	str	r5, [sp, #172]                  @ 4-byte Spill
	lsl	r2, r2, #4
	udiv	r1, r2, r1
	ldr	r2, [sp, #184]                  @ 4-byte Reload
	mul	r1, r1, r1
	ldr	r2, [r2, #52]
	str	r2, [sp, #188]                  @ 4-byte Spill
	ldrh	r2, [r0, #2]
	str	r2, [sp, #264]                  @ 4-byte Spill
	ldrh	r2, [r0, #6]
	ldrh	r0, [r0, #4]
	str	r2, [sp, #256]                  @ 4-byte Spill
	mvn	r2, #0
	str	r0, [sp, #252]                  @ 4-byte Spill
	mov	r0, #1
.LBB5_48:                               @ =>This Inner Loop Header: Depth=1
	mul	r5, r7, r3
	subs	r5, r5, r1
	mlsls	r5, r7, r3, r1
	add	r7, r7, #256
	cmp	r5, r2
	sublo	r0, r3, #1
	add	r3, r3, #1
	movlo	r2, r5
	cmp	r3, #66
	bne	.LBB5_48
@ %bb.49:
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	add	r3, sp, #20
	str	r10, [sp, #16]
	add	r2, r1, #94208
	stm	r3, {r0, r1, r2}
	add	r5, r1, #96256
	ldr	r0, [sp, #240]                  @ 4-byte Reload
	str	r0, [sp, #12]
	ldr	r0, [sp, #272]                  @ 4-byte Reload
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	add	r1, r0, #68608
	ldr	r0, [sp, #268]                  @ 4-byte Reload
	str	r2, [sp, #224]                  @ 4-byte Spill
	mov	r2, r8
	str	r5, [sp, #32]
	str	r6, [sp, #8]
	str	r12, [sp, #4]
	str	lr, [sp]
	str	r1, [sp, #276]                  @ 4-byte Spill
	bl	hl_map
	lsl	r3, r6, #1
	mov	r0, #0
	mov	r1, #0
.LBB5_50:                               @ =>This Inner Loop Header: Depth=1
	udiv	r2, r0, r3
	add	r0, r0, #256
	strb	r2, [r5, r1]
	add	r1, r1, #1
	cmp	r9, r1
	bne	.LBB5_50
@ %bb.51:
	ldr	r12, [sp, #192]                 @ 4-byte Reload
	ldr	lr, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #240]                  @ 4-byte Reload
	cmp	r12, #0
	str	r3, [sp, #228]                  @ 4-byte Spill
	str	r5, [sp, #196]                  @ 4-byte Spill
	beq	.LBB5_101
@ %bb.52:
	ldr	r0, [sp, #272]                  @ 4-byte Reload
	sub	r1, r2, #1
	str	r1, [sp, #200]                  @ 4-byte Spill
	add	r0, r0, #3328
	str	r6, [sp, #260]                  @ 4-byte Spill
	add	r0, r0, #65536
	str	r0, [sp, #272]                  @ 4-byte Spill
	udiv	r0, r11, r6
	str	r0, [sp, #180]                  @ 4-byte Spill
	ldr	r0, [sp, #224]                  @ 4-byte Reload
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #164]                  @ 4-byte Spill
	udiv	r0, r4, r6
	sub	r0, r0, #1
	str	r0, [sp, #176]                  @ 4-byte Spill
	sub	r0, r10, #1
	str	r0, [sp, #204]                  @ 4-byte Spill
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	str	r0, [sp, #244]                  @ 4-byte Spill
	mov	r0, #0
	b	.LBB5_54
.LBB5_53:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r0, [sp, #244]                  @ 4-byte Reload
	ldr	r12, [sp, #192]                 @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #244]                  @ 4-byte Spill
	ldr	r0, [sp, #248]                  @ 4-byte Reload
	ldr	r2, [sp, #240]                  @ 4-byte Reload
	add	r0, r0, #1
	cmp	r0, r12
	beq	.LBB5_101
.LBB5_54:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_58 Depth 2
                                        @     Child Loop BB5_67 Depth 2
                                        @     Child Loop BB5_78 Depth 2
                                        @       Child Loop BB5_83 Depth 3
                                        @     Child Loop BB5_96 Depth 2
	str	r0, [sp, #248]                  @ 4-byte Spill
	rsb	r0, r6, r0, lsl #1
	mov	r7, #0
	mov	r1, #0
	cmn	r0, #-2147483646
	bhi	.LBB5_56
@ %bb.55:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r3, [sp, #228]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r3
	mls	r0, r1, r3, r0
	ldr	r3, [sp, #196]                  @ 4-byte Reload
	ldrb	r7, [r3, r0]
.LBB5_56:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r0, [sp, #204]                  @ 4-byte Reload
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	cmp	r1, r0
	mov	r0, #0
	movhs	r7, r0
	cmp	r7, #0
	mov	r12, r7
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	movne	r12, r2
	cmp	r6, r0
	bhi	.LBB5_53
@ %bb.57:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r0, [sp, #176]                  @ 4-byte Reload
	lsl	r4, r7, #8
	ldr	r5, [sp, #180]                  @ 4-byte Reload
	mov	r2, r10
	cmp	r1, r0
	movhs	r1, r0
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	mla	r1, r5, r1, r0
	mov	r0, #65536
	sub	r3, r0, r7, lsl #8
	mov	r7, #0
.LBB5_58:                               @   Parent Loop BB5_54 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r1]
	subs	r5, r5, #1
	ldrb	r6, [r1, r12]
	add	r1, r1, #1
	mul	r0, r3, r0
	mla	r0, r4, r6, r0
	orr	r7, r7, r0, lsr #8
	lsr	r0, r0, #8
	strh	r0, [r2], #2
	bne	.LBB5_58
@ %bb.59:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r6, [sp, #260]                  @ 4-byte Reload
	cmp	r7, #0
	beq	.LBB5_53
@ %bb.60:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r7, [sp, #268]                  @ 4-byte Reload
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	ldr	r5, [sp, #248]                  @ 4-byte Reload
	ldr	r1, [r7, #16]
	add	r2, r5, r0
	ldr	r0, [r7]
	ldr	r3, [r7, #20]
	cmp	r3, #1
	bne	.LBB5_62
@ %bb.61:                               @   in Loop: Header=BB5_54 Depth=1
	mul	r2, r1, r2
	ldr	r3, [r7, #4]
	add	r2, r3, r2
	b	.LBB5_64
.LBB5_62:                               @   in Loop: Header=BB5_54 Depth=1
	mov	r3, #0
	tst	r5, #1
	bne	.LBB5_65
@ %bb.63:                               @   in Loop: Header=BB5_54 Depth=1
	lsr	r2, r2, #1
	ldr	r3, [r7, #4]
	mla	r2, r1, r2, r3
.LBB5_64:                               @   in Loop: Header=BB5_54 Depth=1
	add	r3, r2, r8
.LBB5_65:                               @   in Loop: Header=BB5_54 Depth=1
	cmp	lr, #0
	beq	.LBB5_53
@ %bb.66:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r2, [sp, #244]                  @ 4-byte Reload
	add	r0, r0, r8
	mov	r11, #0
	mla	r12, r1, r2, r0
	ldr	r0, [sp, #168]                  @ 4-byte Reload
	mov	r1, #2
.LBB5_67:                               @   Parent Loop BB5_54 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r7, [r12, r11]
	ldr	r2, [sp, #276]                  @ 4-byte Reload
	ldrb	r5, [r10, #1]
	ldrb	r2, [r2, r7]
	cmp	r5, r2
	bls	.LBB5_73
@ %bb.68:                               @   in Loop: Header=BB5_67 Depth=2
	ldr	r4, [sp, #272]                  @ 4-byte Reload
	sub	r2, r5, r2
	ldrb	r4, [r4, r2]
	cmp	r4, #0
	beq	.LBB5_73
@ %bb.69:                               @   in Loop: Header=BB5_67 Depth=2
	cmp	r3, #0
	beq	.LBB5_72
@ %bb.70:                               @   in Loop: Header=BB5_67 Depth=2
	ands	r2, r11, #1
	bne	.LBB5_72
@ %bb.71:                               @   in Loop: Header=BB5_67 Depth=2
	mov	r2, r3
	ldr	r5, [sp, #252]                  @ 4-byte Reload
	ldrb	r6, [r2, r11]!
	sub	r5, r5, r6
	mul	r5, r5, r4
	add	r5, r5, #128
	add	r6, r6, r5, lsr #8
	strb	r6, [r2]
	ldrb	r6, [r2, #1]
	ldr	r5, [sp, #256]                  @ 4-byte Reload
	sub	r5, r5, r6
	mul	r5, r5, r4
	add	r5, r5, #128
	add	r6, r6, r5, lsr #8
	strb	r6, [r2, #1]
	ldr	r6, [sp, #260]                  @ 4-byte Reload
.LBB5_72:                               @   in Loop: Header=BB5_67 Depth=2
	ldr	r5, [sp, #264]                  @ 4-byte Reload
	eor	r2, r7, #255
	mul	r2, r2, r5
	mul	r2, r2, r4
	add	r2, r2, #32768
	add	r2, r7, r2, lsr #16
	strb	r2, [r12, r11]
.LBB5_73:                               @   in Loop: Header=BB5_67 Depth=2
	add	r11, r11, #1
	add	r0, r0, #2
	cmp	r11, lr
	bhs	.LBB5_75
@ %bb.74:                               @   in Loop: Header=BB5_67 Depth=2
	add	r2, r1, #2
	cmp	r1, r6
	mov	r1, r2
	blo	.LBB5_67
.LBB5_75:                               @   in Loop: Header=BB5_54 Depth=1
	cmp	r11, lr
	bhs	.LBB5_53
@ %bb.76:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r2, [sp, #228]                  @ 4-byte Reload
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	udiv	r4, r0, r2
	cmp	r4, r1
	bhs	.LBB5_92
@ %bb.77:                               @   in Loop: Header=BB5_54 Depth=1
	mls	r9, r4, r2, r0
	add	r0, r3, #1
	str	r0, [sp, #220]                  @ 4-byte Spill
.LBB5_78:                               @   Parent Loop BB5_54 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_83 Depth 3
	add	r1, r10, r4, lsl #1
	add	r4, r4, #1
	sub	r0, r2, r9
	add	r0, r0, #1
	ldrh	r7, [r1]
	add	r1, r10, r4, lsl #1
	str	r0, [sp, #232]                  @ 4-byte Spill
	add	r0, r11, r0, lsr #1
	ldrh	r1, [r1]
	cmp	r0, lr
	movhs	r0, lr
	orrs	r2, r1, r7
	beq	.LBB5_88
@ %bb.79:                               @   in Loop: Header=BB5_78 Depth=2
	cmp	r11, r0
	bhs	.LBB5_89
@ %bb.80:                               @   in Loop: Header=BB5_78 Depth=2
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	sub	r0, r0, r9
	add	r10, r11, r0, lsr #1
	ldr	r0, [sp, #196]                  @ 4-byte Reload
	cmp	lr, r10
	movlo	r10, lr
	add	lr, r0, r9
	b	.LBB5_83
.LBB5_81:                               @   in Loop: Header=BB5_83 Depth=3
	ldr	r5, [sp, #264]                  @ 4-byte Reload
	eor	r2, r8, #255
	mul	r2, r2, r5
	mul	r0, r2, r0
	add	r0, r0, #32768
	add	r0, r8, r0, lsr #16
	strb	r0, [r12, r11]
.LBB5_82:                               @   in Loop: Header=BB5_83 Depth=3
	add	r11, r11, #1
	cmp	r10, r11
	beq	.LBB5_90
.LBB5_83:                               @   Parent Loop BB5_54 Depth=1
                                        @     Parent Loop BB5_78 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r0, [lr], #2
	ldrb	r8, [r12, r11]
	mul	r2, r0, r1
	rsb	r0, r0, #256
	mla	r0, r0, r7, r2
	ldr	r2, [sp, #276]                  @ 4-byte Reload
	ldrb	r2, [r2, r8]
	cmp	r2, r0, lsr #16
	bhs	.LBB5_82
@ %bb.84:                               @   in Loop: Header=BB5_83 Depth=3
	lsr	r0, r0, #16
	sub	r0, r0, r2
	ldr	r2, [sp, #272]                  @ 4-byte Reload
	ldrb	r0, [r2, r0]
	cmp	r0, #0
	beq	.LBB5_82
@ %bb.85:                               @   in Loop: Header=BB5_83 Depth=3
	cmp	r3, #0
	beq	.LBB5_81
@ %bb.86:                               @   in Loop: Header=BB5_83 Depth=3
	ands	r2, r11, #1
	bne	.LBB5_81
@ %bb.87:                               @   in Loop: Header=BB5_83 Depth=3
	ldr	r2, [sp, #220]                  @ 4-byte Reload
	ldr	r6, [sp, #256]                  @ 4-byte Reload
	ldrb	r5, [r2, r11]!
	sub	r6, r6, r5
	mul	r6, r6, r0
	add	r6, r6, #128
	add	r5, r5, r6, lsr #8
	strb	r5, [r2]
	ldrb	r5, [r2, #-1]
	ldr	r6, [sp, #252]                  @ 4-byte Reload
	sub	r6, r6, r5
	mul	r6, r6, r0
	add	r6, r6, #128
	add	r5, r5, r6, lsr #8
	ldr	r6, [sp, #260]                  @ 4-byte Reload
	strb	r5, [r2, #-1]
	b	.LBB5_81
.LBB5_88:                               @   in Loop: Header=BB5_78 Depth=2
	mov	r11, r0
.LBB5_89:                               @   in Loop: Header=BB5_78 Depth=2
	cmp	r11, lr
	blo	.LBB5_91
	b	.LBB5_53
.LBB5_90:                               @   in Loop: Header=BB5_78 Depth=2
	mov	r11, r10
	ldr	lr, [sp, #216]                  @ 4-byte Reload
	ldr	r8, [sp, #212]                  @ 4-byte Reload
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	cmp	r11, lr
	bhs	.LBB5_53
.LBB5_91:                               @   in Loop: Header=BB5_78 Depth=2
	ldr	r1, [sp, #232]                  @ 4-byte Reload
	ldr	r2, [sp, #228]                  @ 4-byte Reload
	bic	r1, r1, #1
	sub	r0, r9, r2
	add	r9, r0, r1
	ldr	r0, [sp, #200]                  @ 4-byte Reload
	cmp	r4, r0
	blo	.LBB5_78
.LBB5_92:                               @   in Loop: Header=BB5_54 Depth=1
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	ldrh	r0, [r0]
	cmp	r0, #256
	blo	.LBB5_53
@ %bb.93:                               @   in Loop: Header=BB5_54 Depth=1
	lsr	r0, r0, #8
	b	.LBB5_96
.LBB5_94:                               @   in Loop: Header=BB5_96 Depth=2
	ldr	r4, [sp, #264]                  @ 4-byte Reload
	eor	r2, r1, #255
	mul	r2, r2, r4
	mul	r2, r2, r7
	add	r2, r2, #32768
	add	r1, r1, r2, lsr #16
	strb	r1, [r12, r11]
.LBB5_95:                               @   in Loop: Header=BB5_96 Depth=2
	add	r11, r11, #1
	cmp	lr, r11
	beq	.LBB5_53
.LBB5_96:                               @   Parent Loop BB5_54 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r12, r11]
	ldr	r2, [sp, #276]                  @ 4-byte Reload
	ldrb	r2, [r2, r1]
	cmp	r0, r2
	bls	.LBB5_95
@ %bb.97:                               @   in Loop: Header=BB5_96 Depth=2
	ldr	r4, [sp, #272]                  @ 4-byte Reload
	sub	r2, r0, r2
	ldrb	r7, [r4, r2]
	cmp	r7, #0
	beq	.LBB5_95
@ %bb.98:                               @   in Loop: Header=BB5_96 Depth=2
	cmp	r3, #0
	beq	.LBB5_94
@ %bb.99:                               @   in Loop: Header=BB5_96 Depth=2
	ands	r2, r11, #1
	bne	.LBB5_94
@ %bb.100:                              @   in Loop: Header=BB5_96 Depth=2
	mov	r2, r3
	ldr	r4, [sp, #252]                  @ 4-byte Reload
	ldrb	r6, [r2, r11]!
	sub	r5, r4, r6
	ldr	r4, [sp, #256]                  @ 4-byte Reload
	mul	r5, r5, r7
	add	r5, r5, #128
	add	r6, r6, r5, lsr #8
	strb	r6, [r2]
	ldrb	r6, [r2, #1]
	sub	r5, r4, r6
	mul	r5, r5, r7
	add	r5, r5, #128
	add	r6, r6, r5, lsr #8
	strb	r6, [r2, #1]
	ldr	r6, [sp, #260]                  @ 4-byte Reload
	b	.LBB5_94
.LBB5_101:
	ldr	r11, [sp, #568]
	mov	r0, #0
	str	r0, [sp, #188]                  @ 4-byte Spill
	cmp	r11, #0
	movwne	r11, #1
	beq	.LBB5_112
@ %bb.102:
                                        @ implicit-def: $r0
	ldr	r7, [sp, #184]                  @ 4-byte Reload
                                        @ kill: killed $r0
                                        @ implicit-def: $r8
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r10, [sp, #268]                 @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
	ldr	r1, [r7, #8]
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	cmp	r1, #0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	beq	.LBB5_114
@ %bb.103:
	ldr	r0, [r7, #48]
	sub	r9, r1, #1
	mov	r7, #2
	movw	r3, #10000
	add	r2, r0, #3584
                                        @ implicit-def: $r8
	add	r11, r2, #65536
	mov	r2, #4
	str	r2, [sp, #196]                  @ 4-byte Spill
	movw	r2, #20000
.LBB5_104:                              @ =>This Inner Loop Header: Depth=1
	mov	r5, r7
	add	r7, lr, r7
	sub	r7, r7, #1
	udiv	r4, r7, r5
	add	r7, r12, r5
	sub	r7, r7, #1
	str	r4, [sp, #172]                  @ 4-byte Spill
	udiv	r6, r7, r5
	mul	r7, r6, r4
	cmp	r7, #94208
	mov	r7, #0
	movwls	r7, #1
	cmp	r4, #1024
	mov	r4, #0
	movwls	r4, #1
	and	r7, r4, r7
	cmp	r6, #2048
	mov	r4, #0
	movwls	r4, #1
	ands	r4, r4, r7
	str	r4, [sp, #188]                  @ 4-byte Spill
	bne	.LBB5_106
@ %bb.105:                              @   in Loop: Header=BB5_104 Depth=1
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	add	r7, r5, #1
	add	r2, r2, r3
	cmp	r7, #65
	add	r4, r4, #2
	str	r4, [sp, #196]                  @ 4-byte Spill
                                        @ implicit-def: $r4
                                        @ kill: killed $r4
                                        @ implicit-def: $r4
                                        @ kill: killed $r4
                                        @ implicit-def: $r4
                                        @ kill: killed $r4
                                        @ implicit-def: $r4
                                        @ kill: killed $r4
	bne	.LBB5_104
	b	.LBB5_111
.LBB5_106:
	add	r1, r11, r1, lsl #1
	cmp	lr, r12
	mov	r3, r12
	mov	r7, #2
	ldrh	r1, [r1, #4]
	movhi	r3, lr
	mov	r4, #256
	str	r5, [sp, #124]                  @ 4-byte Spill
	mul	r1, r3, r1
	mvn	r3, #0
	lsl	r1, r1, #4
	udiv	r1, r1, r2
	mul	r2, r1, r1
	ldr	r1, [sp, #184]                  @ 4-byte Reload
	ldr	r1, [r1, #52]
	str	r1, [sp, #96]                   @ 4-byte Spill
	mov	r1, #1
.LBB5_107:                              @ =>This Inner Loop Header: Depth=1
	mul	r5, r4, r7
	subs	r5, r5, r2
	mlsls	r5, r4, r7, r2
	add	r4, r4, #256
	cmp	r5, r3
	sublo	r1, r7, #1
	add	r7, r7, #1
	movlo	r3, r5
	cmp	r7, #66
	bne	.LBB5_107
@ %bb.108:
	ldr	r4, [sp, #96]                   @ 4-byte Reload
	add	r0, r0, r9, lsl #8
	str	r1, [sp, #20]
	add	r0, r0, #1536
	add	r2, r4, #96256
	ldr	r1, [sp, #172]                  @ 4-byte Reload
	str	r2, [sp, #104]                  @ 4-byte Spill
	str	r2, [sp, #32]
	add	r2, r4, #94208
	str	r1, [sp, #12]
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	str	r2, [sp, #152]                  @ 4-byte Spill
	str	r2, [sp, #28]
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	str	r1, [sp, #8]
	add	r1, r0, #65536
	mov	r0, r10
	str	r4, [sp, #24]
	str	r6, [sp, #16]
	str	r12, [sp, #4]
	str	lr, [sp]
	bl	hl_map
	mov	r0, r4
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	lsl	r12, r9, #8
	mov	r1, #0
	mov	r2, #96256
	mov	r3, #0
.LBB5_109:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r0, r3
	udiv	r5, r1, r4
	add	r3, r3, #1
	add	r1, r1, #256
	cmp	r4, r3
	strb	r5, [r7, r2]
	bne	.LBB5_109
@ %bb.110:
	ldr	r0, [sp, #184]                  @ 4-byte Reload
	ldr	lr, [sp, #216]                  @ 4-byte Reload
	ldr	r5, [sp, #124]                  @ 4-byte Reload
	ldr	r1, [r0, #48]
	add	r0, r1, r12
	ldr	r12, [sp, #192]                 @ 4-byte Reload
	add	r0, r0, #2304
	add	r8, r0, #65536
	add	r0, r11, r9, lsl #1
	ldrh	r0, [r0]
	str	r0, [sp, #92]                   @ 4-byte Spill
.LBB5_111:
	mov	r11, #1
	sub	r0, r6, #1
	str	r5, [sp, #124]                  @ 4-byte Spill
	str	r0, [sp, #112]                  @ 4-byte Spill
	b	.LBB5_113
.LBB5_112:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r8
	ldr	r10, [sp, #268]                 @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
.LBB5_113:
	ldr	r7, [sp, #184]                  @ 4-byte Reload
.LBB5_114:
	ldr	r3, [r7, #104]
	mov	r0, #0
	mov	r9, r8
	str	r0, [sp, #168]                  @ 4-byte Spill
	cmp	r3, #0
	str	r8, [sp, #204]                  @ 4-byte Spill
	str	r3, [sp, #164]                  @ 4-byte Spill
	beq	.LBB5_122
@ %bb.115:
	mul	r0, r12, r12
	mov	r1, lr
	movw	r4, #0
	movt	r4, #4092
	and	r8, r1, #1
	add	r6, r8, r1, lsr #1
	cmp	r6, #4096
	ubfx	lr, r0, #9, #22
	mul	r0, r1, r1
	ubfx	r0, r0, #9, #22
	udiv	r0, r4, r0
	str	r0, [sp, #200]                  @ 4-byte Spill
	ldr	r0, [r7, #48]
	add	r0, r0, r3, lsl #11
	add	r0, r0, #1568
	add	r5, r0, #65536
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	add	r0, r12, r0, lsl #1
	mov	r12, #0
	rsb	r3, r0, #0
	mov	r0, #0
	movwls	r0, #1
	and	r0, r11, r0
	cmp	r0, #1
	bne	.LBB5_123
@ %bb.116:
	ldr	r7, [r7, #52]
	cmp	r6, #0
	ldr	r12, [sp, #200]                 @ 4-byte Reload
	add	r9, r7, #98304
	str	r3, [sp, #276]                  @ 4-byte Spill
	str	r5, [sp, #220]                  @ 4-byte Spill
	beq	.LBB5_119
@ %bb.117:
	ldr	r0, [sp, #216]                  @ 4-byte Reload
	movw	r1, #1023
	mov	r5, r9
	rsb	r4, r0, #1
.LBB5_118:                              @ =>This Inner Loop Header: Depth=1
	mul	r2, r4, r4
	add	r4, r4, #4
	umull	r2, r0, r2, r12
	lsr	r2, r2, #28
	orr	r0, r2, r0, lsl #4
	cmp	r0, r1
	movhs	r0, r1
	subs	r6, r6, #1
	strh	r0, [r5], #2
	bne	.LBB5_118
.LBB5_119:
	add	r12, r7, #107520
	ldr	r5, [sp, #220]                  @ 4-byte Reload
	mov	r0, #0
	movw	r1, #1023
	mov	r4, r12
	str	r9, [sp, #520]
.LBB5_120:                              @ =>This Inner Loop Header: Depth=1
	cmp	r0, r1
	movw	r2, #1023
	movlo	r2, r0
	add	r0, r0, #1
	add	r2, r5, r2, lsl #1
	cmp	r0, #2048
	ldrh	r2, [r2]
	strh	r2, [r4], #2
	bne	.LBB5_120
@ %bb.121:
	ldr	r9, [sp, #204]                  @ 4-byte Reload
	movw	r4, #0
	ldr	r7, [sp, #184]                  @ 4-byte Reload
	add	r0, sp, #516
	ldr	r3, [sp, #276]                  @ 4-byte Reload
	movt	r4, #4092
	b	.LBB5_124
.LBB5_122:
	mov	r0, #1
                                        @ implicit-def: $r5
	str	r0, [sp, #136]                  @ 4-byte Spill
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	mov	r0, #0
	str	r0, [sp, #132]                  @ 4-byte Spill
	b	.LBB5_125
.LBB5_123:
	add	r0, sp, #520
.LBB5_124:
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	str	r12, [r0]
	add	r0, r3, #1
	add	r2, r1, r2, lsl #1
	str	r2, [sp, #272]                  @ 4-byte Spill
	udiv	r2, r4, lr
	mov	lr, r1
	lsr	r1, r1, #1
	str	r0, [sp, #136]                  @ 4-byte Spill
	eor	r0, r8, #1
	str	r2, [sp, #132]                  @ 4-byte Spill
	str	r1, [sp, #228]                  @ 4-byte Spill
	str	r0, [sp, #128]                  @ 4-byte Spill
.LBB5_125:
	ldr	r8, [r7, #12]
	str	r5, [sp, #220]                  @ 4-byte Spill
	cmp	r8, #0
	beq	.LBB5_129
@ %bb.126:
	ldr	r12, [r7, #20]
	movw	r0, #2100
	sub	r0, r12, r0
	cmn	r0, #100
	blo	.LBB5_129
@ %bb.127:
	ldr	r2, [r7, #24]
	sub	r0, r2, #13
	cmn	r0, #12
	ldrhs	r6, [r7, #28]
	subhs	r0, r6, #32
	cmnhs	r0, #31
	blo	.LBB5_129
@ %bb.128:
	ldr	r0, [r7, #32]
	cmp	r0, #23
	ldrls	r3, [r7, #36]
	cmpls	r3, #59
	bls	.LBB5_258
.LBB5_129:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
.LBB5_130:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
.LBB5_131:
	ldr	r2, [sp, #184]                  @ 4-byte Reload
	ldr	r1, [r2, #4]
	cmp	r1, #0
	mov	r0, r1
	movwne	r0, #1
	and	r0, r11, r0
	str	r0, [sp, #160]                  @ 4-byte Spill
	cmp	r0, #1
	bne	.LBB5_135
@ %bb.132:
	ldr	r0, [r2, #48]
	ldr	r3, [r2, #52]
	add	r1, r0, r1, lsl #9
	ldr	r6, [sp, #192]                  @ 4-byte Reload
	ldr	r5, [sp, #148]                  @ 4-byte Reload
	add	r2, r1, #65024
	add	r1, r3, #106496
	mov	r3, #0
.LBB5_133:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r2, r3
	ldrsh	r7, [r7]
	mul	r7, r5, r7
	str	r7, [r1, r3, lsl #1]
	add	r3, r3, #2
	cmp	r3, #512
	bne	.LBB5_133
@ %bb.134:
	ldr	r2, [sp, #156]                  @ 4-byte Reload
	add	r3, sp, #280
	stm	r3, {r0, r1, r2}
	mov	r7, r9
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	b	.LBB5_136
.LBB5_135:
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	mov	r7, r9
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	cmp	r0, #0
	ldr	r6, [sp, #192]                  @ 4-byte Reload
	movwne	r0, #1
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	orr	r0, r1, r0
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	orr	r0, r0, r1
	cmp	r0, #1
	bne	.LBB5_257
.LBB5_136:
	ldr	r11, [sp, #168]                 @ 4-byte Reload
	mov	r9, r6
	ldr	r0, [sp, #240]                  @ 4-byte Reload
	cmp	r11, #0
	ldr	r1, [sp, #276]                  @ 4-byte Reload
	mov	r8, r11
	subne	r11, r0, r2
	ldr	r0, [sp, #244]                  @ 4-byte Reload
	subne	r8, r1, r2
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	mov	r1, r6
	subne	r9, r0, r3
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	subne	r1, r0, r3
	cmp	r6, #0
	str	r1, [sp, #140]                  @ 4-byte Spill
	beq	.LBB5_257
@ %bb.137:
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	mov	r4, #0
	ldr	r3, [sp, #228]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	cmp	r0, #0
	movwne	r0, #1
	ldr	r5, [sp, #272]                  @ 4-byte Reload
	cmp	r1, #0
	add	r6, r2, r3, lsl #1
	movwne	r1, #1
	and	r0, r1, r0
	str	r0, [sp, #76]                   @ 4-byte Spill
	rsb	r0, r5, r6, lsl #1
	add	r0, r0, #1
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	str	r6, [sp, #48]                   @ 4-byte Spill
	mul	r0, r0, r0
	str	r8, [sp, #184]                  @ 4-byte Spill
	str	r11, [sp, #180]                 @ 4-byte Spill
	str	r9, [sp, #176]                  @ 4-byte Spill
	umull	r0, r1, r0, r1
	lsr	r0, r0, #28
	orr	r0, r0, r1, lsl #4
	str	r0, [sp, #56]                   @ 4-byte Spill
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	sub	r1, r0, #1
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	str	r1, [sp, #108]                  @ 4-byte Spill
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #40]                   @ 4-byte Spill
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	cmp	r0, r9
	mov	r0, #0
	movwlo	r0, #1
	and	r0, r1, r0
	str	r0, [sp, #116]                  @ 4-byte Spill
	rsb	r0, r5, r2, lsl #1
	add	r0, r0, #1
	str	r0, [sp, #64]                   @ 4-byte Spill
	sub	r0, r6, #1
	str	r0, [sp, #84]                   @ 4-byte Spill
	ldr	r0, [sp, #520]
	str	r0, [sp, #148]                  @ 4-byte Spill
	add	r0, r0, r3, lsl #1
	str	r0, [sp, #72]                   @ 4-byte Spill
	sub	r0, r0, #2
	str	r0, [sp, #60]                   @ 4-byte Spill
	lsl	r0, r3, #2
	add	r0, r0, r2, lsl #1
	sub	r0, r0, r5
	sub	r0, r0, #3
	str	r0, [sp, #52]                   @ 4-byte Spill
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #88]                   @ 4-byte Spill
	ldr	r0, [sp, #240]                  @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #232]                  @ 4-byte Spill
	add	r0, r2, #1
	str	r0, [sp, #68]                   @ 4-byte Spill
	sub	r0, r9, #1
	str	r0, [sp, #156]                  @ 4-byte Spill
	lsl	r0, r3, #1
	str	r0, [sp, #44]                   @ 4-byte Spill
	ldr	r0, [sp, #516]
	str	r0, [sp, #120]                  @ 4-byte Spill
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	str	r0, [sp, #224]                  @ 4-byte Spill
	b	.LBB5_139
.LBB5_138:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #224]                  @ 4-byte Reload
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	add	r0, r0, #1
	ldr	r7, [sp, #204]                  @ 4-byte Reload
	str	r0, [sp, #224]                  @ 4-byte Spill
	add	r4, r4, #1
	ldr	r0, [sp, #192]                  @ 4-byte Reload
	cmp	r4, r0
	beq	.LBB5_257
.LBB5_139:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_144 Depth 2
                                        @     Child Loop BB5_148 Depth 2
                                        @     Child Loop BB5_159 Depth 2
                                        @       Child Loop BB5_162 Depth 3
                                        @       Child Loop BB5_167 Depth 3
                                        @     Child Loop BB5_173 Depth 2
                                        @     Child Loop BB5_175 Depth 2
                                        @     Child Loop BB5_153 Depth 2
                                        @     Child Loop BB5_193 Depth 2
                                        @     Child Loop BB5_210 Depth 2
                                        @     Child Loop BB5_181 Depth 2
                                        @     Child Loop BB5_219 Depth 2
                                        @     Child Loop BB5_199 Depth 2
                                        @     Child Loop BB5_235 Depth 2
                                        @     Child Loop BB5_187 Depth 2
                                        @     Child Loop BB5_227 Depth 2
                                        @     Child Loop BB5_246 Depth 2
                                        @       Child Loop BB5_251 Depth 3
                                        @     Child Loop BB5_256 Depth 2
	ldr	r0, [r10]
	str	r0, [sp, #260]                  @ 4-byte Spill
	ldr	r0, [r10, #16]
	str	r0, [sp, #264]                  @ 4-byte Spill
	ldr	r0, [sp, #188]                  @ 4-byte Reload
	str	r4, [sp, #236]                  @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB5_176
@ %bb.140:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r8, [sp, #124]                  @ 4-byte Reload
	mov	r3, #0
	mov	r1, #0
	rsb	r0, r8, r4, lsl #1
	cmn	r0, #-2147483646
	bhi	.LBB5_142
@ %bb.141:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r2
	mls	r0, r1, r2, r0
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	ldrb	r3, [r2, r0]
.LBB5_142:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	ldr	lr, [sp, #216]                  @ 4-byte Reload
	cmp	r1, r0
	movhs	r1, r0
	mov	r0, #0
	movhs	r3, r0
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	cmp	r3, #0
	mov	r12, r3
	movne	r12, r0
	cmp	r0, #0
	beq	.LBB5_151
@ %bb.143:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r5, [sp, #172]                  @ 4-byte Reload
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r6, [sp, #152]                  @ 4-byte Reload
	mla	r1, r1, r5, r0
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	mul	r2, r3, r0
	rsb	r3, r3, #256
	mul	r7, r3, r0
	mov	r3, #0
.LBB5_144:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r1]
	subs	r5, r5, #1
	ldrb	r4, [r1, r12]
	add	r1, r1, #1
	mul	r0, r7, r0
	mla	r0, r2, r4, r0
	orr	r3, r3, r0, lsr #8
	lsr	r0, r0, #8
	strh	r0, [r6], #2
	bne	.LBB5_144
@ %bb.145:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r7, [sp, #204]                  @ 4-byte Reload
	cmp	r3, #0
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	beq	.LBB5_151
@ %bb.146:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_154
@ %bb.147:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #212]                  @ 4-byte Reload
	mov	r3, #1
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	mov	r12, #128
	ldr	r2, [sp, #264]                  @ 4-byte Reload
	mov	r4, r7
	add	r0, r1, r0
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	ldr	r5, [sp, #152]                  @ 4-byte Reload
	mla	r1, r2, r1, r0
	mov	r0, #0
.LBB5_148:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r1, r0]
	ldrb	r6, [r5, #1]
	eor	r7, r2, #255
	smlabb	r7, r7, r6, r12
	add	r7, r4, r7, lsr #8
	ldrb	r2, [r7, r2]
	strb	r2, [r1, r0]
	add	r0, r0, #1
	add	r2, r3, #2
	cmp	r0, lr
	bhs	.LBB5_150
@ %bb.149:                              @   in Loop: Header=BB5_148 Depth=2
	add	r3, r3, #1
	cmp	r3, r8
	mov	r3, r2
	blo	.LBB5_148
.LBB5_150:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	cmp	r0, lr
	blo	.LBB5_156
	b	.LBB5_176
.LBB5_151:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	lr, #0
	beq	.LBB5_176
@ %bb.152:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #212]                  @ 4-byte Reload
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	ldr	r2, [sp, #264]                  @ 4-byte Reload
	add	r0, r1, r0
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	mla	r0, r2, r1, r0
	ldr	r1, [sp, #216]                  @ 4-byte Reload
.LBB5_153:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r0]
	subs	r1, r1, #1
	ldrb	r2, [r7, r2]
	strb	r2, [r0], #1
	bne	.LBB5_153
	b	.LBB5_176
.LBB5_154:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	lr, #0
	beq	.LBB5_176
@ %bb.155:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, #0
	mov	r2, #1
.LBB5_156:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB5_176
@ %bb.157:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	sub	r1, r2, r1
	ldr	r2, [sp, #108]                  @ 4-byte Reload
	udiv	lr, r1, r4
	ldr	r3, [sp, #260]                  @ 4-byte Reload
	cmp	lr, r2
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	add	r3, r3, r2
	str	r3, [sp, #272]                  @ 4-byte Spill
	bhs	.LBB5_171
@ %bb.158:                              @   in Loop: Header=BB5_139 Depth=1
	mls	r10, lr, r4, r1
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	ldr	r2, [sp, #264]                  @ 4-byte Reload
	mla	r8, r2, r1, r3
.LBB5_159:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_162 Depth 3
                                        @       Child Loop BB5_167 Depth 3
	sub	r1, r4, r10
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	add	r9, r1, #1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r11, r0, r9, lsr #1
	cmp	r11, r1
	movhs	r11, r1
	add	r1, r2, lr, lsl #1
	add	lr, lr, #1
	ldrh	r1, [r1]
	add	r3, r2, lr, lsl #1
	ldrh	r3, [r3]
	orrs	r7, r3, r1
	beq	.LBB5_165
@ %bb.160:                              @   in Loop: Header=BB5_159 Depth=2
	cmp	r0, r11
	bhs	.LBB5_164
@ %bb.161:                              @   in Loop: Header=BB5_159 Depth=2
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	sub	r7, r3, r1
	ldr	r12, [sp, #204]                 @ 4-byte Reload
	add	r3, r8, r0
	sub	r0, r0, r11
	add	r5, r2, r10
	lsl	r1, r1, #8
.LBB5_162:                              @   Parent Loop BB5_139 Depth=1
                                        @     Parent Loop BB5_159 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r2, [r5], #2
	adds	r0, r0, #1
	ldrb	r4, [r3]
	mla	r2, r7, r2, r1
	eor	r6, r4, #255
	lsr	r2, r2, #16
	mul	r2, r2, r6
	add	r2, r2, #128
	add	r2, r12, r2, lsr #8
	ldrb	r2, [r2, r4]
	strb	r2, [r3], #1
	blo	.LBB5_162
@ %bb.163:                              @   in Loop: Header=BB5_159 Depth=2
	mov	r0, r11
.LBB5_164:                              @   in Loop: Header=BB5_159 Depth=2
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	b	.LBB5_169
.LBB5_165:                              @   in Loop: Header=BB5_159 Depth=2
	ldr	r2, [sp, #204]                  @ 4-byte Reload
	cmp	r0, r11
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	bhs	.LBB5_169
@ %bb.166:                              @   in Loop: Header=BB5_159 Depth=2
	add	r1, r8, r0
	sub	r0, r0, r11
.LBB5_167:                              @   Parent Loop BB5_139 Depth=1
                                        @     Parent Loop BB5_159 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r3, [r1]
	adds	r0, r0, #1
	ldrb	r3, [r2, r3]
	strb	r3, [r1], #1
	blo	.LBB5_167
@ %bb.168:                              @   in Loop: Header=BB5_159 Depth=2
	mov	r0, r11
.LBB5_169:                              @   in Loop: Header=BB5_159 Depth=2
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB5_176
@ %bb.170:                              @   in Loop: Header=BB5_159 Depth=2
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	bic	r3, r9, #1
	sub	r1, r10, r4
	add	r10, r1, r3
	ldr	r1, [sp, #108]                  @ 4-byte Reload
	cmp	lr, r1
	blo	.LBB5_159
.LBB5_171:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	ldr	r3, [sp, #264]                  @ 4-byte Reload
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	mla	r2, r3, r2, r0
	ldrh	r1, [r1]
	lsrs	r1, r1, #8
	beq	.LBB5_174
@ %bb.172:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	ldr	r6, [sp, #204]                  @ 4-byte Reload
	sub	r0, r3, r0
	ldr	r3, [sp, #272]                  @ 4-byte Reload
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	add	r2, r3, r2
.LBB5_173:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r2]
	mov	r5, #128
	subs	r0, r0, #1
	eor	r7, r3, #255
	smlabb	r7, r7, r1, r5
	add	r7, r6, r7, lsr #8
	ldrb	r3, [r7, r3]
	strb	r3, [r2], #1
	bne	.LBB5_173
	b	.LBB5_176
.LBB5_174:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #272]                  @ 4-byte Reload
	ldr	r3, [sp, #204]                  @ 4-byte Reload
	add	r1, r1, r2
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	sub	r0, r2, r0
.LBB5_175:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r1]
	subs	r0, r0, #1
	ldrb	r2, [r3, r2]
	strb	r2, [r1], #1
	bne	.LBB5_175
.LBB5_176:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	add	r10, sp, #280
	add	r0, r4, r0
	str	r0, [sp, #272]                  @ 4-byte Spill
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_237
@ %bb.177:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #272]                  @ 4-byte Reload
	ldr	r0, [sp, #136]                  @ 4-byte Reload
	ldr	r1, [sp, #132]                  @ 4-byte Reload
	add	r0, r0, r2, lsl #1
	mul	r0, r0, r0
	umull	r0, r1, r0, r1
	lsr	r0, r0, #28
	orr	r8, r0, r1, lsl #4
	movw	r0, #1023
	cmp	r8, r0
	movhs	r8, r0
	ldr	r0, [sp, #268]                  @ 4-byte Reload
	ldr	r12, [r0, #16]
	ldr	r1, [r0, #20]
	ldr	r6, [r0]
	ldr	r4, [r0, #4]
	lsr	r0, r2, #1
	mul	r11, r12, r0
	cmp	r1, #1
	sub	r1, r1, #1
	muleq	r11, r12, r2
	clz	r1, r1
	mla	r0, r12, r2, r6
	ldr	r2, [sp, #236]                  @ 4-byte Reload
	lsr	r1, r1, #5
	add	r5, r4, r11
	str	r0, [sp, #256]                  @ 4-byte Spill
	mov	r0, #1
	bic	r2, r0, r2
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	orr	r1, r2, r1
	cmp	r0, #0
	beq	.LBB5_184
@ %bb.178:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r3, [sp, #228]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB5_191
@ %bb.179:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	r3, #0
	str	r4, [sp, #252]                  @ 4-byte Spill
	beq	.LBB5_203
@ %bb.180:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r1, r6, r0
	str	r5, [sp, #100]                  @ 4-byte Spill
	str	r6, [sp, #248]                  @ 4-byte Spill
	mla	r5, r12, r2, r1
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	str	r12, [sp, #80]                  @ 4-byte Spill
	add	r6, r1, r8, lsl #1
	add	r1, r4, r0
	ldr	r12, [sp, #148]                 @ 4-byte Reload
	add	r1, r1, r11
	mov	r4, #0
.LBB5_181:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r12], #2
	add	r2, r6, r2, lsl #1
	ldrh	lr, [r2]
	cmp	lr, #255
	bhi	.LBB5_212
@ %bb.182:                              @   in Loop: Header=BB5_181 Depth=2
	ldrb	r2, [r5, #-1]
	movw	r0, #32896
	ldrb	r9, [r5]
	add	r10, sp, #280
	ldr	r3, [sp, #228]                  @ 4-byte Reload
	add	r4, r4, #1
	mul	r2, lr, r2
	cmp	r3, r4
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5, #-1]
	mul	r2, lr, r9
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5]
	sub	r2, r0, lr, lsl #7
	ldrb	r7, [r1, #-1]
	add	r5, r5, #2
	ldrb	r0, [r1]
	mla	r7, r7, lr, r2
	mla	r0, r0, lr, r2
	lsr	r7, r7, #8
	strb	r7, [r1, #-1]
	lsr	r0, r0, #8
	strb	r0, [r1]
	add	r1, r1, #2
	bne	.LBB5_181
@ %bb.183:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r4, r3
	b	.LBB5_213
.LBB5_184:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	lr, [sp, #228]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB5_197
@ %bb.185:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r9, r12
	ldr	r12, [sp, #200]                 @ 4-byte Reload
	cmp	lr, #0
	str	r4, [sp, #252]                  @ 4-byte Spill
	beq	.LBB5_221
@ %bb.186:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #68]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r0, r6, r1
	str	r5, [sp, #100]                  @ 4-byte Spill
	str	r6, [sp, #248]                  @ 4-byte Spill
	mla	r5, r9, r2, r0
	add	r0, r4, r1
	ldr	r1, [sp, #64]                   @ 4-byte Reload
	add	r6, r0, r11
	mov	r4, #0
.LBB5_187:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r0, r1, r1
	umull	r0, r2, r0, r12
	lsr	r0, r0, #28
	orr	r0, r0, r2, lsl #4
	movw	r2, #1023
	add	r0, r8, r0
	cmp	r0, r2
	movhs	r0, r2
	ldr	r2, [sp, #220]                  @ 4-byte Reload
	add	r0, r2, r0, lsl #1
	ldrh	r2, [r0]
	cmp	r2, #255
	bhi	.LBB5_190
@ %bb.188:                              @   in Loop: Header=BB5_187 Depth=2
	ldrb	r0, [r5, #-1]
	add	r4, r4, #1
	ldrb	r7, [r5]
	add	r1, r1, #4
	cmp	lr, r4
	mul	r0, r2, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r5, #-1]
	mul	r0, r2, r7
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r5]
	movw	r0, #32896
	ldrb	r7, [r6, #-1]
	sub	r0, r0, r2, lsl #7
	ldrb	r3, [r6]
	add	r5, r5, #2
	mla	r7, r7, r2, r0
	mla	r0, r3, r2, r0
	lsr	r7, r7, #8
	strb	r7, [r6, #-1]
	lsr	r0, r0, #8
	strb	r0, [r6]
	add	r6, r6, #2
	bne	.LBB5_187
@ %bb.189:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r4, lr
.LBB5_190:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r6, [sp, #248]                  @ 4-byte Reload
	ldr	r5, [sp, #100]                  @ 4-byte Reload
	b	.LBB5_222
.LBB5_191:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	r3, #0
	beq	.LBB5_204
@ %bb.192:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #212]                  @ 4-byte Reload
	mov	lr, r6
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	add	r0, r6, r0
	ldr	r5, [sp, #148]                  @ 4-byte Reload
	mla	r7, r12, r1, r0
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	add	r6, r0, r8, lsl #1
	mov	r0, #0
.LBB5_193:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r5], #2
	add	r2, r6, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_196
@ %bb.194:                              @   in Loop: Header=BB5_193 Depth=2
	mov	r1, r7
	ldrb	r4, [r1, r0, lsl #1]!
	add	r0, r0, #1
	cmp	r3, r0
	mul	r4, r2, r4
	add	r4, r4, #128
	lsr	r4, r4, #8
	strb	r4, [r1]
	ldrb	r4, [r1, #1]
	mul	r2, r2, r4
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1, #1]
	bne	.LBB5_193
@ %bb.195:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, r3
.LBB5_196:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r6, lr
	b	.LBB5_205
.LBB5_197:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r5, [sp, #200]                  @ 4-byte Reload
	cmp	lr, #0
	beq	.LBB5_229
@ %bb.198:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #212]                  @ 4-byte Reload
	mov	r9, r6
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	add	r0, r6, r0
	ldr	r6, [sp, #64]                   @ 4-byte Reload
	ldr	r4, [sp, #220]                  @ 4-byte Reload
	mla	r1, r12, r1, r0
	mov	r0, #0
.LBB5_199:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r2, r6, r6
	umull	r2, r3, r2, r5
	lsr	r2, r2, #28
	orr	r2, r2, r3, lsl #4
	movw	r3, #1023
	add	r2, r8, r2
	cmp	r2, r3
	movhs	r2, r3
	add	r2, r4, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_202
@ %bb.200:                              @   in Loop: Header=BB5_199 Depth=2
	mov	r3, r1
	add	r6, r6, #4
	ldrb	r7, [r3, r0, lsl #1]!
	add	r0, r0, #1
	cmp	lr, r0
	mul	r7, r2, r7
	add	r7, r7, #128
	lsr	r7, r7, #8
	strb	r7, [r3]
	ldrb	r7, [r3, #1]
	mul	r2, r2, r7
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r3, #1]
	bne	.LBB5_199
@ %bb.201:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, lr
.LBB5_202:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r6, r9
	b	.LBB5_230
.LBB5_203:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r4, #0
	b	.LBB5_214
.LBB5_204:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, #0
.LBB5_205:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB5_208
@ %bb.206:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #72]                   @ 4-byte Reload
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	ldrh	r2, [r2]
	add	r1, r1, r8, lsl #1
	add	r1, r1, r2, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB5_237
@ %bb.207:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	ldr	r3, [sp, #256]                  @ 4-byte Reload
	add	r2, r3, r2
	ldr	r3, [sp, #44]                   @ 4-byte Reload
	ldrb	r7, [r2, r3]
	mul	r1, r1, r7
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r3]
	ldr	r3, [sp, #228]                  @ 4-byte Reload
.LBB5_208:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	r3, r0
	bls	.LBB5_237
@ %bb.209:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r1, r6, r1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r6, [sp, #228]                  @ 4-byte Reload
	mla	r1, r12, r2, r1
	ldr	r2, [sp, #120]                  @ 4-byte Reload
	add	r3, r2, r8, lsl #1
.LBB5_210:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r7], #-2
	add	r2, r3, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_237
@ %bb.211:                              @   in Loop: Header=BB5_210 Depth=2
	ldrb	r5, [r1, #-1]
	sub	r6, r6, #1
	ldrb	r4, [r1]
	cmp	r6, r0
	mul	r5, r2, r5
	mul	r2, r2, r4
	add	r5, r5, #128
	add	r2, r2, #128
	lsr	r5, r5, #8
	strb	r5, [r1, #-1]
	lsr	r2, r2, #8
	strb	r2, [r1]
	sub	r1, r1, #2
	bhi	.LBB5_210
	b	.LBB5_237
.LBB5_212:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r3, [sp, #228]                  @ 4-byte Reload
.LBB5_213:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r12, [sp, #80]                  @ 4-byte Reload
	ldr	r6, [sp, #248]                  @ 4-byte Reload
	ldr	r5, [sp, #100]                  @ 4-byte Reload
.LBB5_214:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB5_217
@ %bb.215:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	ldrh	r1, [r1]
	add	r0, r0, r8, lsl #1
	add	r0, r0, r1, lsl #1
	ldrh	r1, [r0]
	cmp	r1, #255
	bhi	.LBB5_237
@ %bb.216:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #48]                   @ 4-byte Reload
	ldr	r3, [sp, #256]                  @ 4-byte Reload
	ldrb	r0, [r3, r2]
	mul	r0, r1, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r3, r2]
	movw	r0, #32896
	sub	r0, r0, r1, lsl #7
	ldrb	r2, [r5, r2]!
	ldr	r3, [sp, #228]                  @ 4-byte Reload
	mla	r2, r2, r1, r0
	lsr	r2, r2, #8
	strb	r2, [r5]
	ldrb	r2, [r5, #1]
	mla	r0, r2, r1, r0
	lsr	r0, r0, #8
	strb	r0, [r5, #1]
.LBB5_217:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	r3, r4
	bls	.LBB5_237
@ %bb.218:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r0, r6, r1
	ldr	r7, [sp, #228]                  @ 4-byte Reload
	mla	r5, r12, r2, r0
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	add	r12, r0, r8, lsl #1
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	add	r0, r0, r1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	add	r0, r0, r11
.LBB5_219:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r1], #-2
	add	r2, r12, r2, lsl #1
	ldrh	r6, [r2]
	cmp	r6, #255
	bhi	.LBB5_237
@ %bb.220:                              @   in Loop: Header=BB5_219 Depth=2
	ldrb	r2, [r5, #-1]
	sub	r7, r7, #1
	ldrb	r3, [r5]
	cmp	r7, r4
	mul	r2, r6, r2
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5, #-1]
	mul	r2, r6, r3
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5]
	movw	r2, #32896
	ldrb	r3, [r0, #-1]
	sub	r2, r2, r6, lsl #7
	ldrb	lr, [r0]
	sub	r5, r5, #2
	mla	r3, r3, r6, r2
	mla	r2, lr, r6, r2
	lsr	r3, r3, #8
	strb	r3, [r0, #-1]
	lsr	r2, r2, #8
	strb	r2, [r0]
	sub	r0, r0, #2
	bhi	.LBB5_219
	b	.LBB5_237
.LBB5_221:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r4, #0
.LBB5_222:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB5_225
@ %bb.223:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	movw	r1, #1023
	add	r0, r8, r0
	cmp	r0, r1
	movhs	r0, r1
	ldr	r1, [sp, #220]                  @ 4-byte Reload
	add	r0, r1, r0, lsl #1
	ldrh	r1, [r0]
	cmp	r1, #255
	bhi	.LBB5_237
@ %bb.224:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #48]                   @ 4-byte Reload
	ldr	r3, [sp, #256]                  @ 4-byte Reload
	ldr	lr, [sp, #228]                  @ 4-byte Reload
	ldrb	r0, [r3, r2]
	mul	r0, r1, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r3, r2]
	movw	r0, #32896
	sub	r0, r0, r1, lsl #7
	ldrb	r2, [r5, r2]!
	mla	r2, r2, r1, r0
	lsr	r2, r2, #8
	strb	r2, [r5]
	ldrb	r2, [r5, #1]
	mla	r0, r2, r1, r0
	lsr	r0, r0, #8
	strb	r0, [r5, #1]
.LBB5_225:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	lr, r4
	bls	.LBB5_237
@ %bb.226:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r0, r6, r1
	ldr	r6, [sp, #228]                  @ 4-byte Reload
	mla	r5, r9, r2, r0
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	add	r0, r0, r1
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	add	r0, r0, r11
.LBB5_227:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r2, r1, r1
	ldr	r3, [sp, #200]                  @ 4-byte Reload
	umull	r2, r3, r2, r3
	lsr	r2, r2, #28
	orr	r2, r2, r3, lsl #4
	movw	r3, #1023
	add	r2, r8, r2
	cmp	r2, r3
	movhs	r2, r3
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	add	r2, r3, r2, lsl #1
	ldrh	r7, [r2]
	cmp	r7, #255
	bhi	.LBB5_237
@ %bb.228:                              @   in Loop: Header=BB5_227 Depth=2
	ldrb	r2, [r5, #-1]
	sub	r6, r6, #1
	ldrb	r3, [r5]
	sub	r1, r1, #4
	cmp	r6, r4
	mul	r2, r7, r2
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5, #-1]
	mul	r2, r7, r3
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r5]
	movw	r2, #32896
	ldrb	r3, [r0, #-1]
	sub	r2, r2, r7, lsl #7
	ldrb	r12, [r0]
	sub	r5, r5, #2
	mla	r3, r3, r7, r2
	mla	r2, r12, r7, r2
	lsr	r3, r3, #8
	strb	r3, [r0, #-1]
	lsr	r2, r2, #8
	strb	r2, [r0]
	sub	r0, r0, #2
	bhi	.LBB5_227
	b	.LBB5_237
.LBB5_229:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, #0
	ldr	r4, [sp, #220]                  @ 4-byte Reload
.LBB5_230:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB5_233
@ %bb.231:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	movw	r2, #1023
	add	r1, r8, r1
	cmp	r1, r2
	movhs	r1, r2
	add	r1, r4, r1, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB5_237
@ %bb.232:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	ldr	r3, [sp, #256]                  @ 4-byte Reload
	ldr	r7, [sp, #44]                   @ 4-byte Reload
	add	r2, r3, r2
	ldr	lr, [sp, #228]                  @ 4-byte Reload
	ldrb	r3, [r2, r7]
	mul	r1, r1, r3
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r7]
.LBB5_233:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	lr, r0
	bls	.LBB5_237
@ %bb.234:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	add	r1, r6, r1
	ldr	r7, [sp, #52]                   @ 4-byte Reload
	ldr	r6, [sp, #228]                  @ 4-byte Reload
	mla	r1, r12, r2, r1
.LBB5_235:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r2, r7, r7
	ldr	r3, [sp, #200]                  @ 4-byte Reload
	umull	r2, r3, r2, r3
	lsr	r2, r2, #28
	orr	r2, r2, r3, lsl #4
	movw	r3, #1023
	add	r2, r8, r2
	cmp	r2, r3
	movhs	r2, r3
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	add	r2, r3, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_237
@ %bb.236:                              @   in Loop: Header=BB5_235 Depth=2
	ldrb	r3, [r1, #-1]
	sub	r6, r6, #1
	ldrb	r5, [r1]
	sub	r7, r7, #4
	cmp	r6, r0
	mul	r3, r2, r3
	mul	r2, r2, r5
	add	r3, r3, #128
	add	r2, r2, #128
	lsr	r3, r3, #8
	strb	r3, [r1, #-1]
	lsr	r2, r2, #8
	strb	r2, [r1]
	sub	r1, r1, #2
	bhi	.LBB5_235
.LBB5_237:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r1, [sp, #212]                  @ 4-byte Reload
	ldr	r8, [sp, #184]                  @ 4-byte Reload
	ldr	r11, [sp, #180]                 @ 4-byte Reload
	ldr	r9, [sp, #176]                  @ 4-byte Reload
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_242
@ %bb.238:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r2, [sp, #264]                  @ 4-byte Reload
	ldr	r3, [sp, #272]                  @ 4-byte Reload
	ldr	r0, [sp, #260]                  @ 4-byte Reload
	mla	r0, r2, r3, r0
	mov	r3, #0
	add	r6, r0, r1
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	cmp	r4, r0
	blo	.LBB5_241
@ %bb.239:                              @   in Loop: Header=BB5_139 Depth=1
	cmp	r4, r9
	bhs	.LBB5_241
@ %bb.240:                              @   in Loop: Header=BB5_139 Depth=1
	mov	r0, r10
	mov	r1, r6
	mov	r2, r4
	str	r11, [sp]
	bl	grain_span
	mov	r3, r8
.LBB5_241:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #216]                  @ 4-byte Reload
	mov	r1, r6
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r4
	bl	grain_span
.LBB5_242:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	sub	r0, r4, r0
	ldr	r10, [sp, #268]                 @ 4-byte Reload
	clz	r0, r0
	lsr	r0, r0, #5
	and	r0, r1, r0
	cmp	r0, #1
	bne	.LBB5_138
@ %bb.243:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	ldr	r1, [sp, #244]                  @ 4-byte Reload
	cmp	r0, r1
	bge	.LBB5_254
@ %bb.244:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r8, [sp, #144]                  @ 4-byte Reload
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	str	r0, [sp, #248]                  @ 4-byte Spill
	b	.LBB5_246
.LBB5_245:                              @   in Loop: Header=BB5_246 Depth=2
	ldr	r0, [sp, #248]                  @ 4-byte Reload
	add	r8, r8, #2
	ldr	r10, [sp, #268]                 @ 4-byte Reload
	add	r0, r0, #2
	str	r0, [sp, #248]                  @ 4-byte Spill
	ldr	r0, [sp, #244]                  @ 4-byte Reload
	cmp	r8, r0
	bge	.LBB5_254
.LBB5_246:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_251 Depth 3
	add	r1, r8, r8, lsr #31
	ldr	r0, [r10, #16]
	ldr	r2, [r10, #20]
	asr	r1, r1, #1
	ldr	r3, [sp, #276]                  @ 4-byte Reload
	cmp	r2, #1
	mul	r1, r0, r1
	ldr	r2, [sp, #240]                  @ 4-byte Reload
	muleq	r1, r0, r8
	cmp	r2, r3
	bge	.LBB5_245
@ %bb.247:                              @   in Loop: Header=BB5_246 Depth=2
	ldr	r3, [sp, #268]                  @ 4-byte Reload
	ldr	r10, [sp, #232]                 @ 4-byte Reload
	ldr	r2, [r3]
	ldr	r3, [r3, #4]
	add	r1, r3, r1
	str	r1, [sp, #264]                  @ 4-byte Spill
	add	r1, r1, r0
	str	r1, [sp, #252]                  @ 4-byte Spill
	mla	r1, r0, r8, r2
	str	r1, [sp, #260]                  @ 4-byte Spill
	ldr	r1, [sp, #248]                  @ 4-byte Reload
	mla	r0, r0, r1, r2
	str	r0, [sp, #256]                  @ 4-byte Spill
	add	r0, r8, #1
	str	r0, [sp, #272]                  @ 4-byte Spill
	b	.LBB5_251
.LBB5_248:                              @   in Loop: Header=BB5_251 Depth=3
	add	r1, r3, r2
	add	r0, lr, r9
	add	r1, r1, r12
	add	r0, r0, r5
	add	r1, r1, #2
	add	r0, r0, #2
	mov	r6, #0
	lsr	r2, r1, #2
	ldr	r1, [sp, #264]                  @ 4-byte Reload
	lsr	r0, r0, #2
.LBB5_249:                              @   in Loop: Header=BB5_251 Depth=3
	ldrb	r7, [r1, r10]!
	sub	r3, r6, r2, lsl #2
	add	r2, r2, r2, lsl #3
	rsb	r2, r2, #0
	ldrb	r6, [r1, #-1]
	rsb	r3, r6, r3, asr #8
	rsb	r2, r7, r2, asr #8
	add	r3, r3, #77
	add	r2, r2, #170
	mul	r3, r3, r0
	mul	r0, r2, r0
	add	r3, r3, #128
	add	r0, r0, #128
	add	r3, r6, r3, lsr #8
	strb	r3, [r1, #-1]
	add	r0, r7, r0, lsr #8
	strb	r0, [r1]
.LBB5_250:                              @   in Loop: Header=BB5_251 Depth=3
	add	r0, r10, #2
	ldr	r2, [sp, #276]                  @ 4-byte Reload
	add	r1, r10, #1
	mov	r10, r0
	cmp	r1, r2
	bge	.LBB5_245
.LBB5_251:                              @   Parent Loop BB5_139 Depth=1
                                        @     Parent Loop BB5_246 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	sub	r6, r10, #1
	add	r5, sp, #292
	mov	r2, r8
	mov	r0, r5
	mov	r1, r6
	bl	stamp_w
	mov	r11, r0
	mov	r0, r5
	mov	r1, r10
	mov	r2, r8
	bl	stamp_w
	ldr	r7, [sp, #272]                  @ 4-byte Reload
	mov	r9, r0
	orr	r4, r0, r11
	mov	r0, r5
	mov	r1, r6
	mov	r2, r7
	bl	stamp_w
	mov	r6, r0
	orr	r4, r4, r0
	mov	r0, r5
	mov	r1, r10
	mov	r2, r7
	bl	stamp_w
	orrs	r1, r4, r0
	beq	.LBB5_250
@ %bb.252:                              @   in Loop: Header=BB5_251 Depth=3
	ldr	r2, [sp, #260]                  @ 4-byte Reload
	lsr	r3, r11, #16
	mov	lr, #29
	lsr	r12, r0, #16
	smulbb	r1, r3, lr
	ldrb	r5, [r2, r10]!
	ldrb	r4, [r2, #-1]
	rsb	r1, r4, r1, lsr #8
	add	r1, r1, #165
	mul	r1, r1, r11
	add	r1, r1, #128
	add	r1, r4, r1, lsr #8
	lsr	r4, r9, #16
	strb	r1, [r2, #-1]
	smulbb	r1, r4, lr
	add	r3, r4, r3
	rsb	r1, r5, r1, lsr #8
	add	r1, r1, #165
	mul	r1, r1, r9
	add	r1, r1, #128
	add	r1, r5, r1, lsr #8
	strb	r1, [r2]
	ldr	r5, [sp, #256]                  @ 4-byte Reload
	smulbb	r2, r12, lr
	ldrb	r7, [r5, r10]!
	rsb	r2, r7, r2, lsr #8
	ldrb	r1, [r5, #-1]
	add	r2, r2, #165
	mul	r2, r2, r0
	add	r2, r2, #128
	add	r2, r7, r2, lsr #8
	strb	r2, [r5]
	lsr	r2, r6, #16
	smulbb	r7, r2, lr
	uxth	lr, r0
	ldr	r0, [sp, #268]                  @ 4-byte Reload
	rsb	r7, r1, r7, lsr #8
	add	r7, r7, #165
	mul	r7, r7, r6
	add	r7, r7, #128
	add	r1, r1, r7, lsr #8
	strb	r1, [r5, #-1]
	uxth	r1, r9
	uxtah	r5, r1, r11
	ldr	r1, [r0, #20]
	uxth	r9, r6
	cmp	r1, #1
	bne	.LBB5_248
@ %bb.253:                              @   in Loop: Header=BB5_251 Depth=3
	ldr	r7, [sp, #264]                  @ 4-byte Reload
	add	r1, r3, #1
	mov	r6, #0
	add	r5, r5, #1
	lsr	r1, r1, #1
	ldrb	r4, [r7, r10]!
	sub	r3, r6, r1, lsl #2
	lsr	r5, r5, #1
	ldrb	r0, [r7, #-1]
	rsb	r3, r0, r3, asr #8
	add	r3, r3, #77
	mul	r3, r3, r5
	add	r3, r3, #128
	add	r0, r0, r3, lsr #8
	strb	r0, [r7, #-1]
	add	r0, r1, r1, lsl #3
	ldr	r1, [sp, #252]                  @ 4-byte Reload
	rsb	r0, r0, #0
	rsb	r0, r4, r0, asr #8
	add	r0, r0, #170
	mul	r0, r0, r5
	add	r0, r0, #128
	add	r0, r4, r0, lsr #8
	strb	r0, [r7]
	add	r0, r12, r2
	add	r0, r0, #1
	lsr	r2, r0, #1
	add	r0, lr, r9
	add	r0, r0, #1
	lsr	r0, r0, #1
	b	.LBB5_249
.LBB5_254:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r5, [sp, #208]                  @ 4-byte Reload
	add	r7, sp, #280
	ldr	r4, [sp, #212]                  @ 4-byte Reload
	ldr	r8, [sp, #184]                  @ 4-byte Reload
	ldr	r11, [sp, #180]                 @ 4-byte Reload
	ldr	r9, [sp, #176]                  @ 4-byte Reload
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_138
@ %bb.255:                              @   in Loop: Header=BB5_139 Depth=1
	ldr	r6, [sp, #140]                  @ 4-byte Reload
.LBB5_256:                              @   Parent Loop BB5_139 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	r1, [r10, #16]
	add	r2, r5, r6
	ldr	r0, [r10]
	mov	r3, r11
	str	r8, [sp]
	mla	r0, r1, r2, r0
	mov	r2, r6
	add	r1, r0, r4
	mov	r0, r7
	bl	grain_span
	add	r6, r6, #1
	cmp	r9, r6
	bne	.LBB5_256
	b	.LBB5_138
.LBB5_257:
	add	sp, sp, #532
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB5_258:
	ldr	r5, [sp, #192]                  @ 4-byte Reload
                                        @ implicit-def: $r1
                                        @ kill: killed $r1
                                        @ implicit-def: $r1
                                        @ kill: killed $r1
	cmp	lr, r5
                                        @ implicit-def: $r1
                                        @ kill: killed $r1
	movlt	r5, lr
	cmp	r5, #300
                                        @ implicit-def: $r1
                                        @ kill: killed $r1
	blt	.LBB5_131
@ %bb.259:
	str	r3, [sp, #244]                  @ 4-byte Spill
	mov	r3, #25
	mul	r3, r5, r3
	movw	r1, #19923
	movt	r1, #4194
	str	r6, [sp, #252]                  @ 4-byte Spill
	cmp	r2, #10
	str	r11, [sp, #264]                 @ 4-byte Spill
	mov	r9, #2
	str	r5, [sp, #256]                  @ 4-byte Spill
	mov	r5, #0
	add	r3, r3, #500
	smmul	r3, r3, r1
	mov	r1, #13
	strb	r1, [sp, #342]
	strb	r1, [sp, #339]
	asr	r6, r3, #6
	add	r7, r6, r3, lsr #31
	mov	r3, #10
	str	r7, [sp, #260]                  @ 4-byte Spill
	strb	r3, [sp, #336]
	lsl	r3, r7, #2
	str	r3, [sp, #292]
	mov	r3, r2
	addhs	r3, r3, #246
	cmp	r2, #9
	mov	r2, #0
	strb	r3, [sp, #341]
	movwhi	r2, #1
	cmp	r7, #7
	strb	r2, [sp, #340]
	mov	r2, #232
	mul	r3, r7, r2
	movw	r2, #34079
	movt	r2, #20971
	umull	r3, r6, r3, r2
	mov	r3, #280
	mul	r3, r7, r3
	lsr	r4, r6, #5
	str	r4, [sp, #320]
	umull	r3, r6, r3, r2
	lsr	r3, r6, #5
	mov	r6, #208
	mul	r6, r7, r6
	str	r3, [sp, #316]
	umull	r6, r1, r6, r2
	lsr	r1, r1, #5
	str	r1, [sp, #276]                  @ 4-byte Spill
	str	r1, [sp, #312]
	mov	r1, #348
	mul	r1, r7, r1
	umull	r1, r6, r1, r2
	movw	r1, #52429
	mul	r1, r12, r1
	lsr	r11, r6, #5
	str	r11, [sp, #308]
	lsr	r1, r1, #19
	add	r1, r1, r1, lsl #2
	sub	r1, r12, r1, lsl #1
	strb	r1, [sp, #338]
	add	r1, r7, r7, lsl #2
	lsl	r1, r1, #5
	umull	r1, r6, r1, r2
	rsb	r1, r7, r7, lsl #3
	lsl	r1, r1, #2
	lsr	lr, r6, #5
	umull	r1, r6, r1, r2
	mov	r1, #1
	str	lr, [sp, #324]
	lsrhi	r1, r6, #5
	cmp	r7, #10
	str	r1, [sp, #304]
	rsb	r1, r7, r7, lsl #6
	lsrhi	r9, r6, #5
	cmp	r8, #2
	lsl	r1, r1, #2
	str	r9, [sp, #300]
	umull	r1, r6, r1, r2
	str	r9, [sp, #248]                  @ 4-byte Spill
	rsb	r1, r7, r7, lsl #4
	lsl	r1, r1, #3
	umull	r1, r2, r1, r2
	lsr	r10, r6, #5
	mov	r6, #205
	str	r10, [sp, #296]
	add	r1, r9, r2, lsr #5
	ldr	r2, [sp, #252]                  @ 4-byte Reload
	str	r1, [sp, #236]                  @ 4-byte Spill
	str	r1, [sp, #328]
	uxtb	r1, r2
	smulbb	r1, r1, r6
	lsr	r1, r1, #11
	strb	r1, [sp, #343]
	add	r1, r1, r1, lsl #2
	sub	r1, r2, r1, lsl #1
	strb	r1, [sp, #344]
	uxth	r1, r12
	movw	r2, #5243
	lsr	r1, r1, #2
	smulbb	r1, r1, r2
	mov	r2, #100
	lsr	r1, r1, #17
	mls	r1, r1, r2, r12
	mov	r2, #103
	uxth	r1, r1
	mul	r1, r1, r2
	mov	r2, #9
	lsr	r1, r1, #10
	strb	r1, [sp, #337]
	bne	.LBB5_261
@ %bb.260:
	ldr	r2, [sp, #244]                  @ 4-byte Reload
	mov	r1, #11
	strb	r1, [sp, #349]
	mov	r1, #13
	strb	r1, [sp, #346]
	strb	r1, [sp, #345]
	uxtb	r1, r2
	smulbb	r1, r1, r6
	lsr	r1, r1, #11
	strb	r1, [sp, #350]
	add	r1, r1, r1, lsl #2
	sub	r1, r2, r1, lsl #1
	strb	r1, [sp, #351]
	uxtb	r1, r0
	mov	r2, #16
	smulbb	r1, r1, r6
	lsr	r1, r1, #11
	strb	r1, [sp, #347]
	add	r1, r1, r1, lsl #2
	sub	r0, r0, r1, lsl #1
	strb	r0, [sp, #348]
.LBB5_261:
	add	r0, sp, #292
	mov	r7, #0
	add	r8, r0, #124
	add	r1, r0, #60
	str	r2, [sp, #332]
	str	r1, [sp, #252]                  @ 4-byte Spill
	b	.LBB5_264
.LBB5_262:                              @   in Loop: Header=BB5_264 Depth=1
	cmp	r12, #10
	mov	r9, r4
	mov	r6, r3
	movne	r9, lr
	movne	r6, lr
.LBB5_263:                              @   in Loop: Header=BB5_264 Depth=1
	add	r7, r7, #1
	add	r5, r6, r5
	cmp	r2, r7
	str	r9, [r1, #124]
	beq	.LBB5_268
.LBB5_264:                              @ =>This Inner Loop Header: Depth=1
	add	r1, r0, r7, lsl #2
	add	r6, r0, r7
	mov	r9, r10
	str	r5, [r1, #60]
	ldrb	r12, [r6, #44]
	mov	r6, r11
	cmp	r12, #10
	blo	.LBB5_263
@ %bb.265:                              @   in Loop: Header=BB5_264 Depth=1
	mov	r9, r10
	mov	r6, r11
	cmp	r12, #12
	beq	.LBB5_263
@ %bb.266:                              @   in Loop: Header=BB5_264 Depth=1
	cmp	r12, #13
	bne	.LBB5_262
@ %bb.267:                              @   in Loop: Header=BB5_264 Depth=1
	mov	r9, #0
	ldr	r6, [sp, #276]                  @ 4-byte Reload
	b	.LBB5_263
.LBB5_268:
	ldr	r7, [sp, #256]                  @ 4-byte Reload
	mov	r1, #90
	movw	r6, #19923
	ldr	r4, [sp, #208]                  @ 4-byte Reload
	movt	r6, #4194
	ldr	r0, [sp, #192]                  @ 4-byte Reload
	mul	r1, r7, r1
	ldr	r5, [sp, #252]                  @ 4-byte Reload
	add	r12, r4, r0
	ldr	r0, [sp, #260]                  @ 4-byte Reload
	add	r1, r1, #500
	umull	r1, r3, r1, r6
	add	r1, r0, r3, lsr #6
	sub	r3, r12, r1
	mvn	r1, #3
	add	r1, r1, r2, lsl #2
	ldr	r2, [r8, r1]
	ldr	r1, [r5, r1]
	mov	r5, #0
	add	r1, r1, r2
	str	r3, [sp, #484]
	add	r1, r1, #3
	str	r5, [sp, #168]                  @ 4-byte Spill
	asr	r2, r1, #31
	add	r1, r1, r2, lsr #30
	mov	r2, #187
	mul	r2, r7, r2
	add	r2, r2, #500
	umull	r2, r7, r2, r6
	ldr	r6, [sp, #212]                  @ 4-byte Reload
	lsr	r2, r7, #6
	add	r7, r2, r1, asr #2
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r2, r6, r2
	add	r6, r6, r0
	sub	r7, r2, r7
	str	r7, [sp, #480]
	cmp	r7, r6
	blt	.LBB5_271
@ %bb.269:
	add	r6, r4, r0
	ldr	r10, [sp, #268]                 @ 4-byte Reload
	cmp	r3, r6
                                        @ implicit-def: $r6
	ldr	r9, [sp, #204]                  @ 4-byte Reload
	ldr	r11, [sp, #264]                 @ 4-byte Reload
                                        @ kill: killed $r6
                                        @ implicit-def: $r6
                                        @ kill: killed $r6
                                        @ implicit-def: $r6
                                        @ kill: killed $r6
                                        @ implicit-def: $r6
                                        @ kill: killed $r6
	blt	.LBB5_131
@ %bb.270:
	ldr	r5, [sp, #236]                  @ 4-byte Reload
	asr	lr, r1, #2
	mov	r8, #16777216
	ldr	r6, [sp, #248]                  @ 4-byte Reload
	ldr	r9, [sp, #204]                  @ 4-byte Reload
	mul	r1, r5, r5
	str	r1, [sp, #496]
	udiv	r1, r8, r1
	str	r1, [sp, #508]
	subs	r1, r6, #2
	movlo	r1, #0
	cmp	r6, #3
	mul	r4, r1, r1
	str	r4, [sp, #488]
	add	r4, r6, #2
	movls	r6, #3
	mul	r4, r4, r4
	mls	r1, r1, r1, r4
	str	r4, [sp, #492]
	sdiv	r1, r8, r1
	ldr	r4, [sp, #208]                  @ 4-byte Reload
	str	r1, [sp, #504]
	lsr	r1, r6, #1
	mul	r1, r1, r1
	str	r1, [sp, #500]
	udiv	r1, r8, r1
	str	r1, [sp, #512]
	mov	r1, #2
	add	r1, r1, r5, lsr #2
	sub	r5, r3, r1
	cmp	r5, r4
	movle	r5, r4
	ldr	r4, [sp, #212]                  @ 4-byte Reload
	bic	r5, r5, #1
	str	r5, [sp, #144]                  @ 4-byte Spill
	sub	r5, r7, r1
	cmp	r5, r4
	movle	r5, r4
	bic	r5, r5, #1
	str	r5, [sp, #240]                  @ 4-byte Spill
	add	r5, r1, r0
	add	r3, r5, r3
	cmp	r3, r12
	movlt	r12, r3
	add	r0, r12, #1
	bic	r0, r0, #1
	str	r0, [sp, #244]                  @ 4-byte Spill
	add	r0, lr, r1
	add	r0, r0, r7
	cmp	r0, r2
	movlt	r2, r0
	add	r0, r2, #1
	bic	r0, r0, #1
	str	r0, [sp, #276]                  @ 4-byte Spill
	mov	r0, #1
	str	r0, [sp, #168]                  @ 4-byte Spill
	b	.LBB5_131
.LBB5_271:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r10, [sp, #268]                 @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r9, [sp, #204]                  @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r11, [sp, #264]                 @ 4-byte Reload
	b	.LBB5_130
.Lfunc_end5:
	.size	process, .Lfunc_end5-process
                                        @ -- End function
	.p2align	2                               @ -- Begin function grain_span
	.type	grain_span,%function
grain_span:                             @ @grain_span
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #28
	ldr	r12, [sp, #64]
	bic	r10, r3, #127
	str	r0, [sp, #12]                   @ 4-byte Spill
	cmp	r10, r12
	str	r3, [sp, #8]                    @ 4-byte Spill
	bhs	.LBB6_9
@ %bb.1:
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	movw	r6, #51831
	lsr	r7, r2, #7
	movt	r6, #34283
	add	lr, r10, #128
	ldr	r4, [r0, #4]
	mul	r0, r7, r6
	str	r0, [sp, #4]                    @ 4-byte Spill
	lsl	r0, r2, #8
	str	r0, [sp]                        @ 4-byte Spill
	b	.LBB6_3
.LBB6_2:                                @   in Loop: Header=BB6_3 Depth=1
	add	lr, lr, #128
	cmp	r10, r12
	bhs	.LBB6_9
.LBB6_3:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB6_5 Depth 2
                                        @     Child Loop BB6_8 Depth 2
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	mov	r8, r10
	lsr	r2, r10, #7
	mov	r5, r12
	cmp	r0, r10
	add	r10, r10, #128
	movhi	r8, r0
	movw	r0, #31153
	movt	r0, #40503
	cmp	r10, r12
	mul	r2, r2, r0
	ldr	r0, [sp, #4]                    @ 4-byte Reload
	movlo	r5, r10
	str	lr, [sp, #24]                   @ 4-byte Spill
	eor	r2, r2, r0
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	ldr	r7, [r0, #8]
	ldr	r3, [r0]
	movw	r0, #15469
	eor	r2, r2, r7
	movt	r0, #11291
	str	r3, [sp, #20]                   @ 4-byte Spill
	mov	r3, r12
	eor	r2, r2, r2, lsr #15
	mul	r2, r2, r0
	movw	r0, #11577
	movt	r0, #10618
	eor	r2, r2, r2, lsr #12
	mul	r2, r2, r0
	ldr	r0, [sp]                        @ 4-byte Reload
	eor	r2, r2, r2, lsr #15
	add	r6, r2, r8
	add	r2, r2, r0
	and	r0, r2, #65280
	str	r0, [sp, #16]                   @ 4-byte Spill
	uxtb	r7, r6
	sub	r7, r8, r7
	add	r11, r7, #256
	mov	r7, r5
	cmp	r11, r5
	movlo	r7, r11
	cmp	r8, r7
	bhs	.LBB6_6
@ %bb.4:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r12, r8
	uxtab	r2, r0, r6
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	add	lr, r0, r2
.LBB6_5:                                @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r1, r12]
	ldrsb	r9, [lr], #1
	ldr	r0, [r4, r2, lsl #2]
	mul	r0, r0, r9
	add	r0, r0, #524288
	add	r0, r2, r0, asr #20
	usat	r0, #8, r0
	strb	r0, [r1, r12]
	add	r12, r12, #1
	cmp	r12, r7
	blo	.LBB6_5
.LBB6_6:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	lr, [sp, #24]                   @ 4-byte Reload
	mov	r12, r3
	cmp	r11, r5
	bhs	.LBB6_2
@ %bb.7:                                @   in Loop: Header=BB6_3 Depth=1
	cmp	r12, lr
	mov	r2, lr
	movlo	r2, r12
	cmp	r2, r11
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	movhs	r2, r11
	add	r2, r2, r0
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	uxtab	r2, r2, r6
	sub	r2, r2, r8
	add	r0, r0, r2
	sub	r2, r0, #256
.LBB6_8:                                @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r1, r7]
	ldrsb	r3, [r2], #1
	ldr	r6, [r4, r0, lsl #2]
	mul	r3, r6, r3
	add	r3, r3, #524288
	add	r0, r0, r3, asr #20
	usat	r0, #8, r0
	strb	r0, [r1, r7]
	add	r7, r7, #1
	cmp	r7, r5
	blo	.LBB6_8
	b	.LBB6_2
.LBB6_9:
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end6:
	.size	grain_span, .Lfunc_end6-grain_span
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
	beq	.LBB7_45
@ %bb.1:
	ldr	r8, [sp, #96]
	mov	r3, #0
	ldr	lr, [sp, #76]
	mov	r11, r2
	ldr	r4, [sp, #68]
	mov	r7, #0
	b	.LBB7_3
.LBB7_2:                                @   in Loop: Header=BB7_3 Depth=1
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
	beq	.LBB7_17
.LBB7_3:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_4 Depth 2
                                        @     Child Loop BB7_8 Depth 2
                                        @       Child Loop BB7_11 Depth 3
                                        @         Child Loop BB7_13 Depth 4
                                        @     Child Loop BB7_16 Depth 2
	mla	r2, r7, lr, lr
	ldr	r0, [sp, #72]
	str	r11, [sp, #12]                  @ 4-byte Spill
	cmp	r2, r0
	movhs	r2, r0
	mov	r0, r8
	str	r2, [sp, #28]                   @ 4-byte Spill
	mov	r2, r10
	cmp	r10, #0
	beq	.LBB7_5
.LBB7_4:                                @   Parent Loop BB7_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strh	r3, [r0], #2
	subs	r2, r2, #1
	bne	.LBB7_4
.LBB7_5:                                @   in Loop: Header=BB7_3 Depth=1
	mul	r2, r7, lr
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	str	r7, [sp, #8]                    @ 4-byte Spill
	str	r2, [sp, #16]                   @ 4-byte Spill
	cmp	r0, r2
	bls	.LBB7_14
@ %bb.6:                                @   in Loop: Header=BB7_3 Depth=1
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
	b	.LBB7_8
.LBB7_7:                                @   in Loop: Header=BB7_8 Depth=2
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	add	r3, r3, #2
	add	r0, r0, r2
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	cmp	r3, r2
	bhs	.LBB7_14
.LBB7_8:                                @   Parent Loop BB7_3 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB7_11 Depth 3
                                        @         Child Loop BB7_13 Depth 4
	cmp	r10, #0
	beq	.LBB7_7
@ %bb.9:                                @   in Loop: Header=BB7_8 Depth=2
	mov	r2, #0
	mov	r11, r0
	b	.LBB7_11
.LBB7_10:                               @   in Loop: Header=BB7_11 Depth=3
	add	r6, r8, r2, lsl #1
	add	r2, r2, #1
	add	r11, r11, lr
	cmp	r2, r10
	ldrh	r5, [r6]
	add	r7, r5, r7
	strh	r7, [r6]
	beq	.LBB7_7
.LBB7_11:                               @   Parent Loop BB7_3 Depth=1
                                        @     Parent Loop BB7_8 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB7_13 Depth 4
	mla	r12, r2, lr, lr
	mov	r7, #0
	mul	r6, r2, lr
	cmp	r12, r4
	movhs	r12, r4
	cmp	r6, r12
	bhs	.LBB7_10
@ %bb.12:                               @   in Loop: Header=BB7_11 Depth=3
	mov	r9, r11
.LBB7_13:                               @   Parent Loop BB7_3 Depth=1
                                        @     Parent Loop BB7_8 Depth=2
                                        @       Parent Loop BB7_11 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r5, [r9], #2
	add	r6, r6, #2
	cmp	r6, r12
	ldrb	r5, [r1, r5]
	add	r7, r7, r5
	blo	.LBB7_13
	b	.LBB7_10
.LBB7_14:                               @   in Loop: Header=BB7_3 Depth=1
	ldr	r11, [sp, #12]                  @ 4-byte Reload
	cmp	r10, #0
	beq	.LBB7_2
@ %bb.15:                               @   in Loop: Header=BB7_3 Depth=1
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
.LBB7_16:                               @   Parent Loop BB7_3 Depth=1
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
	bne	.LBB7_16
	b	.LBB7_2
.LBB7_17:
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
	b	.LBB7_19
.LBB7_18:                               @   in Loop: Header=BB7_19 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB7_26
.LBB7_19:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_21 Depth 2
                                        @     Child Loop BB7_23 Depth 2
                                        @     Child Loop BB7_25 Depth 2
	cmp	r10, #0
	beq	.LBB7_18
@ %bb.20:                               @   in Loop: Header=BB7_19 Depth=1
	mov	r6, #0
.LBB7_21:                               @   Parent Loop BB7_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r7, r6]
	strb	r2, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB7_21
@ %bb.22:                               @   in Loop: Header=BB7_19 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB7_23:                               @   Parent Loop BB7_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB7_23
@ %bb.24:                               @   in Loop: Header=BB7_19 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB7_25:                               @   Parent Loop BB7_19 Depth=1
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
	bne	.LBB7_25
	b	.LBB7_18
.LBB7_26:
	ldr	r7, [sp, #92]
	add	r9, lr, #1
	mov	r11, #0
	b	.LBB7_28
.LBB7_27:                               @   in Loop: Header=BB7_28 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB7_35
.LBB7_28:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_30 Depth 2
                                        @     Child Loop BB7_32 Depth 2
                                        @     Child Loop BB7_34 Depth 2
	cmp	r10, #0
	beq	.LBB7_27
@ %bb.29:                               @   in Loop: Header=BB7_28 Depth=1
	mov	r6, #0
.LBB7_30:                               @   Parent Loop BB7_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7, r6]
	strb	r5, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB7_30
@ %bb.31:                               @   in Loop: Header=BB7_28 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB7_32:                               @   Parent Loop BB7_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB7_32
@ %bb.33:                               @   in Loop: Header=BB7_28 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB7_34:                               @   Parent Loop BB7_28 Depth=1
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
	bne	.LBB7_34
	b	.LBB7_27
.LBB7_35:
	ldr	r4, [sp, #92]
	add	lr, lr, #1
	ldr	r11, [sp, #84]
	mov	r9, #0
	b	.LBB7_37
.LBB7_36:                               @   in Loop: Header=BB7_37 Depth=1
	add	r9, r9, #1
	add	r4, r4, r10
	cmp	r9, r11
	beq	.LBB7_44
.LBB7_37:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_39 Depth 2
                                        @     Child Loop BB7_41 Depth 2
                                        @     Child Loop BB7_43 Depth 2
	cmp	r10, #0
	beq	.LBB7_36
@ %bb.38:                               @   in Loop: Header=BB7_37 Depth=1
	mov	r7, #0
.LBB7_39:                               @   Parent Loop BB7_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r4, r7]
	strb	r2, [r3, r7]
	add	r7, r7, #1
	cmp	r10, r7
	bne	.LBB7_39
@ %bb.40:                               @   in Loop: Header=BB7_37 Depth=1
	mov	r7, #0
	mov	r6, r3
	mov	r5, lr
.LBB7_41:                               @   Parent Loop BB7_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r5, r5, #1
	add	r7, r7, r2
	bne	.LBB7_41
@ %bb.42:                               @   in Loop: Header=BB7_37 Depth=1
	ldr	r6, [sp, #88]
	mov	r5, #0
.LBB7_43:                               @   Parent Loop BB7_37 Depth=1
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
	bne	.LBB7_43
	b	.LBB7_36
.LBB7_44:
	sub	r7, r11, #1
	ldr	r2, [sp, #92]
	cmp	r6, r7
	movlo	r7, r6
	cmp	r10, #0
	bne	.LBB7_47
	b	.LBB7_74
.LBB7_45:
	cmp	r10, #0
	beq	.LBB7_74
@ %bb.46:
	mov	r0, #1
	add	r1, r6, #1
	orr	r0, r0, r6, lsl #1
	mov	r7, r6
.LBB7_47:
	add	r12, r3, r1
	sub	r8, r3, r6
	add	r9, r7, #1
	mov	lr, r2
	mov	r11, #0
	str	r7, [sp, #28]                   @ 4-byte Spill
	b	.LBB7_49
.LBB7_48:                               @   in Loop: Header=BB7_49 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB7_56
.LBB7_49:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_51 Depth 2
                                        @     Child Loop BB7_53 Depth 2
                                        @     Child Loop BB7_55 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB7_48
@ %bb.50:                               @   in Loop: Header=BB7_49 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB7_51:                               @   Parent Loop BB7_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB7_51
@ %bb.52:                               @   in Loop: Header=BB7_49 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB7_53:                               @   Parent Loop BB7_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB7_53
@ %bb.54:                               @   in Loop: Header=BB7_49 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB7_55:                               @   Parent Loop BB7_49 Depth=1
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
	bne	.LBB7_55
	b	.LBB7_48
.LBB7_56:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r11, #0
	ldr	lr, [sp, #92]
	add	r9, r2, #1
	b	.LBB7_58
.LBB7_57:                               @   in Loop: Header=BB7_58 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB7_65
.LBB7_58:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_60 Depth 2
                                        @     Child Loop BB7_62 Depth 2
                                        @     Child Loop BB7_64 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB7_57
@ %bb.59:                               @   in Loop: Header=BB7_58 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB7_60:                               @   Parent Loop BB7_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB7_60
@ %bb.61:                               @   in Loop: Header=BB7_58 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB7_62:                               @   Parent Loop BB7_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB7_62
@ %bb.63:                               @   in Loop: Header=BB7_58 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB7_64:                               @   Parent Loop BB7_58 Depth=1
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
	bne	.LBB7_64
	b	.LBB7_57
.LBB7_65:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r9, #0
	ldr	r11, [sp, #92]
	add	lr, r2, #1
	ldr	r2, [sp, #84]
	b	.LBB7_67
.LBB7_66:                               @   in Loop: Header=BB7_67 Depth=1
	add	r9, r9, #1
	add	r11, r11, #1
	cmp	r9, r10
	beq	.LBB7_74
.LBB7_67:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB7_69 Depth 2
                                        @     Child Loop BB7_71 Depth 2
                                        @     Child Loop BB7_73 Depth 2
	cmp	r2, #0
	beq	.LBB7_66
@ %bb.68:                               @   in Loop: Header=BB7_67 Depth=1
	mov	r7, #0
	mov	r6, r11
.LBB7_69:                               @   Parent Loop BB7_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB7_69
@ %bb.70:                               @   in Loop: Header=BB7_67 Depth=1
	mov	r4, #0
	mov	r7, r3
	mov	r6, lr
.LBB7_71:                               @   Parent Loop BB7_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7], #1
	subs	r6, r6, #1
	add	r4, r4, r5
	bne	.LBB7_71
@ %bb.72:                               @   in Loop: Header=BB7_67 Depth=1
	ldr	r6, [sp, #88]
	mov	r7, #0
	mov	r5, r11
.LBB7_73:                               @   Parent Loop BB7_67 Depth=1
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
	bne	.LBB7_73
	b	.LBB7_66
.LBB7_74:
	add	sp, sp, #32
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end7:
	.size	hl_map, .Lfunc_end7-hl_map
                                        @ -- End function
	.p2align	2                               @ -- Begin function stamp_w
	.type	stamp_w,%function
stamp_w:                                @ @stamp_w
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #20
	ldr	r10, [r0, #40]
	cmp	r10, #0
	beq	.LBB8_32
@ %bb.1:
	ldr	r7, [r0, #188]
	mov	r4, #-2147483648
	ldr	r6, [r0, #192]
	sub	r1, r1, r7
	ldr	r11, [r0, #36]
	sub	r2, r2, r6
	mov	r6, #2
	orr	r12, r6, r1, lsl #2
	str	r11, [sp, #4]                   @ 4-byte Spill
	orr	r8, r6, r2, lsl #2
	mov	r6, #0
	str	r8, [sp, #8]                    @ 4-byte Spill
	b	.LBB8_4
.LBB8_2:                                @   in Loop: Header=BB8_4 Depth=1
	mov	r4, r7
.LBB8_3:                                @   in Loop: Header=BB8_4 Depth=1
	add	r6, r6, #1
	cmp	r10, r6
	beq	.LBB8_33
.LBB8_4:                                @ =>This Inner Loop Header: Depth=1
	add	r2, r0, r6
	mov	r7, r4
	ldrb	r2, [r2, #44]
	and	r5, r2, #254
	cmp	r5, #12
	beq	.LBB8_2
@ %bb.5:                                @   in Loop: Header=BB8_4 Depth=1
	add	r4, r0, r6, lsl #2
	ldr	r5, [r4, #60]
	sub	r3, r5, r11
	cmp	r12, r3
	blt	.LBB8_2
@ %bb.6:                                @   in Loop: Header=BB8_4 Depth=1
	ldr	r4, [r4, #124]
	add	r3, r5, r11
	add	r3, r3, r4
	cmp	r12, r3
	bgt	.LBB8_2
@ %bb.7:                                @   in Loop: Header=BB8_4 Depth=1
	cmp	r2, #9
	bhi	.LBB8_12
@ %bb.8:                                @   in Loop: Header=BB8_4 Depth=1
	ldr	r1, [r0, #8]
	ldr	r4, [r0, #4]
	add	r3, r1, r5
	sub	r5, r5, r1
	str	r3, [sp, #16]                   @ 4-byte Spill
	add	r3, r5, r4
	ldr	lr, [r0]
	ldr	r11, [r0, #12]
	str	r1, [sp, #12]                   @ 4-byte Spill
	movw	r4, :lower16:(glyph_d2.SEG7-(.LPC8_0+8))
	movt	r4, :upper16:(glyph_d2.SEG7-(.LPC8_0+8))
.LPC8_0:
	add	r4, pc, r4
	ldrb	r9, [r4, r2]
	mov	r2, #-2147483648
	tst	r9, #1
	beq	.LBB8_10
@ %bb.9:                                @   in Loop: Header=BB8_4 Depth=1
	sub	r2, r3, r11
	subs	r4, r12, r2
	mov	r2, #0
	movle	r4, r2
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	add	r2, r11, r2
	subs	r2, r2, r12
	movle	r2, r4
	ldr	r4, [sp, #12]                   @ 4-byte Reload
	subs	r5, r8, r4
	rsbmi	r5, r5, #0
	add	r2, r2, r5
	mul	r2, r2, r2
.LBB8_10:                               @   in Loop: Header=BB8_4 Depth=1
	add	r4, lr, lr, lsr #31
	tst	r9, #2
	asr	r1, r4, #1
	bne	.LBB8_15
@ %bb.11:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r8, r2
	b	.LBB8_16
.LBB8_12:                               @   in Loop: Header=BB8_4 Depth=1
	cmp	r2, #11
	beq	.LBB8_28
@ %bb.13:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r4, #-2147483648
	cmp	r2, #10
	bne	.LBB8_31
@ %bb.14:                               @   in Loop: Header=BB8_4 Depth=1
	mov	lr, r8
	ldr	r8, [r0]
	mov	r2, #46
	movw	r4, #34079
	movt	r4, #20971
	sub	r5, r12, r5
	mul	r2, r8, r2
	smmul	r2, r2, r4
	asr	r3, r2, #5
	add	r2, r3, r2, lsr #31
	subs	r3, lr, r2
	mov	r2, #0
	movle	r3, r2
	add	r2, r8, r8, lsl #1
	lsl	r2, r2, #3
	smmul	r2, r2, r4
	asr	r4, r2, #5
	add	r2, r4, r2, lsr #31
	subs	r2, r2, lr
	movw	r4, #31457
	movle	r2, r3
	add	r3, r8, r8, lsr #31
	movt	r4, #44564
	asr	r3, r3, #1
	subs	lr, r5, r3
	lsl	r3, r8, #3
	rsbmi	lr, lr, #0
	smmul	r3, r3, r4
	ldr	r8, [sp, #8]                    @ 4-byte Reload
	asr	r4, r3, #5
	add	r3, r4, r3, lsr #31
	adds	r5, r3, r5
	add	r3, r2, lr
	rsbmi	r5, r5, #0
	mul	r4, r3, r3
	add	r2, r2, r5
	b	.LBB8_29
.LBB8_15:                               @   in Loop: Header=BB8_4 Depth=1
	sub	r4, r1, r11
	mov	r5, #0
	subs	r4, r8, r4
	movle	r4, r5
	ldr	r5, [sp, #12]                   @ 4-byte Reload
	add	r5, r11, r5
	subs	r5, r5, r8
	movle	r5, r4
	subs	r4, r12, r3
	rsbmi	r4, r4, #0
	add	r4, r5, r4
	mul	r8, r4, r4
	cmp	r2, r8
	movlo	r8, r2
.LBB8_16:                               @   in Loop: Header=BB8_4 Depth=1
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	tst	r9, #4
	sub	lr, lr, r2
	bne	.LBB8_18
@ %bb.17:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r5, r8
	b	.LBB8_19
.LBB8_18:                               @   in Loop: Header=BB8_4 Depth=1
	ldr	r5, [sp, #8]                    @ 4-byte Reload
	sub	r2, lr, r11
	subs	r4, r5, r2
	mov	r2, #0
	movle	r4, r2
	add	r2, r1, r11
	subs	r2, r2, r5
	movle	r2, r4
	subs	r4, r12, r3
	rsbmi	r4, r4, #0
	add	r2, r2, r4
	mul	r5, r2, r2
	cmp	r8, r5
	movlo	r5, r8
.LBB8_19:                               @   in Loop: Header=BB8_4 Depth=1
	ldr	r8, [sp, #8]                    @ 4-byte Reload
	tst	r9, #8
	bne	.LBB8_24
@ %bb.20:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r2, r5
	tst	r9, #16
	beq	.LBB8_25
.LBB8_21:                               @   in Loop: Header=BB8_4 Depth=1
	sub	r5, lr, r11
	str	r3, [sp]                        @ 4-byte Spill
	subs	r4, r8, r5
	mov	r5, #0
	movle	r4, r5
	add	r5, r1, r11
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	subs	r5, r5, r8
	movle	r5, r4
	subs	r4, r12, r3
	ldr	r3, [sp]                        @ 4-byte Reload
	rsbmi	r4, r4, #0
	add	r5, r5, r4
	mul	r5, r5, r5
	cmp	r2, r5
	movlo	r5, r2
	tst	r9, #32
	beq	.LBB8_26
.LBB8_22:                               @   in Loop: Header=BB8_4 Depth=1
	sub	r2, r1, r11
	mov	lr, r3
	subs	r4, r8, r2
	mov	r2, #0
	movle	r4, r2
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	add	r2, r11, r2
	subs	r2, r2, r8
	movle	r2, r4
	subs	r4, r12, r3
	rsbmi	r4, r4, #0
	mov	r3, lr
	add	r2, r2, r4
	mul	r2, r2, r2
	cmp	r5, r2
	movlo	r2, r5
	tst	r9, #64
	beq	.LBB8_27
.LBB8_23:                               @   in Loop: Header=BB8_4 Depth=1
	sub	r3, r3, r11
	mov	r5, #0
	subs	r3, r12, r3
	movle	r3, r5
	ldr	r5, [sp, #16]                   @ 4-byte Reload
	add	r5, r11, r5
	ldr	r11, [sp, #4]                   @ 4-byte Reload
	subs	r5, r5, r12
	movle	r5, r3
	subs	r4, r8, r1
	rsbmi	r4, r4, #0
	add	r3, r5, r4
	mul	r4, r3, r3
	b	.LBB8_30
.LBB8_24:                               @   in Loop: Header=BB8_4 Depth=1
	sub	r2, r3, r11
	subs	r4, r12, r2
	mov	r2, #0
	movle	r4, r2
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	add	r2, r11, r2
	subs	r2, r2, r12
	movle	r2, r4
	subs	r4, r8, lr
	rsbmi	r4, r4, #0
	add	r2, r2, r4
	mul	r2, r2, r2
	cmp	r5, r2
	movlo	r2, r5
	tst	r9, #16
	bne	.LBB8_21
.LBB8_25:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r5, r2
	tst	r9, #32
	bne	.LBB8_22
.LBB8_26:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r2, r5
	tst	r9, #64
	bne	.LBB8_23
.LBB8_27:                               @   in Loop: Header=BB8_4 Depth=1
	mov	r4, r2
	ldr	r11, [sp, #4]                   @ 4-byte Reload
	b	.LBB8_31
.LBB8_28:                               @   in Loop: Header=BB8_4 Depth=1
	ldr	r9, [r0]
	movw	r2, #34079
	movt	r2, #20971
	ldr	lr, [r0, #32]
	add	r4, r9, r9, lsl #3
	lsl	r4, r4, #3
	smmul	r4, r4, r2
	mov	r2, #0
	asr	r3, r4, #5
	add	r3, r3, r4, lsr #31
	subs	r4, r8, r3
	movle	r4, r2
	rsb	r2, r9, r9, lsl #4
	sublt	r4, r3, r8
	sub	r3, r12, r5
	add	r5, lr, lr, lsr #31
	lsl	r2, r2, #1
	asr	r5, r5, #1
	subs	lr, r3, r5
	rsbmi	lr, lr, #0
	mov	r5, #0
	add	r3, r4, lr
	mul	r4, r3, r3
	movw	r3, #34079
	movt	r3, #20971
	smmul	r2, r2, r3
	asr	r3, r2, #5
	add	r2, r3, r2, lsr #31
	subs	r3, r8, r2
	movle	r3, r5
	sublt	r3, r2, r8
	add	r2, r3, lr
.LBB8_29:                               @   in Loop: Header=BB8_4 Depth=1
	mul	r2, r2, r2
.LBB8_30:                               @   in Loop: Header=BB8_4 Depth=1
	cmp	r2, r4
	movlo	r4, r2
.LBB8_31:                               @   in Loop: Header=BB8_4 Depth=1
	cmp	r7, r4
	movlo	r4, r7
	b	.LBB8_3
.LBB8_32:
	mov	r4, #-2147483648
.LBB8_33:
	ldr	r2, [r0, #204]
	mov	r1, #0
	cmp	r4, r2
	bhs	.LBB8_40
@ %bb.34:
	ldr	r2, [r0, #196]
	mov	r1, #256
	cmp	r4, r2
	mov	r2, #256
	ble	.LBB8_37
@ %bb.35:
	ldr	r3, [r0, #200]
	mov	r2, #0
	cmp	r3, r4
	ble	.LBB8_37
@ %bb.36:
	sub	r2, r3, r4
	ldr	r3, [r0, #212]
	mul	r2, r3, r2
	asr	r2, r2, #16
.LBB8_37:
	ldr	r7, [r0, #216]
	ldr	r3, [r0, #208]
	mul	r7, r7, r4
	sub	r7, r1, r7, asr #16
	bic	r7, r7, r7, asr #31
	cmp	r7, #256
	movge	r7, r1
	mul	r6, r7, r7
	lsr	r6, r6, #8
	mul	r7, r6, r7
	mov	r6, #150
	lsr	r7, r7, #8
	mul	r7, r7, r6
	bic	r6, r2, r2, asr #31
	rsb	r5, r6, #256
	mov	r2, #0
	cmp	r1, r6
	movlo	r5, r2
	cmp	r4, r3
	sub	r7, r1, r7, lsr #8
	mul	r1, r7, r5
	lsr	r1, r1, #8
	bge	.LBB8_39
@ %bb.38:
	ldr	r0, [r0, #220]
	mov	r2, #256
	mul	r0, r0, r4
	sub	r0, r2, r0, asr #16
	bic	r0, r0, r0, asr #31
	cmp	r0, #256
	movlt	r2, r0
	lsl	r2, r2, #16
.LBB8_39:
	sub	r0, r2, r1
	add	r1, r0, #256
.LBB8_40:
	mov	r0, r1
	add	sp, sp, #20
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end8:
	.size	stamp_w, .Lfunc_end8-stamp_w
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

