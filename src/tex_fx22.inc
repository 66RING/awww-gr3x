@ 由 tools/build_tex.py 从 src/tex_fx22.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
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
	mov	r1, #128000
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
	sub	sp, sp, #788
	str	r0, [sp, #308]                  @ 4-byte Spill
	mov	r11, #0
	ldr	r7, [r0, #8]
	ldr	lr, [r0, #12]
	ldr	r0, [r1, #16]
	str	r2, [sp, #364]                  @ 4-byte Spill
	sub	r2, r0, #8
	str	r3, [sp, #360]                  @ 4-byte Spill
	cmn	r2, #7
	str	r1, [sp, #116]                  @ 4-byte Spill
	str	r11, [sp, #732]
	str	r11, [sp, #728]
	bhs	.LBB5_3
@ %bb.1:
	mov	r9, #0
	mov	r3, lr
	cmp	r0, #0
	bne	.LBB5_10
@ %bb.2:
	str	r7, [sp, #236]                  @ 4-byte Spill
	b	.LBB5_104
.LBB5_3:
	movw	r2, :lower16:(active_rect.AR-(.LPC5_0+8))
	movt	r2, :upper16:(active_rect.AR-(.LPC5_0+8))
.LPC5_0:
	add	r2, pc, r2
	ldrb	r0, [r2, r0, lsl #1]!
	ldrb	r2, [r2, #1]
	mul	r1, lr, r0
	mul	r3, r7, r2
	cmp	r3, r1
	bls	.LBB5_6
@ %bb.4:
	add	r0, r2, r1, lsl #1
	lsl	r1, r2, #1
	udiv	r0, r0, r1
	bic	r2, r0, #1
	cmp	r7, r2
	bls	.LBB5_9
@ %bb.5:
	sub	r0, r7, r2
	add	r1, sp, #732
	mov	r7, r2
	mov	r3, lr
	b	.LBB5_8
.LBB5_6:
	add	r1, r0, r3, lsl #1
	lsl	r0, r0, #1
	udiv	r0, r1, r0
	bic	r3, r0, #1
	cmp	lr, r3
	bls	.LBB5_9
@ %bb.7:
	sub	r0, lr, r3
	add	r1, sp, #728
.LBB5_8:
	mvn	r2, #1
	and	r0, r2, r0, lsr #1
	str	r0, [r1]
	ldr	r11, [sp, #728]
	ldr	r9, [sp, #732]
	b	.LBB5_10
.LBB5_9:
	mov	r9, #0
	mov	r3, lr
.LBB5_10:
	cmp	lr, #0
	str	r7, [sp, #236]                  @ 4-byte Spill
	str	r3, [sp, #440]                  @ 4-byte Spill
	beq	.LBB5_56
@ %bb.11:
	sub	r0, r9, #4
	add	r8, r11, r3
	str	r0, [sp, #456]                  @ 4-byte Spill
	sub	r0, r9, #3
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	add	r10, r9, r7
	str	r0, [sp, #460]                  @ 4-byte Spill
	sub	lr, r9, #2
	sub	r0, r9, #1
	mov	r1, #0
	mov	r6, #0
	b	.LBB5_13
.LBB5_12:                               @   in Loop: Header=BB5_13 Depth=1
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	add	r6, r6, #1
	ldr	r2, [r3, #12]
	cmp	r6, r2
	bhs	.LBB5_57
.LBB5_13:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_31 Depth 2
                                        @     Child Loop BB5_33 Depth 2
                                        @     Child Loop BB5_35 Depth 2
                                        @     Child Loop BB5_18 Depth 2
                                        @     Child Loop BB5_20 Depth 2
                                        @     Child Loop BB5_22 Depth 2
                                        @     Child Loop BB5_46 Depth 2
                                        @     Child Loop BB5_48 Depth 2
                                        @     Child Loop BB5_50 Depth 2
	ldr	r2, [r3]
	cmp	r6, r11
	ldr	r3, [r3, #16]
	mla	r3, r3, r6, r2
	blo	.LBB5_25
@ %bb.14:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r6, r8
	bhs	.LBB5_25
@ %bb.15:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r9, #0
	andsne	r2, r3, #3
	bne	.LBB5_36
@ %bb.16:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r2, r9
	mov	r5, r3
.LBB5_17:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r2, #16
	blo	.LBB5_19
.LBB5_18:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #16
	str	r1, [r5, #12]
	str	r1, [r5, #8]
	cmp	r2, #15
	str	r1, [r5, #4]
	str	r1, [r5], #16
	bhi	.LBB5_18
.LBB5_19:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r2, #4
	blo	.LBB5_21
.LBB5_20:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #4
	str	r1, [r5], #4
	cmp	r2, #3
	bhi	.LBB5_20
.LBB5_21:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r2, #0
	beq	.LBB5_23
.LBB5_22:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r1, [r5], #1
	subs	r2, r2, #1
	bne	.LBB5_22
.LBB5_23:                               @   in Loop: Header=BB5_13 Depth=1
	ldr	r2, [sp, #308]                  @ 4-byte Reload
	ldr	r2, [r2, #8]
	sub	r5, r2, r10
	add	r2, r3, r9
	ldr	r3, [sp, #236]                  @ 4-byte Reload
	add	r2, r2, r3
	tst	r2, #3
	cmpne	r5, #0
	bne	.LBB5_42
@ %bb.24:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r4, r5
	mov	r3, r2
	cmp	r4, #16
	bhs	.LBB5_46
	b	.LBB5_47
.LBB5_25:                               @   in Loop: Header=BB5_13 Depth=1
	ldr	r2, [sp, #308]                  @ 4-byte Reload
	tst	r3, #3
	ldr	r2, [r2, #8]
	cmpne	r2, #0
	bne	.LBB5_27
@ %bb.26:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r4, r2
	mov	r5, r3
	cmp	r4, #16
	bhs	.LBB5_31
	b	.LBB5_32
.LBB5_27:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r5, r3
	subs	r4, r2, #1
	strb	r1, [r5], #1
	beq	.LBB5_30
@ %bb.28:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r12, r5, #3
	strbne	r1, [r3, #1]
	addne	r5, r3, #2
	subsne	r4, r2, #2
	beq	.LBB5_30
@ %bb.29:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r7, r5, #3
	strbne	r1, [r3, #2]
	addne	r5, r3, #3
	subsne	r4, r2, #3
	bne	.LBB5_53
.LBB5_30:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #16
	blo	.LBB5_32
.LBB5_31:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #16
	str	r1, [r5, #12]
	str	r1, [r5, #8]
	cmp	r4, #15
	str	r1, [r5, #4]
	str	r1, [r5], #16
	bhi	.LBB5_31
.LBB5_32:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #4
	blo	.LBB5_34
.LBB5_33:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #4
	str	r1, [r5], #4
	cmp	r4, #3
	bhi	.LBB5_33
.LBB5_34:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #0
	beq	.LBB5_12
.LBB5_35:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r1, [r5], #1
	subs	r4, r4, #1
	bne	.LBB5_35
	b	.LBB5_12
.LBB5_36:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r5, r3
	cmp	r0, #0
	strb	r1, [r5], #1
	beq	.LBB5_51
@ %bb.37:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r2, r5, #3
	mov	r2, r0
	beq	.LBB5_17
@ %bb.38:                               @   in Loop: Header=BB5_13 Depth=1
	add	r5, r3, #2
	cmp	lr, #0
	strb	r1, [r3, #1]
	beq	.LBB5_52
@ %bb.39:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r2, r5, #3
	mov	r2, lr
	beq	.LBB5_17
@ %bb.40:                               @   in Loop: Header=BB5_13 Depth=1
	ldr	r7, [sp, #460]                  @ 4-byte Reload
	add	r5, r3, #3
	strb	r1, [r3, #2]
	cmp	r7, #0
	beq	.LBB5_55
@ %bb.41:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r2, r5, #3
	mov	r2, r7
	addne	r5, r3, #4
	ldrne	r2, [sp, #456]                  @ 4-byte Reload
	strbne	r1, [r3, #3]
	b	.LBB5_17
.LBB5_42:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r3, r2
	subs	r4, r5, #1
	strb	r1, [r3], #1
	beq	.LBB5_45
@ %bb.43:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r7, r3, #3
	strbne	r1, [r2, #1]
	addne	r3, r2, #2
	subsne	r4, r5, #2
	beq	.LBB5_45
@ %bb.44:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r7, r3, #3
	strbne	r1, [r2, #2]
	addne	r3, r2, #3
	subsne	r4, r5, #3
	bne	.LBB5_54
.LBB5_45:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #16
	blo	.LBB5_47
.LBB5_46:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #16
	str	r1, [r3, #12]
	str	r1, [r3, #8]
	cmp	r4, #15
	str	r1, [r3, #4]
	str	r1, [r3], #16
	bhi	.LBB5_46
.LBB5_47:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #4
	blo	.LBB5_49
.LBB5_48:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #4
	str	r1, [r3], #4
	cmp	r4, #3
	bhi	.LBB5_48
.LBB5_49:                               @   in Loop: Header=BB5_13 Depth=1
	cmp	r4, #0
	beq	.LBB5_12
.LBB5_50:                               @   Parent Loop BB5_13 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r1, [r3], #1
	subs	r4, r4, #1
	bne	.LBB5_50
	b	.LBB5_12
.LBB5_51:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r2, r0
	b	.LBB5_17
.LBB5_52:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r2, lr
	b	.LBB5_17
.LBB5_53:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r7, r5, #3
	subne	r4, r2, #4
	addne	r5, r3, #4
	strbne	r1, [r3, #3]
	cmp	r4, #16
	bhs	.LBB5_31
	b	.LBB5_32
.LBB5_54:                               @   in Loop: Header=BB5_13 Depth=1
	ands	r7, r3, #3
	subne	r4, r5, #4
	addne	r3, r2, #4
	strbne	r1, [r2, #3]
	cmp	r4, #16
	bhs	.LBB5_46
	b	.LBB5_47
.LBB5_55:                               @   in Loop: Header=BB5_13 Depth=1
	mov	r2, r7
	b	.LBB5_17
.LBB5_56:
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	mov	r2, #0
.LBB5_57:
	ldr	r1, [r3, #20]
	subs	r1, r1, #1
	movwne	r1, #1
	lsrs	r0, r2, r1
	str	r0, [sp, #460]                  @ 4-byte Spill
	beq	.LBB5_103
@ %bb.58:
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	sub	r4, r9, #2
	movw	r5, #32896
	sub	r6, r9, #3
	add	r0, r9, r0
	str	r0, [sp, #448]                  @ 4-byte Spill
	ldr	r0, [sp, #440]                  @ 4-byte Reload
	mov	r8, #0
	movt	r5, #32896
	mov	r7, #128
	add	r0, r11, r0
	str	r0, [sp, #452]                  @ 4-byte Spill
	sub	r0, r9, #4
	mov	r10, r4
	str	r0, [sp, #436]                  @ 4-byte Spill
	sub	r0, r9, #1
	str	r0, [sp, #444]                  @ 4-byte Spill
	str	r6, [sp, #456]                  @ 4-byte Spill
	b	.LBB5_60
.LBB5_59:                               @   in Loop: Header=BB5_60 Depth=1
	ldr	r6, [sp, #456]                  @ 4-byte Reload
	add	r8, r8, #1
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	mov	r4, r10
	cmp	r8, r0
	beq	.LBB5_103
.LBB5_60:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_73 Depth 2
                                        @     Child Loop BB5_75 Depth 2
                                        @     Child Loop BB5_77 Depth 2
                                        @     Child Loop BB5_93 Depth 2
                                        @     Child Loop BB5_95 Depth 2
                                        @     Child Loop BB5_97 Depth 2
                                        @     Child Loop BB5_84 Depth 2
                                        @     Child Loop BB5_86 Depth 2
                                        @     Child Loop BB5_88 Depth 2
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	ldr	r2, [r0, #16]
	ldr	r3, [r0, #20]
	ldr	r1, [r0, #4]
	mla	r12, r2, r8, r1
	subs	r1, r3, #1
	movwne	r1, #1
	cmp	r11, r8, lsl r1
	ldrls	r0, [sp, #452]                  @ 4-byte Reload
	lslls	r1, r8, r1
	cmpls	r1, r0
	blo	.LBB5_63
@ %bb.61:                               @   in Loop: Header=BB5_60 Depth=1
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	tst	r12, #3
	ldr	r2, [r0, #8]
	cmpne	r2, #0
	bne	.LBB5_80
@ %bb.62:                               @   in Loop: Header=BB5_60 Depth=1
	mov	lr, r2
	mov	r1, r12
	cmp	lr, #16
	bhs	.LBB5_84
	b	.LBB5_85
.LBB5_63:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r9, #0
	beq	.LBB5_71
@ %bb.64:                               @   in Loop: Header=BB5_60 Depth=1
	ldr	r0, [sp, #444]                  @ 4-byte Reload
	ands	r1, r12, #3
	beq	.LBB5_71
@ %bb.65:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r1, r12
	cmp	r0, #0
	strb	r7, [r1], #1
	beq	.LBB5_98
@ %bb.66:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r2, r1, #3
	mov	r2, r0
	beq	.LBB5_72
@ %bb.67:                               @   in Loop: Header=BB5_60 Depth=1
	add	r1, r12, #2
	cmp	r4, #0
	strb	r7, [r12, #1]
	beq	.LBB5_99
@ %bb.68:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r2, r1, #3
	mov	r2, r4
	beq	.LBB5_72
@ %bb.69:                               @   in Loop: Header=BB5_60 Depth=1
	add	r1, r12, #3
	cmp	r6, #0
	strb	r7, [r12, #2]
	beq	.LBB5_102
@ %bb.70:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r2, r1, #3
	mov	r2, r6
	addne	r1, r12, #4
	ldrne	r2, [sp, #436]                  @ 4-byte Reload
	strbne	r7, [r12, #3]
	b	.LBB5_72
.LBB5_71:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r2, r9
	mov	r1, r12
.LBB5_72:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r2, #16
	blo	.LBB5_74
.LBB5_73:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #16
	str	r5, [r1, #12]
	str	r5, [r1, #8]
	cmp	r2, #15
	str	r5, [r1, #4]
	str	r5, [r1], #16
	bhi	.LBB5_73
.LBB5_74:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r2, #4
	blo	.LBB5_76
.LBB5_75:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #4
	str	r5, [r1], #4
	cmp	r2, #3
	bhi	.LBB5_75
.LBB5_76:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r2, #0
	beq	.LBB5_78
.LBB5_77:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r1], #1
	subs	r2, r2, #1
	bne	.LBB5_77
.LBB5_78:                               @   in Loop: Header=BB5_60 Depth=1
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	ldr	r1, [r0, #8]
	ldr	r0, [sp, #448]                  @ 4-byte Reload
	sub	r3, r1, r0
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	add	r1, r12, r9
	add	r2, r1, r0
	tst	r2, #3
	cmpne	r3, #0
	bne	.LBB5_89
@ %bb.79:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r6, r3
	mov	r1, r2
	cmp	r6, #16
	bhs	.LBB5_93
	b	.LBB5_94
.LBB5_80:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r1, r12
	subs	lr, r2, #1
	strb	r7, [r1], #1
	beq	.LBB5_83
@ %bb.81:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r3, r1, #3
	strbne	r7, [r12, #1]
	addne	r1, r12, #2
	subsne	lr, r2, #2
	beq	.LBB5_83
@ %bb.82:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r3, r1, #3
	strbne	r7, [r12, #2]
	addne	r1, r12, #3
	subsne	lr, r2, #3
	bne	.LBB5_100
.LBB5_83:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	lr, #16
	blo	.LBB5_85
.LBB5_84:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	lr, lr, #16
	str	r5, [r1, #12]
	str	r5, [r1, #8]
	cmp	lr, #15
	str	r5, [r1, #4]
	str	r5, [r1], #16
	bhi	.LBB5_84
.LBB5_85:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	lr, #4
	blo	.LBB5_87
.LBB5_86:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	lr, lr, #4
	str	r5, [r1], #4
	cmp	lr, #3
	bhi	.LBB5_86
.LBB5_87:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	lr, #0
	beq	.LBB5_59
.LBB5_88:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r1], #1
	subs	lr, lr, #1
	bne	.LBB5_88
	b	.LBB5_59
.LBB5_89:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r1, r2
	subs	r6, r3, #1
	strb	r7, [r1], #1
	beq	.LBB5_92
@ %bb.90:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r0, r1, #3
	strbne	r7, [r2, #1]
	addne	r1, r2, #2
	subsne	r6, r3, #2
	beq	.LBB5_92
@ %bb.91:                               @   in Loop: Header=BB5_60 Depth=1
	ands	r0, r1, #3
	strbne	r7, [r2, #2]
	addne	r1, r2, #3
	subsne	r6, r3, #3
	bne	.LBB5_101
.LBB5_92:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r6, #16
	blo	.LBB5_94
.LBB5_93:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r6, r6, #16
	str	r5, [r1, #12]
	str	r5, [r1, #8]
	cmp	r6, #15
	str	r5, [r1, #4]
	str	r5, [r1], #16
	bhi	.LBB5_93
.LBB5_94:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r6, #4
	blo	.LBB5_96
.LBB5_95:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r6, r6, #4
	str	r5, [r1], #4
	cmp	r6, #3
	bhi	.LBB5_95
.LBB5_96:                               @   in Loop: Header=BB5_60 Depth=1
	cmp	r6, #0
	beq	.LBB5_59
.LBB5_97:                               @   Parent Loop BB5_60 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r1], #1
	subs	r6, r6, #1
	bne	.LBB5_97
	b	.LBB5_59
.LBB5_98:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r2, r0
	b	.LBB5_72
.LBB5_99:                               @   in Loop: Header=BB5_60 Depth=1
	mov	r2, r4
	b	.LBB5_72
.LBB5_100:                              @   in Loop: Header=BB5_60 Depth=1
	ands	r3, r1, #3
	subne	lr, r2, #4
	addne	r1, r12, #4
	strbne	r7, [r12, #3]
	cmp	lr, #16
	bhs	.LBB5_84
	b	.LBB5_85
.LBB5_101:                              @   in Loop: Header=BB5_60 Depth=1
	ands	r0, r1, #3
	subne	r6, r3, #4
	addne	r1, r2, #4
	strbne	r7, [r2, #3]
	cmp	r6, #16
	bhs	.LBB5_93
	b	.LBB5_94
.LBB5_102:                              @   in Loop: Header=BB5_60 Depth=1
	mov	r2, r6
	b	.LBB5_72
.LBB5_103:
	ldr	lr, [sp, #440]                  @ 4-byte Reload
.LBB5_104:
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	ldr	r1, [sp, #824]
	str	lr, [sp, #196]                  @ 4-byte Spill
	ldr	r12, [r0, #100]
	cmp	r12, #10
	bne	.LBB5_107
@ %bb.105:
	cmp	r1, #0
	bne	.LBB5_109
@ %bb.106:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	mov	r10, #0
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
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	mov	r0, #0
	str	r0, [sp, #192]                  @ 4-byte Spill
	b	.LBB5_180
.LBB5_107:
	cmp	r1, #0
	beq	.LBB5_168
@ %bb.108:
	cmp	r12, #36
	bne	.LBB5_168
.LBB5_109:
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	add	r4, lr, #1
	ldr	r6, [sp, #728]
	sub	r2, lr, #1
	str	r6, [sp, #376]                  @ 4-byte Spill
	mov	r11, #2
	ldr	r0, [r0, #48]
	mov	r10, #4
	str	r0, [sp, #460]                  @ 4-byte Spill
	mvn	r5, #0
	add	r1, r0, #524
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	add	r1, r1, #68608
	ldr	r6, [sp, #732]
	add	r9, r0, #1
	sub	r3, r0, #1
	mov	r0, #5
	str	r6, [sp, #392]                  @ 4-byte Spill
	b	.LBB5_111
.LBB5_110:                              @   in Loop: Header=BB5_111 Depth=1
	add	r11, r11, #1
	sub	r5, r5, #1
	add	r4, r4, #1
	add	r9, r9, #1
	add	r0, r0, #2
	add	r10, r10, #2
	cmp	r11, #65
	beq	.LBB5_168
.LBB5_111:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r2, r11
	udiv	r8, r7, r11
	cmp	r8, #2048
	bhi	.LBB5_110
@ %bb.112:                              @   in Loop: Header=BB5_111 Depth=1
	add	r6, r3, r11
	str	r6, [sp, #432]                  @ 4-byte Spill
	udiv	r6, r6, r11
	cmp	r6, #1024
	bhi	.LBB5_110
@ %bb.113:                              @   in Loop: Header=BB5_111 Depth=1
	mul	r7, r8, r6
	cmp	r7, #94208
	bhi	.LBB5_110
@ %bb.114:
	str	r0, [sp, #372]                  @ 4-byte Spill
	mov	r3, lr
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	movw	r2, #10000
	ldrh	r7, [r1]
	mul	r2, r11, r2
	cmp	r0, lr
	movhi	r3, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	mul	r3, r3, r7
	str	r5, [sp, #356]                  @ 4-byte Spill
	mov	r7, #2
	ldr	r0, [r0, #52]
	mov	r5, #256
	str	r0, [sp, #396]                  @ 4-byte Spill
	ldrh	r0, [r1, #2]
	str	r0, [sp, #456]                  @ 4-byte Spill
	lsl	r3, r3, #4
	ldrh	r0, [r1, #6]
	udiv	r2, r3, r2
	str	r0, [sp, #444]                  @ 4-byte Spill
	mul	r2, r2, r2
	ldrh	r0, [r1, #4]
	mvn	r3, #0
	mov	r1, #1
	str	r6, [sp, #416]                  @ 4-byte Spill
	str	r0, [sp, #440]                  @ 4-byte Spill
.LBB5_115:                              @ =>This Inner Loop Header: Depth=1
	mul	r0, r5, r7
	subs	r0, r0, r2
	mlsls	r0, r5, r7, r2
	add	r5, r5, #256
	cmp	r0, r3
	sublo	r1, r7, #1
	add	r7, r7, #1
	movlo	r3, r0
	cmp	r7, #66
	bne	.LBB5_115
@ %bb.116:
	ldr	r0, [sp, #396]                  @ 4-byte Reload
	cmp	r12, #10
	str	r0, [sp, #24]
	add	r2, r0, #94208
	add	r5, r0, #96256
	ldr	r0, [sp, #416]                  @ 4-byte Reload
	str	r0, [sp, #12]
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	str	r0, [sp]
	mov	r0, #68608
	movweq	r0, #15104
	str	r1, [sp, #20]
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	movteq	r0, #1
	str	r2, [sp, #428]                  @ 4-byte Spill
	add	r6, r1, r0
	str	r2, [sp, #28]
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	ldr	r2, [sp, #392]                  @ 4-byte Reload
	mov	r1, r6
	ldr	r3, [sp, #376]                  @ 4-byte Reload
	str	r5, [sp, #32]
	str	r8, [sp, #16]
	str	r11, [sp, #8]
	str	lr, [sp, #4]
	bl	hl_map
	lsl	r3, r11, #1
	mov	r0, #0
	mov	r1, #0
.LBB5_117:                              @ =>This Inner Loop Header: Depth=1
	udiv	r2, r0, r3
	add	r0, r0, #256
	strb	r2, [r5, r1]
	add	r1, r1, #1
	cmp	r10, r1
	bne	.LBB5_117
@ %bb.118:
	ldr	lr, [sp, #196]                  @ 4-byte Reload
	ldr	r2, [sp, #416]                  @ 4-byte Reload
	cmp	lr, #0
	str	r3, [sp, #424]                  @ 4-byte Spill
	str	r5, [sp, #400]                  @ 4-byte Spill
	beq	.LBB5_168
@ %bb.119:
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	sub	r1, r2, #1
	str	r1, [sp, #408]                  @ 4-byte Spill
	add	r0, r0, #3328
	str	r11, [sp, #368]                 @ 4-byte Spill
	add	r0, r0, #65536
	str	r0, [sp, #460]                  @ 4-byte Spill
	udiv	r0, r9, r11
	str	r6, [sp, #452]                  @ 4-byte Spill
	str	r0, [sp, #388]                  @ 4-byte Spill
	ldr	r0, [sp, #428]                  @ 4-byte Reload
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #352]                  @ 4-byte Spill
	udiv	r0, r4, r11
	sub	r0, r0, #1
	str	r0, [sp, #384]                  @ 4-byte Spill
	sub	r0, r8, #1
	ldr	r8, [sp, #376]                  @ 4-byte Reload
	str	r0, [sp, #412]                  @ 4-byte Spill
	mov	r0, #0
	b	.LBB5_121
.LBB5_120:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r0, [sp, #436]                  @ 4-byte Reload
	add	r8, r8, #1
	ldr	lr, [sp, #196]                  @ 4-byte Reload
	ldr	r2, [sp, #416]                  @ 4-byte Reload
	add	r0, r0, #1
	cmp	r0, lr
	beq	.LBB5_168
.LBB5_121:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_125 Depth 2
                                        @     Child Loop BB5_134 Depth 2
                                        @     Child Loop BB5_145 Depth 2
                                        @       Child Loop BB5_150 Depth 3
                                        @     Child Loop BB5_163 Depth 2
	str	r0, [sp, #436]                  @ 4-byte Spill
	rsb	r0, r11, r0, lsl #1
	mov	r5, #0
	mov	r1, #0
	cmn	r0, #-2147483646
	bhi	.LBB5_123
@ %bb.122:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r3, [sp, #424]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r3
	mls	r0, r1, r3, r0
	ldr	r3, [sp, #400]                  @ 4-byte Reload
	ldrb	r5, [r3, r0]
.LBB5_123:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r0, [sp, #412]                  @ 4-byte Reload
	ldr	lr, [sp, #308]                  @ 4-byte Reload
	cmp	r1, r0
	mov	r0, #0
	movhs	r5, r0
	ldr	r10, [sp, #236]                 @ 4-byte Reload
	cmp	r5, #0
	mov	r12, r5
	ldr	r0, [sp, #432]                  @ 4-byte Reload
	movne	r12, r2
	cmp	r11, r0
	bhi	.LBB5_120
@ %bb.124:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r0, [sp, #384]                  @ 4-byte Reload
	lsl	r4, r5, #8
	ldr	r7, [sp, #388]                  @ 4-byte Reload
	cmp	r1, r0
	ldr	r2, [sp, #428]                  @ 4-byte Reload
	movhs	r1, r0
	ldr	r0, [sp, #396]                  @ 4-byte Reload
	mla	r1, r7, r1, r0
	mov	r0, #65536
	sub	r3, r0, r5, lsl #8
	mov	r5, #0
.LBB5_125:                              @   Parent Loop BB5_121 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r1]
	subs	r7, r7, #1
	ldrb	r6, [r1, r12]
	add	r1, r1, #1
	mul	r0, r3, r0
	mla	r0, r4, r6, r0
	orr	r5, r5, r0, lsr #8
	lsr	r0, r0, #8
	strh	r0, [r2], #2
	bne	.LBB5_125
@ %bb.126:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	cmp	r5, #0
	beq	.LBB5_120
@ %bb.127:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r0, [sp, #376]                  @ 4-byte Reload
	ldr	r7, [sp, #436]                  @ 4-byte Reload
	ldr	r1, [lr, #16]
	add	r2, r7, r0
	ldr	r0, [lr]
	ldr	r3, [lr, #20]
	cmp	r3, #1
	bne	.LBB5_129
@ %bb.128:                              @   in Loop: Header=BB5_121 Depth=1
	mul	r2, r1, r2
	ldr	r3, [lr, #4]
	add	r2, r3, r2
	b	.LBB5_131
.LBB5_129:                              @   in Loop: Header=BB5_121 Depth=1
	mov	r3, #0
	tst	r7, #1
	str	r3, [sp, #448]                  @ 4-byte Spill
	bne	.LBB5_132
@ %bb.130:                              @   in Loop: Header=BB5_121 Depth=1
	lsr	r2, r2, #1
	ldr	r3, [lr, #4]
	mla	r2, r1, r2, r3
.LBB5_131:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r3, [sp, #392]                  @ 4-byte Reload
	add	r2, r2, r3
	str	r2, [sp, #448]                  @ 4-byte Spill
.LBB5_132:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	lr, [sp, #448]                  @ 4-byte Reload
	cmp	r10, #0
	beq	.LBB5_120
@ %bb.133:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r2, [sp, #392]                  @ 4-byte Reload
	mov	r9, #0
	ldr	r3, [sp, #428]                  @ 4-byte Reload
	add	r0, r0, r2
	mla	r12, r1, r8, r0
	ldr	r0, [sp, #356]                  @ 4-byte Reload
	mov	r1, #2
.LBB5_134:                              @   Parent Loop BB5_121 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r12, r9]
	ldrb	r7, [r3, #1]
	ldrb	r2, [r6, r5]
	cmp	r7, r2
	bls	.LBB5_140
@ %bb.135:                              @   in Loop: Header=BB5_134 Depth=2
	sub	r2, r7, r2
	ldr	r7, [sp, #460]                  @ 4-byte Reload
	ldrb	r4, [r7, r2]
	cmp	r4, #0
	beq	.LBB5_140
@ %bb.136:                              @   in Loop: Header=BB5_134 Depth=2
	cmp	lr, #0
	beq	.LBB5_139
@ %bb.137:                              @   in Loop: Header=BB5_134 Depth=2
	ands	r2, r9, #1
	bne	.LBB5_139
@ %bb.138:                              @   in Loop: Header=BB5_134 Depth=2
	mov	r2, lr
	ldr	r6, [sp, #440]                  @ 4-byte Reload
	ldrb	r7, [r2, r9]!
	sub	r6, r6, r7
	mul	r6, r6, r4
	add	r6, r6, #128
	add	r7, r7, r6, lsr #8
	strb	r7, [r2]
	ldrb	r7, [r2, #1]
	ldr	r6, [sp, #444]                  @ 4-byte Reload
	sub	r6, r6, r7
	mul	r6, r6, r4
	add	r6, r6, #128
	add	r7, r7, r6, lsr #8
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	strb	r7, [r2, #1]
.LBB5_139:                              @   in Loop: Header=BB5_134 Depth=2
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	eor	r2, r5, #255
	mul	r2, r2, r7
	mul	r2, r2, r4
	add	r2, r2, #32768
	add	r2, r5, r2, lsr #16
	strb	r2, [r12, r9]
.LBB5_140:                              @   in Loop: Header=BB5_134 Depth=2
	add	r9, r9, #1
	add	r0, r0, #2
	cmp	r9, r10
	bhs	.LBB5_142
@ %bb.141:                              @   in Loop: Header=BB5_134 Depth=2
	add	r2, r1, #2
	cmp	r1, r11
	mov	r1, r2
	blo	.LBB5_134
.LBB5_142:                              @   in Loop: Header=BB5_121 Depth=1
	cmp	r9, r10
	bhs	.LBB5_120
@ %bb.143:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r2, [sp, #424]                  @ 4-byte Reload
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	udiv	r4, r0, r2
	cmp	r4, r1
	bhs	.LBB5_159
@ %bb.144:                              @   in Loop: Header=BB5_121 Depth=1
	mls	r0, r4, r2, r0
	add	r1, lr, #1
	str	r1, [sp, #420]                  @ 4-byte Spill
	str	r8, [sp, #404]                  @ 4-byte Spill
.LBB5_145:                              @   Parent Loop BB5_121 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_150 Depth 3
	ldr	r3, [sp, #428]                  @ 4-byte Reload
	sub	r1, r2, r0
	add	r5, r1, #1
	add	r1, r3, r4, lsl #1
	add	r4, r4, #1
	add	r2, r9, r5, lsr #1
	add	r7, r3, r4, lsl #1
	ldrh	r1, [r1]
	cmp	r2, r10
	ldrh	r8, [r7]
	movhs	r2, r10
	orrs	r7, r8, r1
	beq	.LBB5_155
@ %bb.146:                              @   in Loop: Header=BB5_145 Depth=2
	cmp	r9, r2
	bhs	.LBB5_157
@ %bb.147:                              @   in Loop: Header=BB5_145 Depth=2
	ldr	r2, [sp, #372]                  @ 4-byte Reload
	str	r5, [sp, #380]                  @ 4-byte Spill
	sub	r2, r2, r0
	add	lr, r9, r2, lsr #1
	ldr	r2, [sp, #400]                  @ 4-byte Reload
	cmp	r10, lr
	movlo	lr, r10
	add	r10, r2, r0
	b	.LBB5_150
.LBB5_148:                              @   in Loop: Header=BB5_150 Depth=3
	ldr	r6, [sp, #456]                  @ 4-byte Reload
	eor	r2, r11, #255
	mul	r2, r2, r6
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	mul	r2, r2, r5
	add	r2, r2, #32768
	add	r2, r11, r2, lsr #16
	strb	r2, [r12, r9]
.LBB5_149:                              @   in Loop: Header=BB5_150 Depth=3
	add	r9, r9, #1
	cmp	lr, r9
	beq	.LBB5_156
.LBB5_150:                              @   Parent Loop BB5_121 Depth=1
                                        @     Parent Loop BB5_145 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r2, [r10], #2
	ldrb	r11, [r12, r9]
	mul	r5, r2, r8
	rsb	r2, r2, #256
	mla	r2, r2, r1, r5
	ldrb	r5, [r6, r11]
	cmp	r5, r2, lsr #16
	bhs	.LBB5_149
@ %bb.151:                              @   in Loop: Header=BB5_150 Depth=3
	lsr	r2, r2, #16
	ldr	r3, [sp, #460]                  @ 4-byte Reload
	sub	r2, r2, r5
	ldrb	r5, [r3, r2]
	cmp	r5, #0
	beq	.LBB5_149
@ %bb.152:                              @   in Loop: Header=BB5_150 Depth=3
	ldr	r2, [sp, #448]                  @ 4-byte Reload
	cmp	r2, #0
	beq	.LBB5_148
@ %bb.153:                              @   in Loop: Header=BB5_150 Depth=3
	ands	r2, r9, #1
	bne	.LBB5_148
@ %bb.154:                              @   in Loop: Header=BB5_150 Depth=3
	ldr	r2, [sp, #420]                  @ 4-byte Reload
	ldr	r7, [sp, #444]                  @ 4-byte Reload
	ldrb	r6, [r2, r9]!
	sub	r7, r7, r6
	mul	r7, r7, r5
	add	r7, r7, #128
	add	r6, r6, r7, lsr #8
	strb	r6, [r2]
	ldrb	r6, [r2, #-1]
	ldr	r7, [sp, #440]                  @ 4-byte Reload
	sub	r7, r7, r6
	mul	r7, r7, r5
	add	r7, r7, #128
	add	r6, r6, r7, lsr #8
	strb	r6, [r2, #-1]
	b	.LBB5_148
.LBB5_155:                              @   in Loop: Header=BB5_145 Depth=2
	mov	r9, r2
	b	.LBB5_157
.LBB5_156:                              @   in Loop: Header=BB5_145 Depth=2
	mov	r9, lr
	ldr	r10, [sp, #236]                 @ 4-byte Reload
	ldr	r11, [sp, #368]                 @ 4-byte Reload
	ldr	lr, [sp, #448]                  @ 4-byte Reload
	ldr	r5, [sp, #380]                  @ 4-byte Reload
.LBB5_157:                              @   in Loop: Header=BB5_145 Depth=2
	ldr	r8, [sp, #404]                  @ 4-byte Reload
	cmp	r9, r10
	bhs	.LBB5_120
@ %bb.158:                              @   in Loop: Header=BB5_145 Depth=2
	ldr	r2, [sp, #424]                  @ 4-byte Reload
	bic	r1, r5, #1
	sub	r0, r0, r2
	add	r0, r0, r1
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	cmp	r4, r1
	blo	.LBB5_145
.LBB5_159:                              @   in Loop: Header=BB5_121 Depth=1
	ldr	r0, [sp, #352]                  @ 4-byte Reload
	ldrh	r0, [r0]
	cmp	r0, #256
	blo	.LBB5_120
@ %bb.160:                              @   in Loop: Header=BB5_121 Depth=1
	lsr	r0, r0, #8
	b	.LBB5_163
.LBB5_161:                              @   in Loop: Header=BB5_163 Depth=2
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	eor	r2, r1, #255
	mul	r2, r2, r7
	mul	r2, r2, r5
	add	r2, r2, #32768
	add	r1, r1, r2, lsr #16
	strb	r1, [r12, r9]
.LBB5_162:                              @   in Loop: Header=BB5_163 Depth=2
	add	r9, r9, #1
	cmp	r10, r9
	beq	.LBB5_120
.LBB5_163:                              @   Parent Loop BB5_121 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r12, r9]
	ldrb	r2, [r6, r1]
	cmp	r0, r2
	bls	.LBB5_162
@ %bb.164:                              @   in Loop: Header=BB5_163 Depth=2
	ldr	r3, [sp, #460]                  @ 4-byte Reload
	sub	r2, r0, r2
	ldrb	r5, [r3, r2]
	cmp	r5, #0
	beq	.LBB5_162
@ %bb.165:                              @   in Loop: Header=BB5_163 Depth=2
	cmp	lr, #0
	beq	.LBB5_161
@ %bb.166:                              @   in Loop: Header=BB5_163 Depth=2
	ands	r2, r9, #1
	bne	.LBB5_161
@ %bb.167:                              @   in Loop: Header=BB5_163 Depth=2
	mov	r2, lr
	ldr	r6, [sp, #440]                  @ 4-byte Reload
	ldrb	r7, [r2, r9]!
	sub	r6, r6, r7
	mul	r6, r6, r5
	add	r6, r6, #128
	add	r7, r7, r6, lsr #8
	strb	r7, [r2]
	ldrb	r7, [r2, #1]
	ldr	r6, [sp, #444]                  @ 4-byte Reload
	sub	r6, r6, r7
	mul	r6, r6, r5
	add	r6, r6, #128
	add	r7, r7, r6, lsr #8
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	strb	r7, [r2, #1]
	b	.LBB5_161
.LBB5_168:
	ldr	r10, [sp, #824]
	mov	r0, #0
	str	r0, [sp, #192]                  @ 4-byte Spill
	cmp	r10, #0
	movwne	r10, #1
	beq	.LBB5_179
@ %bb.169:
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r5, [sp, #116]                  @ 4-byte Reload
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	ldr	r1, [r5, #8]
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	cmp	r1, #0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
	beq	.LBB5_181
@ %bb.170:
	ldr	r12, [r5, #48]
	mov	r2, #4
	str	r2, [sp, #200]                  @ 4-byte Spill
	sub	r9, r1, #1
	add	r0, r12, #3584
	ldr	r3, [sp, #728]
	ldr	r2, [sp, #732]
	add	r8, r0, #65536
	mov	r0, #2
	movw	r7, #20000
	movw	r4, #10000
.LBB5_171:                              @ =>This Inner Loop Header: Depth=1
	mov	r6, r0
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	add	r0, r0, r6
	sub	r0, r0, #1
	udiv	r5, r0, r6
	add	r0, lr, r6
	sub	r0, r0, #1
	str	r5, [sp, #172]                  @ 4-byte Spill
	udiv	r10, r0, r6
	mul	r0, r10, r5
	cmp	r0, #94208
	mov	r0, #0
	movwls	r0, #1
	cmp	r5, #1024
	mov	r5, #0
	movwls	r5, #1
	and	r0, r5, r0
	cmp	r10, #2048
	mov	r5, #0
	movwls	r5, #1
	ands	r0, r5, r0
	str	r0, [sp, #192]                  @ 4-byte Spill
	bne	.LBB5_173
@ %bb.172:                              @   in Loop: Header=BB5_171 Depth=1
	ldr	r0, [sp, #200]                  @ 4-byte Reload
                                        @ implicit-def: $r5
                                        @ kill: killed $r5
	add	r7, r7, r4
                                        @ implicit-def: $r5
                                        @ kill: killed $r5
	add	r0, r0, #2
	str	r0, [sp, #200]                  @ 4-byte Spill
	add	r0, r6, #1
                                        @ implicit-def: $r5
                                        @ kill: killed $r5
                                        @ implicit-def: $r5
	cmp	r0, #65
                                        @ kill: killed $r5
                                        @ implicit-def: $r5
                                        @ kill: killed $r5
	bne	.LBB5_171
	b	.LBB5_178
.LBB5_173:
	add	r1, r8, r1, lsl #1
	mov	r11, r6
	ldr	r6, [sp, #236]                  @ 4-byte Reload
	mov	r0, lr
	ldrh	r1, [r1, #4]
	mvn	r4, #0
	cmp	r6, lr
	mov	r5, #2
	movhi	r0, r6
	mul	r0, r0, r1
	mov	r1, #1
	lsl	r0, r0, #4
	udiv	r0, r0, r7
	mul	r7, r0, r0
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	ldr	r0, [r0, #52]
	str	r0, [sp, #92]                   @ 4-byte Spill
	mov	r0, #256
.LBB5_174:                              @ =>This Inner Loop Header: Depth=1
	mul	r6, r0, r5
	subs	r6, r6, r7
	mlsls	r6, r0, r5, r7
	add	r0, r0, #256
	cmp	r6, r4
	sublo	r1, r5, #1
	add	r5, r5, #1
	movlo	r4, r6
	cmp	r5, #66
	bne	.LBB5_174
@ %bb.175:
	ldr	r4, [sp, #92]                   @ 4-byte Reload
	str	r1, [sp, #20]
	add	r0, r4, #96256
	str	r0, [sp, #100]                  @ 4-byte Spill
	str	r0, [sp, #32]
	add	r0, r4, #94208
	str	r0, [sp, #148]                  @ 4-byte Spill
	str	r0, [sp, #28]
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	str	r0, [sp, #12]
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	str	r0, [sp]
	add	r0, r12, r9, lsl #8
	add	r0, r0, #1536
	str	r4, [sp, #24]
	add	r1, r0, #65536
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	str	r10, [sp, #16]
	str	r11, [sp, #8]
	str	lr, [sp, #4]
	bl	hl_map
	ldr	r5, [sp, #200]                  @ 4-byte Reload
	lsl	r0, r9, #8
	mov	r1, #0
	mov	r2, #96256
	mov	r3, #0
.LBB5_176:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r4, r3
	udiv	r6, r1, r5
	add	r3, r3, #1
	add	r1, r1, #256
	cmp	r5, r3
	strb	r6, [r7, r2]
	bne	.LBB5_176
@ %bb.177:
	ldr	r1, [sp, #116]                  @ 4-byte Reload
	mov	r6, r11
	ldr	lr, [sp, #196]                  @ 4-byte Reload
	ldr	r1, [r1, #48]
	add	r0, r1, r0
	add	r0, r0, #2304
	add	r0, r0, #65536
	str	r0, [sp, #176]                  @ 4-byte Spill
	add	r0, r8, r9, lsl #1
	ldrh	r0, [r0]
	str	r0, [sp, #88]                   @ 4-byte Spill
.LBB5_178:
	sub	r0, r10, #1
	mov	r10, #1
	str	r6, [sp, #120]                  @ 4-byte Spill
	str	r0, [sp, #108]                  @ 4-byte Spill
	b	.LBB5_180
.LBB5_179:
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
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
                                        @ implicit-def: $r0
                                        @ kill: killed $r0
.LBB5_180:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
.LBB5_181:
	ldr	r2, [r5, #104]
	mov	r0, #0
	ldr	r9, [sp, #236]                  @ 4-byte Reload
	cmp	r2, #0
	str	r0, [sp, #168]                  @ 4-byte Spill
	str	r2, [sp, #164]                  @ 4-byte Spill
	beq	.LBB5_189
@ %bb.182:
	ldr	r0, [sp, #732]
	mov	r1, lr
	str	r0, [sp, #96]                   @ 4-byte Spill
	mul	r0, lr, lr
	movw	r4, #0
	movt	r4, #4092
	and	r3, r9, #1
	add	r6, r3, r9, lsr #1
	mov	r7, #0
	cmp	r6, #4096
	ubfx	lr, r0, #9, #22
	mul	r0, r9, r9
	ubfx	r0, r0, #9, #22
	udiv	r0, r4, r0
	str	r0, [sp, #204]                  @ 4-byte Spill
	ldr	r0, [r5, #48]
	add	r0, r0, r2, lsl #11
	add	r0, r0, #1568
	add	r2, r0, #65536
	ldr	r0, [sp, #728]
	str	r2, [sp, #212]                  @ 4-byte Spill
	add	r0, r1, r0, lsl #1
	rsb	r8, r0, #0
	mov	r0, #0
	movwls	r0, #1
	and	r0, r10, r0
	cmp	r0, #1
	bne	.LBB5_190
@ %bb.183:
	ldr	r11, [r5, #52]
	mov	r12, r9
	ldr	r7, [sp, #204]                  @ 4-byte Reload
	cmp	r6, #0
	add	r9, r11, #98304
	beq	.LBB5_186
@ %bb.184:
	rsb	r4, r12, #1
	movw	r1, #1023
	mov	r5, r9
.LBB5_185:                              @ =>This Inner Loop Header: Depth=1
	mul	r2, r4, r4
	add	r4, r4, #4
	umull	r2, r0, r2, r7
	lsr	r2, r2, #28
	orr	r0, r2, r0, lsl #4
	cmp	r0, r1
	movhs	r0, r1
	subs	r6, r6, #1
	strh	r0, [r5], #2
	bne	.LBB5_185
.LBB5_186:
	add	r7, r11, #107520
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r5, [sp, #212]                  @ 4-byte Reload
	mov	r0, #0
	movw	r1, #1023
	mov	r4, r7
	str	r9, [sp, #724]
.LBB5_187:                              @ =>This Inner Loop Header: Depth=1
	cmp	r0, r1
	movw	r2, #1023
	movlo	r2, r0
	add	r0, r0, #1
	add	r2, r5, r2, lsl #1
	cmp	r0, #2048
	ldrh	r2, [r2]
	strh	r2, [r4], #2
	bne	.LBB5_187
@ %bb.188:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	movw	r4, #0
	add	r0, sp, #720
	mov	r9, r12
	movt	r4, #4092
	b	.LBB5_191
.LBB5_189:
	mov	r0, #1
                                        @ implicit-def: $r1
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	str	r0, [sp, #136]                  @ 4-byte Spill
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
	str	r0, [sp, #132]                  @ 4-byte Spill
	b	.LBB5_192
.LBB5_190:
	add	r0, sp, #724
	ldr	r6, [sp, #308]                  @ 4-byte Reload
.LBB5_191:
	ldr	r1, [sp, #96]                   @ 4-byte Reload
	str	r7, [r0]
	add	r0, r8, #1
	str	r0, [sp, #136]                  @ 4-byte Spill
	eor	r0, r3, #1
	add	r1, r9, r1, lsl #1
	str	r1, [sp, #396]                  @ 4-byte Spill
	udiv	r1, r4, lr
	str	r0, [sp, #128]                  @ 4-byte Spill
	str	r1, [sp, #132]                  @ 4-byte Spill
	lsr	r1, r9, #1
.LBB5_192:
	ldr	r11, [r5, #12]
	str	r1, [sp, #220]                  @ 4-byte Spill
	cmp	r11, #0
	beq	.LBB5_196
@ %bb.193:
	ldr	r8, [r5, #20]
	movw	r0, #2100
	sub	r0, r8, r0
	cmn	r0, #100
	blo	.LBB5_196
@ %bb.194:
	ldr	lr, [r5, #24]
	sub	r0, lr, #13
	cmn	r0, #12
	ldrhs	r12, [r5, #28]
	subhs	r0, r12, #32
	cmnhs	r0, #31
	blo	.LBB5_196
@ %bb.195:
	ldr	r0, [r5, #32]
	str	r0, [sp, #456]                  @ 4-byte Spill
	cmp	r0, #23
	ldrls	r0, [r5, #36]
	strls	r0, [sp, #452]                  @ 4-byte Spill
	cmpls	r0, #59
	bls	.LBB5_434
.LBB5_196:
	ldr	r1, [r5, #4]
	cmp	r1, #0
	mov	r0, r1
	movwne	r0, #1
	and	r0, r10, r0
	str	r0, [sp, #160]                  @ 4-byte Spill
	cmp	r0, #1
	bne	.LBB5_200
@ %bb.197:
	ldr	r12, [r5, #48]
	ldr	r3, [r5, #52]
	add	r1, r12, r1, lsl #9
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	ldr	r0, [sp, #364]                  @ 4-byte Reload
	add	r2, r1, #65024
	add	r1, r3, #106496
	mov	r3, #0
.LBB5_198:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r2, r3
	ldrsh	r7, [r7]
	mul	r7, r0, r7
	str	r7, [r1, r3, lsl #1]
	add	r3, r3, #2
	cmp	r3, #512
	bne	.LBB5_198
@ %bb.199:
	str	r1, [sp, #468]
	mov	r1, #0
	cmp	r0, #256
	ldr	r2, [sp, #360]                  @ 4-byte Reload
	ldreq	r1, [r5, #4]
	mov	r7, r9
	str	r2, [sp, #472]
	str	r12, [sp, #464]
	addeq	r0, r12, r1, lsl #16
	addeq	r1, r0, #16384
	str	r1, [sp, #476]
	b	.LBB5_201
.LBB5_200:
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	mov	r7, r9
	ldr	r1, [sp, #192]                  @ 4-byte Reload
	cmp	r0, #0
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	movwne	r0, #1
	orr	r0, r1, r0
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	orr	r0, r0, r1
	cmp	r0, #1
	bne	.LBB5_433
.LBB5_201:
	add	r12, sp, #680
	ldr	r5, [sp, #168]                  @ 4-byte Reload
	ldr	r8, [sp, #732]
	ldm	r12, {r0, r1, r12}
	cmp	r5, #0
	mov	r11, r5
	ldr	r3, [sp, #692]
	subne	r5, r0, r8
	ldr	r9, [sp, #728]
	mov	r0, r4
	subne	r11, r1, r8
	subne	r0, r3, r9
	str	r0, [sp, #156]                  @ 4-byte Spill
	mov	r0, r4
	subne	r0, r12, r9
	cmp	r4, #0
	str	r0, [sp, #140]                  @ 4-byte Spill
	beq	.LBB5_433
@ %bb.202:
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	mov	r1, r7
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	mov	r10, #0
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	cmp	r0, #0
	movwne	r0, #1
	cmp	r7, #0
	str	r7, [sp, #236]                  @ 4-byte Spill
	add	r4, r2, r3, lsl #1
	ldr	r7, [sp, #396]                  @ 4-byte Reload
	movwne	r1, #1
	and	r0, r1, r0
	str	r0, [sp, #80]                   @ 4-byte Spill
	rsb	r0, r7, r4, lsl #1
	ldr	r1, [sp, #204]                  @ 4-byte Reload
	add	r0, r0, #1
	ldr	r12, [sp, #156]                 @ 4-byte Reload
	str	r4, [sp, #52]                   @ 4-byte Spill
	mul	r0, r0, r0
	str	r9, [sp, #216]                  @ 4-byte Spill
	str	r8, [sp, #208]                  @ 4-byte Spill
	str	r11, [sp, #188]                 @ 4-byte Spill
	str	r5, [sp, #184]                  @ 4-byte Spill
	str	r9, [sp, #180]                  @ 4-byte Spill
	umull	r0, r1, r0, r1
	lsr	r0, r0, #28
	orr	r0, r0, r1, lsl #4
	str	r0, [sp, #60]                   @ 4-byte Spill
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	sub	r1, r0, #1
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	str	r1, [sp, #104]                  @ 4-byte Spill
	add	r0, r0, r1, lsl #1
	str	r0, [sp, #44]                   @ 4-byte Spill
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	cmp	r0, r12
	mov	r0, #0
	movwlo	r0, #1
	and	r0, r1, r0
	str	r0, [sp, #112]                  @ 4-byte Spill
	rsb	r0, r7, r2, lsl #1
	add	r0, r0, #1
	str	r0, [sp, #68]                   @ 4-byte Spill
	sub	r0, r4, #1
	str	r0, [sp, #84]                   @ 4-byte Spill
	ldr	r0, [sp, #724]
	str	r0, [sp, #144]                  @ 4-byte Spill
	add	r0, r0, r3, lsl #1
	str	r0, [sp, #76]                   @ 4-byte Spill
	sub	r0, r0, #2
	str	r0, [sp, #64]                   @ 4-byte Spill
	lsl	r0, r3, #2
	add	r0, r0, r2, lsl #1
	sub	r0, r0, r7
	sub	r0, r0, #3
	str	r0, [sp, #56]                   @ 4-byte Spill
	add	r0, r2, #1
	str	r0, [sp, #72]                   @ 4-byte Spill
	add	r0, sp, #736
	add	r1, r0, #12
	str	r1, [sp, #344]                  @ 4-byte Spill
	add	r1, sp, #752
	add	r2, r1, #12
	str	r2, [sp, #340]                  @ 4-byte Spill
	add	r2, sp, #768
	add	r4, r2, #12
	str	r4, [sp, #336]                  @ 4-byte Spill
	add	r4, r0, #8
	orr	r0, r0, #4
	str	r0, [sp, #320]                  @ 4-byte Spill
	orr	r0, r1, #4
	str	r0, [sp, #316]                  @ 4-byte Spill
	orr	r0, r2, #4
	str	r0, [sp, #312]                  @ 4-byte Spill
	sub	r0, r12, #1
	str	r0, [sp, #152]                  @ 4-byte Spill
	lsl	r0, r3, #1
	str	r4, [sp, #332]                  @ 4-byte Spill
	add	r4, r1, #8
	str	r0, [sp, #48]                   @ 4-byte Spill
	ldr	r0, [sp, #720]
	str	r4, [sp, #328]                  @ 4-byte Spill
	add	r4, r2, #8
	str	r4, [sp, #324]                  @ 4-byte Spill
	str	r0, [sp, #124]                  @ 4-byte Spill
	b	.LBB5_204
.LBB5_203:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #216]                  @ 4-byte Reload
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #216]                  @ 4-byte Spill
	add	r10, r10, #1
	ldr	r0, [sp, #196]                  @ 4-byte Reload
	cmp	r10, r0
	beq	.LBB5_433
.LBB5_204:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_209 Depth 2
                                        @     Child Loop BB5_213 Depth 2
                                        @     Child Loop BB5_224 Depth 2
                                        @       Child Loop BB5_227 Depth 3
                                        @       Child Loop BB5_231 Depth 3
                                        @     Child Loop BB5_237 Depth 2
                                        @     Child Loop BB5_239 Depth 2
                                        @     Child Loop BB5_218 Depth 2
                                        @     Child Loop BB5_257 Depth 2
                                        @     Child Loop BB5_272 Depth 2
                                        @     Child Loop BB5_245 Depth 2
                                        @     Child Loop BB5_281 Depth 2
                                        @     Child Loop BB5_262 Depth 2
                                        @     Child Loop BB5_297 Depth 2
                                        @     Child Loop BB5_251 Depth 2
                                        @     Child Loop BB5_289 Depth 2
                                        @     Child Loop BB5_309 Depth 2
                                        @       Child Loop BB5_328 Depth 3
                                        @         Child Loop BB5_385 Depth 4
                                        @         Child Loop BB5_397 Depth 4
                                        @         Child Loop BB5_408 Depth 4
                                        @         Child Loop BB5_419 Depth 4
                                        @     Child Loop BB5_432 Depth 2
	ldr	r0, [r6, #16]
	ldr	r11, [r6]
	ldr	r4, [sp, #176]                  @ 4-byte Reload
	str	r0, [sp, #456]                  @ 4-byte Spill
	ldr	r0, [sp, #192]                  @ 4-byte Reload
	str	r10, [sp, #224]                 @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB5_240
@ %bb.205:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	lr, [sp, #120]                  @ 4-byte Reload
	mov	r3, #0
	mov	r1, #0
	rsb	r0, lr, r10, lsl #1
	cmn	r0, #-2147483646
	bhi	.LBB5_207
@ %bb.206:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #200]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r2
	mls	r0, r1, r2, r0
	ldr	r2, [sp, #100]                  @ 4-byte Reload
	ldrb	r3, [r2, r0]
.LBB5_207:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	ldr	r8, [sp, #236]                  @ 4-byte Reload
	cmp	r1, r0
	movhs	r1, r0
	mov	r0, #0
	movhs	r3, r0
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	cmp	r3, #0
	mov	r12, r3
	movne	r12, r0
	cmp	r0, #0
	beq	.LBB5_216
@ %bb.208:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r5, [sp, #172]                  @ 4-byte Reload
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	ldr	r6, [sp, #148]                  @ 4-byte Reload
	mla	r1, r1, r5, r0
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	mul	r2, r3, r0
	rsb	r3, r3, #256
	mul	r7, r3, r0
	mov	r3, #0
.LBB5_209:                              @   Parent Loop BB5_204 Depth=1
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
	bne	.LBB5_209
@ %bb.210:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r4, [sp, #176]                  @ 4-byte Reload
	cmp	r3, #0
	beq	.LBB5_216
@ %bb.211:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_219
@ %bb.212:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	mov	r3, #1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r12, #128
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	add	r0, r11, r0
	ldr	r5, [sp, #148]                  @ 4-byte Reload
	mla	r1, r2, r1, r0
	mov	r0, #0
.LBB5_213:                              @   Parent Loop BB5_204 Depth=1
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
	cmp	r0, r8
	bhs	.LBB5_215
@ %bb.214:                              @   in Loop: Header=BB5_213 Depth=2
	add	r3, r3, #1
	cmp	r3, lr
	mov	r3, r2
	blo	.LBB5_213
.LBB5_215:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r0, r8
	blo	.LBB5_221
	b	.LBB5_240
.LBB5_216:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r8, #0
	beq	.LBB5_240
@ %bb.217:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	add	r0, r11, r0
	mla	r0, r2, r1, r0
	ldr	r1, [sp, #236]                  @ 4-byte Reload
.LBB5_218:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r0]
	subs	r1, r1, #1
	ldrb	r2, [r4, r2]
	strb	r2, [r0], #1
	bne	.LBB5_218
	b	.LBB5_240
.LBB5_219:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r8, #0
	beq	.LBB5_240
@ %bb.220:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, #0
	mov	r2, #1
.LBB5_221:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB5_240
@ %bb.222:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	ldr	r3, [sp, #104]                  @ 4-byte Reload
	sub	r2, r2, r1
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	udiv	lr, r2, r1
	cmp	lr, r3
	bhs	.LBB5_235
@ %bb.223:                              @   in Loop: Header=BB5_204 Depth=1
	mls	r9, lr, r1, r2
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	add	r2, r11, r2
	mla	r2, r7, r3, r2
	str	r2, [sp, #460]                  @ 4-byte Spill
.LBB5_224:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_227 Depth 3
                                        @       Child Loop BB5_231 Depth 3
	sub	r2, r1, r9
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	add	r8, r2, #1
	add	r10, r0, r8, lsr #1
	cmp	r10, r1
	movhs	r10, r1
	ldr	r1, [sp, #148]                  @ 4-byte Reload
	add	r2, r1, lr, lsl #1
	add	lr, lr, #1
	add	r7, r1, lr, lsl #1
	ldrh	r2, [r2]
	ldrh	r7, [r7]
	orrs	r6, r7, r2
	beq	.LBB5_229
@ %bb.225:                              @   in Loop: Header=BB5_224 Depth=2
	cmp	r0, r10
	bhs	.LBB5_233
@ %bb.226:                              @   in Loop: Header=BB5_224 Depth=2
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	mov	r12, r11
	sub	r11, r7, r2
	lsl	r6, r2, #8
	add	r2, r1, r0
	ldr	r1, [sp, #100]                  @ 4-byte Reload
	mov	r7, r4
	sub	r0, r0, r10
	add	r4, r1, r9
.LBB5_227:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_224 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r1, [r4], #2
	adds	r0, r0, #1
	ldrb	r3, [r2]
	mla	r1, r11, r1, r6
	eor	r5, r3, #255
	lsr	r1, r1, #16
	mul	r1, r1, r5
	add	r1, r1, #128
	add	r1, r7, r1, lsr #8
	ldrb	r1, [r1, r3]
	strb	r1, [r2], #1
	blo	.LBB5_227
@ %bb.228:                              @   in Loop: Header=BB5_224 Depth=2
	mov	r0, r10
	mov	r4, r7
	mov	r11, r12
	b	.LBB5_233
.LBB5_229:                              @   in Loop: Header=BB5_224 Depth=2
	cmp	r0, r10
	bhs	.LBB5_233
@ %bb.230:                              @   in Loop: Header=BB5_224 Depth=2
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	add	r2, r1, r0
	sub	r0, r0, r10
.LBB5_231:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_224 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r7, [r2]
	adds	r0, r0, #1
	ldrb	r7, [r4, r7]
	strb	r7, [r2], #1
	blo	.LBB5_231
@ %bb.232:                              @   in Loop: Header=BB5_224 Depth=2
	mov	r0, r10
.LBB5_233:                              @   in Loop: Header=BB5_224 Depth=2
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB5_240
@ %bb.234:                              @   in Loop: Header=BB5_224 Depth=2
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	bic	r3, r8, #1
	sub	r2, r9, r1
	add	r9, r2, r3
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	cmp	lr, r2
	blo	.LBB5_224
.LBB5_235:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	ldrh	r1, [r1]
	lsrs	r1, r1, #8
	beq	.LBB5_238
@ %bb.236:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldr	r3, [sp, #456]                  @ 4-byte Reload
	mla	r2, r3, r2, r0
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	add	r3, r11, r3
	add	r2, r3, r2
	ldr	r3, [sp, #236]                  @ 4-byte Reload
	sub	r0, r3, r0
.LBB5_237:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r2]
	mov	r6, #128
	subs	r0, r0, #1
	eor	r7, r3, #255
	smlabb	r7, r7, r1, r6
	add	r7, r4, r7, lsr #8
	ldrb	r3, [r7, r3]
	strb	r3, [r2], #1
	bne	.LBB5_237
	b	.LBB5_240
.LBB5_238:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	mla	r1, r2, r1, r0
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	add	r2, r11, r2
	add	r1, r2, r1
	ldr	r2, [sp, #236]                  @ 4-byte Reload
	sub	r0, r2, r0
.LBB5_239:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r1]
	subs	r0, r0, #1
	ldrb	r2, [r4, r2]
	strb	r2, [r1], #1
	bne	.LBB5_239
.LBB5_240:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r9, [sp, #180]                  @ 4-byte Reload
	str	r11, [sp, #452]                 @ 4-byte Spill
	add	r0, r10, r9
	str	r0, [sp, #460]                  @ 4-byte Spill
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_299
@ %bb.241:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #460]                  @ 4-byte Reload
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
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	ldr	r10, [r0, #16]
	ldr	r1, [r0, #20]
	ldr	r12, [r0]
	ldr	r4, [r0, #4]
	lsr	r0, r2, #1
	mul	r11, r10, r0
	cmp	r1, #1
	sub	r1, r1, #1
	muleq	r11, r10, r2
	clz	r1, r1
	mov	r0, #1
	mla	lr, r10, r2, r12
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	lsr	r1, r1, #5
	bic	r2, r0, r2
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	add	r5, r4, r11
	orr	r1, r2, r1
	cmp	r0, #0
	beq	.LBB5_248
@ %bb.242:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB5_255
@ %bb.243:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r3, #0
	str	r5, [sp, #436]                  @ 4-byte Spill
	beq	.LBB5_265
@ %bb.244:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	mov	r5, #0
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r1, r12, r0
	str	r12, [sp, #444]                 @ 4-byte Spill
	ldr	r12, [sp, #144]                 @ 4-byte Reload
	mla	r1, r10, r2, r1
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	str	r4, [sp, #440]                  @ 4-byte Spill
	add	r6, r2, r8, lsl #1
	add	r2, r4, r0
	add	r4, r2, r11
	str	lr, [sp, #448]                  @ 4-byte Spill
.LBB5_245:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r12], #2
	add	r2, r6, r2, lsl #1
	ldrh	lr, [r2]
	cmp	lr, #255
	bhi	.LBB5_274
@ %bb.246:                              @   in Loop: Header=BB5_245 Depth=2
	ldrb	r2, [r1, #-1]
	movw	r0, #32896
	ldrb	r9, [r1]
	add	r5, r5, #1
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	mul	r2, lr, r2
	cmp	r3, r5
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1, #-1]
	mul	r2, lr, r9
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1]
	sub	r2, r0, lr, lsl #7
	ldrb	r7, [r4, #-1]
	add	r1, r1, #2
	ldrb	r0, [r4]
	mla	r7, r7, lr, r2
	mla	r0, r0, lr, r2
	lsr	r7, r7, #8
	strb	r7, [r4, #-1]
	lsr	r0, r0, #8
	strb	r0, [r4]
	add	r4, r4, #2
	bne	.LBB5_245
@ %bb.247:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r5, r3
	b	.LBB5_275
.LBB5_248:                              @   in Loop: Header=BB5_204 Depth=1
	str	lr, [sp, #448]                  @ 4-byte Spill
	cmp	r1, #0
	ldr	lr, [sp, #220]                  @ 4-byte Reload
	beq	.LBB5_260
@ %bb.249:                              @   in Loop: Header=BB5_204 Depth=1
	str	r12, [sp, #444]                 @ 4-byte Spill
	cmp	lr, #0
	ldr	r12, [sp, #204]                 @ 4-byte Reload
	str	r5, [sp, #436]                  @ 4-byte Spill
	beq	.LBB5_283
@ %bb.250:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #72]                   @ 4-byte Reload
	mov	r5, #0
	ldr	r0, [sp, #444]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r0, r2
	str	r4, [sp, #440]                  @ 4-byte Spill
	mla	r1, r10, r1, r0
	add	r0, r4, r2
	ldr	r4, [sp, #68]                   @ 4-byte Reload
	add	r6, r0, r11
.LBB5_251:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r0, r4, r4
	umull	r0, r2, r0, r12
	lsr	r0, r0, #28
	orr	r0, r0, r2, lsl #4
	movw	r2, #1023
	add	r0, r8, r0
	cmp	r0, r2
	movhs	r0, r2
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	add	r0, r2, r0, lsl #1
	ldrh	r2, [r0]
	cmp	r2, #255
	bhi	.LBB5_254
@ %bb.252:                              @   in Loop: Header=BB5_251 Depth=2
	ldrb	r0, [r1, #-1]
	add	r5, r5, #1
	ldrb	r7, [r1]
	add	r4, r4, #4
	cmp	lr, r5
	mul	r0, r2, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r1, #-1]
	mul	r0, r2, r7
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r1]
	movw	r0, #32896
	ldrb	r7, [r6, #-1]
	sub	r0, r0, r2, lsl #7
	ldrb	r3, [r6]
	add	r1, r1, #2
	mla	r7, r7, r2, r0
	mla	r0, r3, r2, r0
	lsr	r7, r7, #8
	strb	r7, [r6, #-1]
	lsr	r0, r0, #8
	strb	r0, [r6]
	add	r6, r6, #2
	bne	.LBB5_251
@ %bb.253:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r5, lr
.LBB5_254:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r4, [sp, #440]                  @ 4-byte Reload
	b	.LBB5_284
.LBB5_255:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r3, #0
	beq	.LBB5_266
@ %bb.256:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r12, r0
	ldr	r5, [sp, #144]                  @ 4-byte Reload
	mla	r7, r10, r1, r0
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	add	r6, r0, r8, lsl #1
	mov	r0, #0
.LBB5_257:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r5], #2
	add	r2, r6, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_267
@ %bb.258:                              @   in Loop: Header=BB5_257 Depth=2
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
	bne	.LBB5_257
@ %bb.259:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, r3
	b	.LBB5_267
.LBB5_260:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r5, [sp, #204]                  @ 4-byte Reload
	cmp	lr, #0
	beq	.LBB5_291
@ %bb.261:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r12, r0
	ldr	r6, [sp, #68]                   @ 4-byte Reload
	ldr	r4, [sp, #212]                  @ 4-byte Reload
	mla	r1, r10, r1, r0
	mov	r0, #0
.LBB5_262:                              @   Parent Loop BB5_204 Depth=1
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
	bhi	.LBB5_292
@ %bb.263:                              @   in Loop: Header=BB5_262 Depth=2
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
	bne	.LBB5_262
@ %bb.264:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, lr
	b	.LBB5_292
.LBB5_265:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r5, #0
	b	.LBB5_276
.LBB5_266:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, #0
.LBB5_267:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB5_270
@ %bb.268:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	ldrh	r2, [r2]
	add	r1, r1, r8, lsl #1
	add	r1, r1, r2, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB5_299
@ %bb.269:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	ldr	r3, [sp, #48]                   @ 4-byte Reload
	add	r2, lr, r2
	ldrb	r7, [r2, r3]
	mul	r1, r1, r7
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r3]
	ldr	r3, [sp, #220]                  @ 4-byte Reload
.LBB5_270:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r3, r0
	bls	.LBB5_299
@ %bb.271:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r1, r12, r1
	ldr	r7, [sp, #64]                   @ 4-byte Reload
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r2, r1
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	add	r3, r2, r8, lsl #1
.LBB5_272:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r7], #-2
	add	r2, r3, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_299
@ %bb.273:                              @   in Loop: Header=BB5_272 Depth=2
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
	bhi	.LBB5_272
	b	.LBB5_299
.LBB5_274:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r3, [sp, #220]                  @ 4-byte Reload
.LBB5_275:                              @   in Loop: Header=BB5_204 Depth=1
	add	lr, sp, #440
	ldm	lr, {r4, r12, lr}               @ 12-byte Folded Reload
.LBB5_276:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB5_279
@ %bb.277:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	ldrh	r1, [r1]
	add	r0, r0, r8, lsl #1
	add	r0, r0, r1, lsl #1
	ldrh	r1, [r0]
	cmp	r1, #255
	bhi	.LBB5_299
@ %bb.278:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #52]                   @ 4-byte Reload
	ldr	r3, [sp, #436]                  @ 4-byte Reload
	ldrb	r0, [lr, r2]
	mul	r0, r1, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [lr, r2]
	movw	r0, #32896
	sub	r0, r0, r1, lsl #7
	ldrb	r2, [r3, r2]!
	mla	r2, r2, r1, r0
	lsr	r2, r2, #8
	strb	r2, [r3]
	ldrb	r2, [r3, #1]
	mla	r0, r2, r1, r0
	lsr	r0, r0, #8
	strb	r0, [r3, #1]
	ldr	r3, [sp, #220]                  @ 4-byte Reload
.LBB5_279:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	r3, r5
	bls	.LBB5_299
@ %bb.280:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #84]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r12, r2
	ldr	r7, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r1, r0
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	add	r12, r0, r8, lsl #1
	add	r0, r4, r2
	ldr	r4, [sp, #64]                   @ 4-byte Reload
	add	r0, r0, r11
.LBB5_281:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r4], #-2
	add	r2, r12, r2, lsl #1
	ldrh	r6, [r2]
	cmp	r6, #255
	bhi	.LBB5_299
@ %bb.282:                              @   in Loop: Header=BB5_281 Depth=2
	ldrb	r2, [r1, #-1]
	sub	r7, r7, #1
	ldrb	r3, [r1]
	cmp	r7, r5
	mul	r2, r6, r2
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1, #-1]
	mul	r2, r6, r3
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1]
	movw	r2, #32896
	ldrb	r3, [r0, #-1]
	sub	r2, r2, r6, lsl #7
	ldrb	lr, [r0]
	sub	r1, r1, #2
	mla	r3, r3, r6, r2
	mla	r2, lr, r6, r2
	lsr	r3, r3, #8
	strb	r3, [r0, #-1]
	lsr	r2, r2, #8
	strb	r2, [r0]
	sub	r0, r0, #2
	bhi	.LBB5_281
	b	.LBB5_299
.LBB5_283:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r5, #0
.LBB5_284:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r3, [sp, #444]                  @ 4-byte Reload
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB5_287
@ %bb.285:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	movw	r1, #1023
	ldr	r7, [sp, #448]                  @ 4-byte Reload
	add	r0, r8, r0
	cmp	r0, r1
	movhs	r0, r1
	ldr	r1, [sp, #212]                  @ 4-byte Reload
	add	r0, r1, r0, lsl #1
	ldrh	r1, [r0]
	cmp	r1, #255
	bhi	.LBB5_299
@ %bb.286:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #52]                   @ 4-byte Reload
	ldr	lr, [sp, #220]                  @ 4-byte Reload
	ldrb	r0, [r7, r2]
	mul	r0, r1, r0
	add	r0, r0, #128
	lsr	r0, r0, #8
	strb	r0, [r7, r2]
	movw	r0, #32896
	sub	r0, r0, r1, lsl #7
	ldr	r7, [sp, #436]                  @ 4-byte Reload
	ldrb	r2, [r7, r2]!
	mla	r2, r2, r1, r0
	lsr	r2, r2, #8
	strb	r2, [r7]
	ldrb	r2, [r7, #1]
	mla	r0, r2, r1, r0
	lsr	r0, r0, #8
	strb	r0, [r7, #1]
.LBB5_287:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	lr, r5
	bls	.LBB5_299
@ %bb.288:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #84]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r3, r2
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r1, r0
	add	r0, r4, r2
	ldr	r4, [sp, #56]                   @ 4-byte Reload
	add	r0, r0, r11
.LBB5_289:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r2, r4, r4
	ldr	r3, [sp, #204]                  @ 4-byte Reload
	umull	r2, r3, r2, r3
	lsr	r2, r2, #28
	orr	r2, r2, r3, lsl #4
	movw	r3, #1023
	add	r2, r8, r2
	cmp	r2, r3
	movhs	r2, r3
	ldr	r3, [sp, #212]                  @ 4-byte Reload
	add	r2, r3, r2, lsl #1
	ldrh	r7, [r2]
	cmp	r7, #255
	bhi	.LBB5_299
@ %bb.290:                              @   in Loop: Header=BB5_289 Depth=2
	ldrb	r2, [r1, #-1]
	sub	r6, r6, #1
	ldrb	r3, [r1]
	sub	r4, r4, #4
	cmp	r6, r5
	mul	r2, r7, r2
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1, #-1]
	mul	r2, r7, r3
	add	r2, r2, #128
	lsr	r2, r2, #8
	strb	r2, [r1]
	movw	r2, #32896
	ldrb	r3, [r0, #-1]
	sub	r2, r2, r7, lsl #7
	ldrb	r12, [r0]
	sub	r1, r1, #2
	mla	r3, r3, r7, r2
	mla	r2, r12, r7, r2
	lsr	r3, r3, #8
	strb	r3, [r0, #-1]
	lsr	r2, r2, #8
	strb	r2, [r0]
	sub	r0, r0, #2
	bhi	.LBB5_289
	b	.LBB5_299
.LBB5_291:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, #0
	ldr	r4, [sp, #212]                  @ 4-byte Reload
.LBB5_292:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB5_295
@ %bb.293:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	movw	r2, #1023
	ldr	r3, [sp, #448]                  @ 4-byte Reload
	add	r1, r8, r1
	cmp	r1, r2
	movhs	r1, r2
	add	r1, r4, r1, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB5_299
@ %bb.294:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	add	r2, r3, r2
	ldr	lr, [sp, #220]                  @ 4-byte Reload
	ldrb	r3, [r2, r7]
	mul	r1, r1, r3
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r7]
.LBB5_295:                              @   in Loop: Header=BB5_204 Depth=1
	cmp	lr, r0
	bls	.LBB5_299
@ %bb.296:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r1, r12, r1
	ldr	r7, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r2, r1
.LBB5_297:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mul	r2, r7, r7
	ldr	r3, [sp, #204]                  @ 4-byte Reload
	umull	r2, r3, r2, r3
	lsr	r2, r2, #28
	orr	r2, r2, r3, lsl #4
	movw	r3, #1023
	add	r2, r8, r2
	cmp	r2, r3
	movhs	r2, r3
	ldr	r3, [sp, #212]                  @ 4-byte Reload
	add	r2, r3, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB5_299
@ %bb.298:                              @   in Loop: Header=BB5_297 Depth=2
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
	bhi	.LBB5_297
.LBB5_299:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r8, [sp, #208]                  @ 4-byte Reload
	ldr	r11, [sp, #188]                 @ 4-byte Reload
	ldr	r5, [sp, #184]                  @ 4-byte Reload
	ldr	r7, [sp, #224]                  @ 4-byte Reload
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_305
@ %bb.300:                              @   in Loop: Header=BB5_204 Depth=1
	add	r2, sp, #452
	mov	r3, #0
	ldm	r2, {r0, r1, r2}                @ 12-byte Folded Reload
	mla	r0, r1, r2, r0
	add	r4, r0, r8
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	cmp	r7, r0
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	blo	.LBB5_303
@ %bb.301:                              @   in Loop: Header=BB5_204 Depth=1
	add	r6, sp, #464
	cmp	r7, r0
	bhs	.LBB5_304
@ %bb.302:                              @   in Loop: Header=BB5_204 Depth=1
	mov	r0, r6
	mov	r1, r4
	mov	r2, r7
	str	r5, [sp]
	bl	grain_span
	mov	r3, r11
	b	.LBB5_304
.LBB5_303:                              @   in Loop: Header=BB5_204 Depth=1
	add	r6, sp, #464
.LBB5_304:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	mov	r1, r4
	str	r0, [sp]
	mov	r0, r6
	mov	r2, r7
	bl	grain_span
.LBB5_305:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	sub	r0, r7, r0
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	clz	r0, r0
	lsr	r0, r0, #5
	and	r0, r1, r0
	cmp	r0, #1
	bne	.LBB5_203
@ %bb.306:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r5, [sp, #688]
	add	r11, sp, #480
	ldr	r0, [sp, #692]
	cmp	r5, r0
	bge	.LBB5_430
@ %bb.307:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r1, [sp, #696]
	mov	r0, #1024
	str	r1, [sp, #368]                  @ 4-byte Spill
	sdiv	r0, r0, r1
	str	r0, [sp, #356]                  @ 4-byte Spill
	mul	r0, r0, r1
	rsb	r0, r0, #1024
	str	r0, [sp, #352]                  @ 4-byte Spill
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	ldr	r0, [r0, #48]
	str	r0, [sp, #348]                  @ 4-byte Spill
	mov	r0, #512
	sdiv	r0, r0, r1
	str	r0, [sp, #232]                  @ 4-byte Spill
	mul	r0, r0, r1
	rsb	r0, r0, #512
	str	r0, [sp, #228]                  @ 4-byte Spill
	b	.LBB5_309
.LBB5_308:                              @   in Loop: Header=BB5_309 Depth=2
	ldr	r5, [sp, #376]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	add	r5, r5, #2
	ldr	r0, [sp, #692]
	cmp	r5, r0
	bge	.LBB5_430
.LBB5_309:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_328 Depth 3
                                        @         Child Loop BB5_385 Depth 4
                                        @         Child Loop BB5_397 Depth 4
                                        @         Child Loop BB5_408 Depth 4
                                        @         Child Loop BB5_419 Depth 4
	add	r3, r5, r5, lsr #31
	ldr	r8, [r6, #16]
	ldr	r0, [r6, #4]
	asr	r3, r3, #1
	ldr	r1, [r6, #20]
	mla	r2, r8, r5, r0
	ldr	r12, [r6]
	cmp	r1, #1
	mla	r0, r8, r3, r0
	ldr	r6, [sp, #368]                  @ 4-byte Reload
	mov	r3, #512
	str	r5, [sp, #376]                  @ 4-byte Spill
	mov	r1, r0
	moveq	r0, r2
	addeq	r1, r2, r8
	str	r1, [sp, #396]                  @ 4-byte Spill
	ldr	r1, [sp, #688]
	str	r0, [sp, #364]                  @ 4-byte Spill
	sub	r2, r5, r1
	ldr	r0, [sp, #700]
	orr	r2, r3, r2, lsl #10
	cmp	r0, #0
	sdiv	r2, r2, r6
	sub	r10, r2, #128
	add	r2, r5, #1
	sub	r1, r2, r1
	mov	r5, #0
	str	r2, [sp, #360]                  @ 4-byte Spill
	orr	r1, r3, r1, lsl #10
	mov	r3, #0
	sdiv	r1, r1, r6
	mov	r6, #0
	sub	r9, r1, #128
	mov	r1, #0
	str	r1, [sp, #456]                  @ 4-byte Spill
	beq	.LBB5_322
@ %bb.310:                              @   in Loop: Header=BB5_309 Depth=2
	asrs	r2, r10, #8
	bmi	.LBB5_313
@ %bb.311:                              @   in Loop: Header=BB5_309 Depth=2
	mul	r3, r0, r2
	ldr	r1, [sp, #704]
	ldr	r6, [sp, #708]
	cmp	r2, r1
	add	r2, r2, #1
	addlt	r5, r6, r3, lsl #1
.LBB5_312:                              @   in Loop: Header=BB5_309 Depth=2
	cmp	r2, r1
	mov	r6, #0
	mullt	r1, r2, r0
	ldrlt	r2, [sp, #708]
	addlt	r6, r2, r1, lsl #1
	b	.LBB5_314
.LBB5_313:                              @   in Loop: Header=BB5_309 Depth=2
	cmn	r2, #1
	beq	.LBB5_319
.LBB5_314:                              @   in Loop: Header=BB5_309 Depth=2
	asrs	r2, r9, #8
	bmi	.LBB5_317
@ %bb.315:                              @   in Loop: Header=BB5_309 Depth=2
	mul	r7, r2, r0
	ldr	r1, [sp, #704]
	mov	r4, r6
	ldr	r6, [sp, #708]
	cmp	r2, r1
	mov	r3, #0
	add	r2, r2, #1
	addlt	r3, r6, r7, lsl #1
	mov	r6, r4
	cmp	r2, r1
	bge	.LBB5_321
.LBB5_316:                              @   in Loop: Header=BB5_309 Depth=2
	mul	r0, r2, r0
	ldr	r1, [sp, #708]
	add	r1, r1, r0, lsl #1
	b	.LBB5_322
.LBB5_317:                              @   in Loop: Header=BB5_309 Depth=2
	cmn	r2, #1
	beq	.LBB5_320
@ %bb.318:                              @   in Loop: Header=BB5_309 Depth=2
	mov	r1, #0
	mov	r3, #0
	b	.LBB5_322
.LBB5_319:                              @   in Loop: Header=BB5_309 Depth=2
	ldr	r1, [sp, #704]
	mov	r2, #0
	b	.LBB5_312
.LBB5_320:                              @   in Loop: Header=BB5_309 Depth=2
	ldr	r1, [sp, #704]
	mov	r2, #0
	mov	r3, #0
	cmp	r2, r1
	blt	.LBB5_316
.LBB5_321:                              @   in Loop: Header=BB5_309 Depth=2
	mov	r1, #0
.LBB5_322:                              @   in Loop: Header=BB5_309 Depth=2
	add	r0, sp, #288
	mov	r2, #2
	stm	r0, {r1, r3, r6}                @ 12-byte Folded Spill
	ldr	r3, [sp, #376]                  @ 4-byte Reload
	ldr	r0, [sp, #480]
	ldr	r1, [sp, #676]
	orr	r2, r2, r3, lsl #2
	str	r5, [sp, #300]                  @ 4-byte Spill
	sub	r1, r2, r1
	add	r0, r0, r0, lsr #31
	add	r5, r1, #4
	str	r2, [sp, #268]                  @ 4-byte Spill
	sub	r2, r1, r0, asr #1
	sub	r0, r5, r0, asr #1
	ldr	r7, [sp, #716]
	add	r2, r2, r2, lsl #3
	add	r0, r0, r0, lsl #3
	add	r4, r7, #2240
	cmp	r7, #0
	mov	r6, r7
	sbfx	r2, r2, #6, #24
	str	r2, [sp, #252]                  @ 4-byte Spill
	sbfx	r0, r0, #6, #24
	movne	r6, r4
	str	r0, [sp, #248]                  @ 4-byte Spill
	mov	r0, #0
	str	r0, [sp, #304]                  @ 4-byte Spill
	beq	.LBB5_324
@ %bb.323:                              @   in Loop: Header=BB5_309 Depth=2
	mov	r0, r11
	mov	r2, r7
	str	r8, [sp, #460]                  @ 4-byte Spill
	mov	r8, r9
	mov	r9, r12
	bl	seg_row
	str	r0, [sp, #456]                  @ 4-byte Spill
	mov	r0, r11
	mov	r1, r5
	mov	r2, r4
	bl	seg_row
	mov	r12, r9
	mov	r9, r8
	ldr	r8, [sp, #460]                  @ 4-byte Reload
	str	r0, [sp, #304]                  @ 4-byte Spill
.LBB5_324:                              @   in Loop: Header=BB5_309 Depth=2
	ldr	r5, [sp, #680]
	ldr	r0, [sp, #684]
	str	r7, [sp, #372]                  @ 4-byte Spill
	cmp	r5, r0
	bge	.LBB5_308
@ %bb.325:                              @   in Loop: Header=BB5_309 Depth=2
	ldr	r0, [sp, #376]                  @ 4-byte Reload
	uxtb	r3, r9
	uxtb	r2, r10
	mov	r9, #0
	str	r2, [sp, #284]                  @ 4-byte Spill
	mla	r1, r8, r0, r12
	lsl	r0, r0, #2
	add	r0, r0, #6
	str	r0, [sp, #256]                  @ 4-byte Spill
	ldr	r0, [sp, #248]                  @ 4-byte Reload
	str	r1, [sp, #412]                  @ 4-byte Spill
	add	r1, r1, r8
	add	r0, r0, #4
	str	r1, [sp, #408]                  @ 4-byte Spill
	add	r1, r6, #8
	str	r0, [sp, #244]                  @ 4-byte Spill
	mov	r8, #0
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	str	r1, [sp, #264]                  @ 4-byte Spill
	ldr	r1, [sp, #372]                  @ 4-byte Reload
	add	r0, r0, #4
	str	r0, [sp, #240]                  @ 4-byte Spill
	rsb	r0, r3, #256
	add	r1, r1, #8
	str	r1, [sp, #260]                  @ 4-byte Spill
	str	r0, [sp, #276]                  @ 4-byte Spill
	rsb	r0, r2, #256
	ldr	r1, [sp, #232]                  @ 4-byte Reload
	ldr	r2, [sp, #228]                  @ 4-byte Reload
	str	r3, [sp, #280]                  @ 4-byte Spill
	str	r0, [sp, #272]                  @ 4-byte Spill
	b	.LBB5_328
.LBB5_326:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r2, [sp, #760]
	add	r6, sp, #736
	ldr	r3, [sp, #764]
	add	r1, r1, r2
	add	r1, r1, r3
	add	r1, r1, #512
	add	r0, r0, r1, asr #10
	ldm	r6, {r1, r2, r3, r6}
	usat	r0, #8, r0
	add	r1, r1, r2
	strb	r0, [r8, r5]
	add	r1, r1, r3
	add	r1, r1, r6
	ldrb	r0, [r8, r7]
	add	r1, r1, #512
	add	r0, r0, r1, asr #10
	usat	r0, #8, r0
	strb	r0, [r8, r7]
.LBB5_327:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r2, [sp, #444]                  @ 4-byte Reload
	add	r5, r5, #2
	ldr	r1, [sp, #440]                  @ 4-byte Reload
	ldr	r9, [sp, #452]                  @ 4-byte Reload
	ldr	r8, [sp, #424]                  @ 4-byte Reload
	ldr	r0, [sp, #684]
	cmp	r5, r0
	bge	.LBB5_308
.LBB5_328:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_309 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB5_385 Depth 4
                                        @         Child Loop BB5_397 Depth 4
                                        @         Child Loop BB5_408 Depth 4
                                        @         Child Loop BB5_419 Depth 4
	ldr	r6, [sp, #352]                  @ 4-byte Reload
	mov	r0, #0
	ldr	r3, [sp, #368]                  @ 4-byte Reload
	mov	r10, #0
	add	r2, r2, r6
	ldr	r7, [sp, #356]                  @ 4-byte Reload
	cmp	r2, r3
	str	r0, [sp, #780]
	subge	r2, r2, r3
	str	r0, [sp, #776]
	str	r0, [sp, #772]
	add	r2, r2, r6
	str	r0, [sp, #768]
	mov	lr, #0
	str	r0, [sp, #764]
	str	r0, [sp, #760]
	str	r0, [sp, #756]
	str	r0, [sp, #752]
	str	r0, [sp, #748]
	str	r0, [sp, #744]
	str	r0, [sp, #740]
	str	r0, [sp, #736]
	add	r0, r1, r7
	addge	r0, r0, #1
	cmp	r2, r3
	subge	r2, r2, r3
	str	r2, [sp, #444]                  @ 4-byte Spill
	ldr	r2, [sp, #700]
	add	r7, r0, r7
	mov	r3, #0
	addge	r7, r7, #1
	cmp	r2, #0
	str	r7, [sp, #440]                  @ 4-byte Spill
	str	r3, [sp, #448]                  @ 4-byte Spill
	str	r5, [sp, #460]                  @ 4-byte Spill
	str	r9, [sp, #452]                  @ 4-byte Spill
	beq	.LBB5_379
@ %bb.329:                              @   in Loop: Header=BB5_328 Depth=3
	sub	r4, r1, #128
	ldr	r3, [sp, #300]                  @ 4-byte Reload
	ldr	r6, [sp, #296]                  @ 4-byte Reload
	mov	r1, #0
	asr	r7, r4, #8
	cmp	r3, #0
	beq	.LBB5_332
@ %bb.330:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, #0
	bmi	.LBB5_332
@ %bb.331:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, r2
	addlt	r1, r3, r7, lsl #1
	ldrhlt	r1, [r1]
.LBB5_332:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	lr, [sp, #288]                  @ 4-byte Reload
	add	r12, r7, #1
	cmp	r3, #0
	str	r1, [sp, #400]                  @ 4-byte Spill
	str	r4, [sp, #388]                  @ 4-byte Spill
	beq	.LBB5_335
@ %bb.333:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r7, #1
	blt	.LBB5_335
@ %bb.334:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r12, r2
	addlt	r1, r3, r12, lsl #1
	ldrhlt	r10, [r1]
.LBB5_335:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r4, #0
	mov	r5, #0
	cmp	r6, #0
	beq	.LBB5_338
@ %bb.336:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, #0
	bmi	.LBB5_338
@ %bb.337:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, r2
	addlt	r1, r6, r7, lsl #1
	ldrhlt	r5, [r1]
.LBB5_338:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r6, #0
	str	r10, [sp, #424]                 @ 4-byte Spill
	beq	.LBB5_341
@ %bb.339:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r7, #1
	blt	.LBB5_341
@ %bb.340:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r12, r2
	addlt	r1, r6, r12, lsl #1
	ldrhlt	r4, [r1]
.LBB5_341:                              @   in Loop: Header=BB5_328 Depth=3
	sub	r11, r0, #128
	mov	r1, #0
	str	r5, [sp, #420]                  @ 4-byte Spill
	cmp	r3, #0
	asr	r0, r11, #8
	str	r4, [sp, #448]                  @ 4-byte Spill
	str	r1, [sp, #436]                  @ 4-byte Spill
	beq	.LBB5_344
@ %bb.342:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, #0
	bmi	.LBB5_344
@ %bb.343:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, r2
	addlt	r1, r3, r0, lsl #1
	ldrhlt	r1, [r1]
.LBB5_344:                              @   in Loop: Header=BB5_328 Depth=3
	add	r10, r0, #1
	mov	r4, lr
	cmp	r3, #0
	str	r1, [sp, #416]                  @ 4-byte Spill
	beq	.LBB5_347
@ %bb.345:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r0, #1
	blt	.LBB5_347
@ %bb.346:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r10, r2
	addlt	r1, r3, r10, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #436]                  @ 4-byte Spill
.LBB5_347:                              @   in Loop: Header=BB5_328 Depth=3
	mov	lr, #0
	mov	r5, #0
	cmp	r6, #0
	beq	.LBB5_350
@ %bb.348:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, #0
	bmi	.LBB5_350
@ %bb.349:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, r2
	addlt	r1, r6, r0, lsl #1
	ldrhlt	r5, [r1]
.LBB5_350:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r3, [sp, #292]                  @ 4-byte Reload
	cmp	r6, #0
	beq	.LBB5_353
@ %bb.351:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r0, #1
	blt	.LBB5_353
@ %bb.352:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r10, r2
	addlt	r1, r6, r10, lsl #1
	ldrhlt	lr, [r1]
.LBB5_353:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r1, #0
	cmp	r3, #0
	str	r1, [sp, #432]                  @ 4-byte Spill
	beq	.LBB5_356
@ %bb.354:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, #0
	bmi	.LBB5_356
@ %bb.355:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, r2
	addlt	r1, r3, r7, lsl #1
	ldrhlt	r1, [r1]
.LBB5_356:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r3, #0
	str	lr, [sp, #404]                  @ 4-byte Spill
	str	r5, [sp, #392]                  @ 4-byte Spill
	str	r1, [sp, #384]                  @ 4-byte Spill
	beq	.LBB5_359
@ %bb.357:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r7, #1
	blt	.LBB5_359
@ %bb.358:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r12, r2
	addlt	r1, r3, r12, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #432]                  @ 4-byte Spill
.LBB5_359:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r1, #0
	mov	lr, #0
	mov	r5, r11
	cmp	r4, #0
	str	r1, [sp, #428]                  @ 4-byte Spill
	beq	.LBB5_362
@ %bb.360:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, #0
	bmi	.LBB5_362
@ %bb.361:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r7, r2
	addlt	r1, r4, r7, lsl #1
	ldrhlt	lr, [r1]
.LBB5_362:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r4, #0
	beq	.LBB5_365
@ %bb.363:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r7, #1
	blt	.LBB5_365
@ %bb.364:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r12, r2
	addlt	r1, r4, r12, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #428]                  @ 4-byte Spill
.LBB5_365:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r6, #0
	mov	r9, #0
	cmp	r3, #0
	beq	.LBB5_368
@ %bb.366:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, #0
	bmi	.LBB5_368
@ %bb.367:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, r2
	addlt	r1, r3, r0, lsl #1
	ldrhlt	r9, [r1]
.LBB5_368:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r3, #0
	beq	.LBB5_371
@ %bb.369:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r0, #1
	blt	.LBB5_371
@ %bb.370:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r10, r2
	ldr	r7, [sp, #400]                  @ 4-byte Reload
	addlt	r1, r3, r10, lsl #1
	ldrhlt	r6, [r1]
	b	.LBB5_372
.LBB5_371:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r7, [sp, #400]                  @ 4-byte Reload
.LBB5_372:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r12, #0
	mov	r11, #0
	cmp	r4, #0
	str	r6, [sp, #380]                  @ 4-byte Spill
	beq	.LBB5_375
@ %bb.373:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, #0
	bmi	.LBB5_375
@ %bb.374:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r0, r2
	addlt	r1, r4, r0, lsl #1
	ldrhlt	r11, [r1]
.LBB5_375:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r4, #0
	beq	.LBB5_378
@ %bb.376:                              @   in Loop: Header=BB5_328 Depth=3
	cmn	r0, #1
	blt	.LBB5_378
@ %bb.377:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r10, r2
	addlt	r0, r4, r10, lsl #1
	ldrhlt	r12, [r0]
.LBB5_378:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r0, [sp, #388]                  @ 4-byte Reload
	ldr	r1, [sp, #424]                  @ 4-byte Reload
	ldr	r6, [sp, #284]                  @ 4-byte Reload
	uxtb	r0, r0
	rsb	r2, r0, #256
	mul	r4, r7, r2
	mla	r4, r1, r0, r4
	ldr	r1, [sp, #420]                  @ 4-byte Reload
	mul	r7, r1, r2
	ldr	r1, [sp, #448]                  @ 4-byte Reload
	mla	r7, r1, r0, r7
	ldr	r1, [sp, #272]                  @ 4-byte Reload
	mul	r7, r7, r6
	mla	r4, r4, r1, r7
	add	r4, r4, #32768
	lsr	r3, r4, #16
	uxtb	r4, r5
	str	r3, [sp, #448]                  @ 4-byte Spill
	rsb	r7, r4, #256
	ldr	r3, [sp, #416]                  @ 4-byte Reload
	mul	r5, r3, r7
	ldr	r3, [sp, #436]                  @ 4-byte Reload
	mla	r10, r3, r4, r5
	ldr	r3, [sp, #392]                  @ 4-byte Reload
	ldr	r5, [sp, #404]                  @ 4-byte Reload
	mul	r3, r3, r7
	mla	r3, r5, r4, r3
	ldr	r5, [sp, #460]                  @ 4-byte Reload
	mul	r3, r3, r6
	ldr	r6, [sp, #276]                  @ 4-byte Reload
	mla	r3, r10, r1, r3
	ldr	r1, [sp, #384]                  @ 4-byte Reload
	add	r3, r3, #32768
	lsr	r10, r3, #16
	mul	r3, r1, r2
	ldr	r1, [sp, #432]                  @ 4-byte Reload
	mul	r2, lr, r2
	mla	r3, r1, r0, r3
	ldr	r1, [sp, #428]                  @ 4-byte Reload
	mla	r0, r1, r0, r2
	ldr	r2, [sp, #280]                  @ 4-byte Reload
	ldr	r1, [sp, #380]                  @ 4-byte Reload
	mul	r0, r0, r2
	mla	r0, r3, r6, r0
	add	r0, r0, #32768
	lsr	lr, r0, #16
	mul	r0, r9, r7
	ldr	r9, [sp, #452]                  @ 4-byte Reload
	mla	r0, r1, r4, r0
	mul	r1, r11, r7
	add	r11, sp, #480
	mla	r1, r12, r4, r1
	mul	r1, r1, r2
	mla	r0, r0, r6, r1
	add	r0, r0, #32768
	lsr	r3, r0, #16
.LBB5_379:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r0, #2
	mov	r1, r11
	orr	r11, r0, r5, lsl #2
	ldr	r0, [sp, #372]                  @ 4-byte Reload
	str	r10, [sp, #428]                 @ 4-byte Spill
	cmp	r0, #0
	str	r3, [sp, #436]                  @ 4-byte Spill
	str	lr, [sp, #432]                  @ 4-byte Spill
	beq	.LBB5_390
@ %bb.380:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r0, [sp, #672]
	sub	r12, r11, r0
	ldr	r0, [sp, #456]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_391
@ %bb.381:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r2, [sp, #500]
	mvn	lr, #-1073741824
	mov	r11, r1
	cmp	r8, r0
	bhs	.LBB5_392
@ %bb.382:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	mvn	r10, #-1073741824
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	add	r3, r12, r0
	add	r0, r8, r8, lsl #2
	add	r7, r1, r0, lsl #2
	mov	r0, r8
	b	.LBB5_385
.LBB5_383:                              @   in Loop: Header=BB5_385 Depth=4
	cmp	r8, r0
	addeq	r0, r0, #1
.LBB5_384:                              @   in Loop: Header=BB5_385 Depth=4
	add	r7, r7, #20
	add	r8, r8, #1
	ldr	r1, [sp, #456]                  @ 4-byte Reload
	cmp	r1, r8
	beq	.LBB5_393
.LBB5_385:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_309 Depth=2
                                        @       Parent Loop BB5_328 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r7, #-8]
	sub	r1, r6, r2
	cmp	r1, r3
	bge	.LBB5_393
@ %bb.386:                              @   in Loop: Header=BB5_385 Depth=4
	ldr	r5, [r7, #-4]
	add	r1, r5, r2
	cmp	r3, r1
	bge	.LBB5_383
@ %bb.387:                              @   in Loop: Header=BB5_385 Depth=4
	ldr	r1, [r7, #4]
	cmp	r3, r1
	blt	.LBB5_384
@ %bb.388:                              @   in Loop: Header=BB5_385 Depth=4
	ldr	r1, [r7, #8]
	cmp	r3, r1
	bgt	.LBB5_384
@ %bb.389:                              @   in Loop: Header=BB5_385 Depth=4
	subs	r1, r3, r5
	mov	r4, #0
	movle	r1, r4
	subs	r6, r6, r3
	movle	r6, r1
	ldr	r1, [r7]
	add	r1, r1, r6
	cmp	r10, r1
	movge	r10, r1
	b	.LBB5_384
.LBB5_390:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r7, [sp, #268]                  @ 4-byte Reload
	lsl	r4, r5, #2
	mov	r5, r1
	mov	r0, r1
	mov	r1, r11
	str	r8, [sp, #424]                  @ 4-byte Spill
	mov	r2, r7
	bl	run_e
	add	r6, r4, #6
	mov	r10, r0
	mov	r0, r5
	mov	r2, r7
	mov	r1, r6
	bl	run_e
	ldr	r4, [sp, #256]                  @ 4-byte Reload
	mov	r9, r0
	mov	r1, r11
	mov	r0, r5
	mov	r11, r5
	mov	r2, r4
	bl	run_e
	str	r0, [sp, #416]                  @ 4-byte Spill
	mov	r0, r5
	mov	r1, r6
	mov	r2, r4
	bl	run_e
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	b	.LBB5_425
.LBB5_391:                              @   in Loop: Header=BB5_328 Depth=3
	mvn	r10, #-1073741824
	mov	r0, r8
	mvn	lr, #-1073741824
	mov	r11, r1
	b	.LBB5_403
.LBB5_392:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r0, r8
	mvn	r10, #-1073741824
.LBB5_393:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r8, [sp, #456]                  @ 4-byte Reload
	cmp	r0, r8
	bhs	.LBB5_403
@ %bb.394:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r1, [sp, #240]                  @ 4-byte Reload
	mvn	lr, #-1073741824
	ldr	r4, [sp, #260]                  @ 4-byte Reload
	mov	r6, r0
	add	r3, r1, r12
	add	r1, r0, r0, lsl #2
	add	r7, r4, r1, lsl #2
	b	.LBB5_397
.LBB5_395:                              @   in Loop: Header=BB5_397 Depth=4
	cmp	r0, r6
	addeq	r6, r6, #1
.LBB5_396:                              @   in Loop: Header=BB5_397 Depth=4
	add	r0, r0, #1
	add	r7, r7, #20
	cmp	r8, r0
	beq	.LBB5_402
.LBB5_397:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_309 Depth=2
                                        @       Parent Loop BB5_328 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r5, [r7, #-8]
	sub	r1, r5, r2
	cmp	r1, r3
	bge	.LBB5_402
@ %bb.398:                              @   in Loop: Header=BB5_397 Depth=4
	ldr	r1, [r7, #-4]
	add	r4, r1, r2
	cmp	r3, r4
	bge	.LBB5_395
@ %bb.399:                              @   in Loop: Header=BB5_397 Depth=4
	ldr	r4, [r7, #4]
	cmp	r3, r4
	blt	.LBB5_396
@ %bb.400:                              @   in Loop: Header=BB5_397 Depth=4
	ldr	r4, [r7, #8]
	cmp	r3, r4
	bgt	.LBB5_396
@ %bb.401:                              @   in Loop: Header=BB5_397 Depth=4
	subs	r1, r3, r1
	mov	r4, #0
	movle	r1, r4
	subs	r5, r5, r3
	movle	r5, r1
	ldr	r1, [r7]
	add	r1, r1, r5
	cmp	lr, r1
	movge	lr, r1
	b	.LBB5_396
.LBB5_402:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r0, r6
.LBB5_403:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r8, [sp, #304]                  @ 4-byte Reload
	cmp	r8, #0
	beq	.LBB5_413
@ %bb.404:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r2, [sp, #500]
	cmp	r9, r8
	str	lr, [sp, #404]                  @ 4-byte Spill
	bhs	.LBB5_414
@ %bb.405:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r1, [sp, #248]                  @ 4-byte Reload
	mvn	lr, #-1073741824
	ldr	r3, [sp, #264]                  @ 4-byte Reload
	add	r7, r12, r1
	add	r1, r9, r9, lsl #2
	add	r5, r3, r1, lsl #2
	mov	r3, r9
	b	.LBB5_408
.LBB5_406:                              @   in Loop: Header=BB5_408 Depth=4
	cmp	r9, r3
	addeq	r3, r3, #1
.LBB5_407:                              @   in Loop: Header=BB5_408 Depth=4
	add	r9, r9, #1
	add	r5, r5, #20
	cmp	r8, r9
	beq	.LBB5_415
.LBB5_408:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_309 Depth=2
                                        @       Parent Loop BB5_328 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r5, #-8]
	sub	r1, r6, r2
	cmp	r1, r7
	bge	.LBB5_415
@ %bb.409:                              @   in Loop: Header=BB5_408 Depth=4
	ldr	r1, [r5, #-4]
	add	r4, r1, r2
	cmp	r7, r4
	bge	.LBB5_406
@ %bb.410:                              @   in Loop: Header=BB5_408 Depth=4
	ldr	r4, [r5, #4]
	cmp	r7, r4
	blt	.LBB5_407
@ %bb.411:                              @   in Loop: Header=BB5_408 Depth=4
	ldr	r4, [r5, #8]
	cmp	r7, r4
	bgt	.LBB5_407
@ %bb.412:                              @   in Loop: Header=BB5_408 Depth=4
	subs	r1, r7, r1
	mov	r4, #0
	movle	r1, r4
	subs	r6, r6, r7
	movle	r6, r1
	ldr	r1, [r5]
	add	r1, r1, r6
	cmp	lr, r1
	movge	lr, r1
	b	.LBB5_407
.LBB5_413:                              @   in Loop: Header=BB5_328 Depth=3
	str	r0, [sp, #424]                  @ 4-byte Spill
	mvn	r0, #-1073741824
	str	r0, [sp, #420]                  @ 4-byte Spill
	mov	r9, lr
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	str	r0, [sp, #416]                  @ 4-byte Spill
	b	.LBB5_427
.LBB5_414:                              @   in Loop: Header=BB5_328 Depth=3
	mov	r3, r9
	mvn	lr, #-1073741824
.LBB5_415:                              @   in Loop: Header=BB5_328 Depth=3
	cmp	r3, r8
	str	lr, [sp, #416]                  @ 4-byte Spill
	bhs	.LBB5_424
@ %bb.416:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r1, [sp, #244]                  @ 4-byte Reload
	add	r7, r3, r3, lsl #2
	ldr	r6, [sp, #264]                  @ 4-byte Reload
	mvn	r11, #-1073741824
	add	r1, r1, r12
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	add	r7, r6, r7, lsl #2
	mov	r9, r3
	b	.LBB5_419
.LBB5_417:                              @   in Loop: Header=BB5_419 Depth=4
	cmp	r3, r9
	addeq	r9, r9, #1
.LBB5_418:                              @   in Loop: Header=BB5_419 Depth=4
	add	r3, r3, #1
	add	r7, r7, #20
	cmp	r8, r3
	beq	.LBB5_426
.LBB5_419:                              @   Parent Loop BB5_204 Depth=1
                                        @     Parent Loop BB5_309 Depth=2
                                        @       Parent Loop BB5_328 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r7, #-8]
	sub	r5, r6, r2
	cmp	r5, r1
	bge	.LBB5_426
@ %bb.420:                              @   in Loop: Header=BB5_419 Depth=4
	ldr	r5, [r7, #-4]
	add	r4, r5, r2
	cmp	r1, r4
	bge	.LBB5_417
@ %bb.421:                              @   in Loop: Header=BB5_419 Depth=4
	ldr	r4, [r7, #4]
	cmp	r1, r4
	blt	.LBB5_418
@ %bb.422:                              @   in Loop: Header=BB5_419 Depth=4
	ldr	r4, [r7, #8]
	cmp	r1, r4
	bgt	.LBB5_418
@ %bb.423:                              @   in Loop: Header=BB5_419 Depth=4
	subs	r5, r1, r5
	mov	r4, #0
	movle	r5, r4
	subs	r6, r6, r1
	movle	r6, r5
	ldr	r5, [r7]
	add	r6, r5, r6
	cmp	r11, r6
	movge	r11, r6
	b	.LBB5_418
.LBB5_424:                              @   in Loop: Header=BB5_328 Depth=3
	str	r0, [sp, #424]                  @ 4-byte Spill
	mvn	r0, #-1073741824
	str	r3, [sp, #452]                  @ 4-byte Spill
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	ldr	r9, [sp, #404]                  @ 4-byte Reload
.LBB5_425:                              @   in Loop: Header=BB5_328 Depth=3
	str	r0, [sp, #420]                  @ 4-byte Spill
	b	.LBB5_427
.LBB5_426:                              @   in Loop: Header=BB5_328 Depth=3
	str	r9, [sp, #452]                  @ 4-byte Spill
	str	r11, [sp, #420]                 @ 4-byte Spill
	add	r11, sp, #480
	str	r0, [sp, #424]                  @ 4-byte Spill
	ldr	r9, [sp, #404]                  @ 4-byte Reload
.LBB5_427:                              @   in Loop: Header=BB5_328 Depth=3
	ldr	r8, [sp, #364]                  @ 4-byte Reload
	add	r7, r12, #1
	ldr	r6, [sp, #412]                  @ 4-byte Reload
	add	r2, sp, #736
	ldr	r5, [sp, #348]                  @ 4-byte Reload
	add	lr, sp, #12
	ldrb	r0, [r8, r12]
	ldr	r4, [sp, #376]                  @ 4-byte Reload
	ldrb	r3, [r6, r12]
	ldrb	r1, [r8, r7]
	str	r2, [sp, #28]
	add	r2, sp, #752
	str	r2, [sp, #24]
	add	r2, sp, #768
	stm	lr, {r0, r1, r2}
	mov	r1, r5
	ldr	r0, [sp, #448]                  @ 4-byte Reload
	mov	r2, r12
	str	r0, [sp, #4]
	mov	r0, r11
	str	r3, [sp, #404]                  @ 4-byte Spill
	str	r3, [sp, #8]
	mov	r3, r4
	str	r10, [sp]
	bl	px_light
	str	r0, [sp, #448]                  @ 4-byte Spill
	add	r12, sp, #12
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	ldr	r2, [sp, #320]                  @ 4-byte Reload
	ldrb	r3, [r6, r7]
	ldrb	r0, [r8, r0]
	ldrb	r1, [r8, r7]
	str	r2, [sp, #28]
	ldr	r2, [sp, #316]                  @ 4-byte Reload
	str	r2, [sp, #24]
	ldr	r2, [sp, #312]                  @ 4-byte Reload
	stm	r12, {r0, r1, r2}
	mov	r1, r5
	mov	r2, r7
	ldr	r0, [sp, #428]                  @ 4-byte Reload
	str	r0, [sp, #4]
	mov	r0, r11
	str	r3, [sp, #400]                  @ 4-byte Spill
	str	r3, [sp, #8]
	mov	r3, r4
	str	r9, [sp]
	bl	px_light
	mov	r4, r0
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	ldr	r9, [sp, #408]                  @ 4-byte Reload
	ldr	r1, [sp, #396]                  @ 4-byte Reload
	ldr	r2, [sp, #460]                  @ 4-byte Reload
	ldrb	r0, [r9, r0]
	ldr	r6, [sp, #360]                  @ 4-byte Reload
	ldrb	r11, [r1, r2]
	ldrb	r10, [r1, r7]
	ldr	r1, [sp, #332]                  @ 4-byte Reload
	str	r0, [sp, #8]
	mov	r3, r6
	ldr	r0, [sp, #432]                  @ 4-byte Reload
	str	r1, [sp, #28]
	ldr	r1, [sp, #328]                  @ 4-byte Reload
	str	r0, [sp, #4]
	ldr	r0, [sp, #416]                  @ 4-byte Reload
	ldr	r2, [sp, #460]                  @ 4-byte Reload
	str	r1, [sp, #24]
	ldr	r1, [sp, #324]                  @ 4-byte Reload
	str	r0, [sp]
	add	r0, sp, #480
	str	r1, [sp, #20]
	mov	r1, r5
	str	r10, [sp, #16]
	str	r11, [sp, #12]
	bl	px_light
	ldrb	r1, [r9, r7]
	mov	r3, r6
	str	r1, [sp, #8]
	ldr	r1, [sp, #436]                  @ 4-byte Reload
	str	r1, [sp, #4]
	ldr	r1, [sp, #420]                  @ 4-byte Reload
	ldr	r2, [sp, #344]                  @ 4-byte Reload
	str	r1, [sp]
	ldr	r1, [sp, #448]                  @ 4-byte Reload
	str	r2, [sp, #28]
	ldr	r2, [sp, #340]                  @ 4-byte Reload
	orr	r1, r4, r1
	str	r11, [sp, #12]
	add	r11, sp, #480
	str	r2, [sp, #24]
	orr	r4, r1, r0
	ldr	r2, [sp, #336]                  @ 4-byte Reload
	mov	r0, r11
	str	r2, [sp, #20]
	mov	r1, r5
	mov	r2, r7
	str	r10, [sp, #16]
	bl	px_light
	ldr	r5, [sp, #460]                  @ 4-byte Reload
	orrs	r0, r4, r0
	beq	.LBB5_327
@ %bb.428:                              @   in Loop: Header=BB5_328 Depth=3
	add	r3, sp, #768
	ldr	r6, [sp, #404]                  @ 4-byte Reload
	ldm	r3, {r0, r1, r2, r3}
	add	r0, r0, r6
	ldr	r6, [sp, #412]                  @ 4-byte Reload
	usat	r0, #8, r0
	strb	r0, [r6, r5]
	ldr	r0, [sp, #400]                  @ 4-byte Reload
	add	r0, r1, r0
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	usat	r0, #8, r0
	strb	r0, [r6, r7]
	ldrb	r0, [r1, r5]
	add	r0, r2, r0
	ldr	r2, [sp, #756]
	usat	r0, #8, r0
	strb	r0, [r1, r5]
	ldrb	r0, [r1, r7]
	add	r0, r3, r0
	usat	r0, #8, r0
	strb	r0, [r1, r7]
	ldr	r1, [sp, #308]                  @ 4-byte Reload
	ldrb	r0, [r8, r5]
	ldr	r3, [r1, #20]
	ldr	r1, [sp, #752]
	cmp	r3, #1
	add	r1, r2, r1
	bne	.LBB5_326
@ %bb.429:                              @   in Loop: Header=BB5_328 Depth=3
	add	r1, r1, #256
	add	r6, sp, #736
	ldr	r4, [sp, #396]                  @ 4-byte Reload
	add	r0, r0, r1, asr #9
	ldm	r6, {r1, r2, r3, r6}
	usat	r0, #8, r0
	add	r1, r1, r2
	strb	r0, [r8, r5]
	add	r1, r1, #256
	ldrb	r0, [r8, r7]
	ldr	r2, [sp, #764]
	add	r0, r0, r1, asr #9
	ldr	r1, [sp, #760]
	usat	r0, #8, r0
	strb	r0, [r8, r7]
	add	r1, r1, r2
	add	r1, r1, #256
	ldrb	r0, [r4, r5]
	add	r0, r0, r1, asr #9
	add	r1, r3, r6
	usat	r0, #8, r0
	add	r1, r1, #256
	strb	r0, [r4, r5]
	ldrb	r0, [r4, r7]
	add	r0, r0, r1, asr #9
	usat	r0, #8, r0
	strb	r0, [r4, r7]
	b	.LBB5_327
.LBB5_430:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r8, [sp, #208]                  @ 4-byte Reload
	add	r10, sp, #464
	ldr	r11, [sp, #188]                 @ 4-byte Reload
	ldr	r5, [sp, #184]                  @ 4-byte Reload
	ldr	r9, [sp, #180]                  @ 4-byte Reload
	ldr	r7, [sp, #156]                  @ 4-byte Reload
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB5_203
@ %bb.431:                              @   in Loop: Header=BB5_204 Depth=1
	ldr	r4, [sp, #140]                  @ 4-byte Reload
.LBB5_432:                              @   Parent Loop BB5_204 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldr	r1, [r6, #16]
	add	r2, r9, r4
	ldr	r0, [r6]
	mov	r3, r5
	str	r11, [sp]
	mla	r0, r1, r2, r0
	mov	r2, r4
	add	r1, r0, r8
	mov	r0, r10
	bl	grain_span
	add	r4, r4, #1
	cmp	r7, r4
	bne	.LBB5_432
	b	.LBB5_203
.LBB5_433:
	add	sp, sp, #788
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB5_434:
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	mov	r3, #0
	ldr	r1, [sp, #728]
	cmp	r9, r2
	str	r1, [sp, #448]                  @ 4-byte Spill
	mov	r1, #0
	movlt	r2, r9
	str	r1, [sp, #168]                  @ 4-byte Spill
	rsb	r1, r2, r2, lsl #4
	str	r3, [sp, #716]
	mov	r3, #500
	add	r3, r3, r1, lsl #1
	movw	r1, #19923
	movt	r1, #4194
	ldr	r7, [sp, #732]
	smmul	r3, r3, r1
	asr	r4, r3, #6
	add	r3, r4, r3, lsr #31
	bic	r0, r3, #1
	cmp	r0, #8
	blt	.LBB5_196
@ %bb.435:
	lsl	r3, r0, #2
	movw	r6, #34079
	str	r3, [sp, #440]                  @ 4-byte Spill
	movt	r6, #20971
	str	r3, [sp, #480]
	mov	r3, #208
	mul	r4, r0, r3
	str	r7, [sp, #436]                  @ 4-byte Spill
	str	r10, [sp, #372]                 @ 4-byte Spill
	str	r0, [sp, #500]
	str	r0, [sp, #432]                  @ 4-byte Spill
	str	r2, [sp, #428]                  @ 4-byte Spill
	umull	r1, r3, r4, r1
	lsr	r1, r3, #5
	str	r1, [sp, #424]                  @ 4-byte Spill
	str	r1, [sp, #512]
	umull	r1, r4, r4, r6
	mov	r1, #52
	mul	r1, r0, r1
	lsr	r9, r4, #5
	str	r9, [sp, #492]
	umull	r1, r4, r1, r6
	lsr	r1, r4, #6
	str	r1, [sp, #380]                  @ 4-byte Spill
	str	r1, [sp, #484]
	add	r1, r0, r0, lsl #2
	lsl	r1, r1, #4
	umull	r1, r7, r1, r6
	lsr	r1, r7, #5
	str	r1, [sp, #460]                  @ 4-byte Spill
	str	r1, [sp, #520]
	rsb	r1, r0, r0, lsl #4
	str	r1, [sp, #444]                  @ 4-byte Spill
	lsl	r1, r1, #3
	umull	r1, r7, r1, r6
	bic	r1, r4, #31
	add	r10, r9, r7, lsr #5
	umull	r1, r7, r1, r6
	str	r10, [sp, #496]
	lsr	r1, r7, #5
	str	r1, [sp, #488]
	lsr	r1, r4, #5
	lsl	r1, r1, #4
	sub	r1, r1, r4, lsr #5
	lsl	r1, r1, #1
	umull	r1, r4, r1, r6
	lsr	r1, r4, #5
	str	r1, [sp, #504]
	rsb	r1, r0, r0, lsl #3
	lsl	r1, r1, #4
	umull	r1, r7, r1, r6
	lsr	r1, r7, #5
	str	r1, [sp, #508]
	sub	r1, r1, r4, lsr #5
	movw	r4, #0
	movt	r4, #65535
	and	r3, r4, r3, lsl #10
	sdiv	r1, r3, r1
	ldr	r3, [r5, #100]
	str	r1, [sp, #516]
	cmp	r3, #31
	bhi	.LBB5_437
@ %bb.436:
	movw	r1, #0
	mov	r4, #1
	movt	r1, #32772
	and	r4, r4, r1, lsr r3
	b	.LBB5_439
.LBB5_437:
	mov	r4, #0
	cmp	r3, #63
	bhi	.LBB5_439
@ %bb.438:
	sub	r1, r3, #32
	movw	r3, #15367
	movt	r3, #28
	mov	r4, #1
	and	r4, r4, r3, lsr r1
.LBB5_439:
	mov	r1, #10
	str	r4, [sp, #712]
	strb	r1, [sp, #528]
	movw	r1, #52429
	mul	r1, r8, r1
	movw	r4, #5243
	mov	r2, #103
	cmp	lr, #10
	mov	r7, #4
	mov	r3, #12
	movhs	r7, #5
	strb	r3, [sp, #531]
	lsr	r1, r1, #19
	add	r1, r1, r1, lsl #2
	sub	r1, r8, r1, lsl #1
	strb	r1, [sp, #530]
	uxth	r1, r8
	lsr	r1, r1, #2
	smulbb	r1, r1, r4
	mov	r4, #100
	lsr	r1, r1, #17
	mls	r1, r1, r4, r8
	add	r8, sp, #480
	uxth	r1, r1
	mul	r1, r1, r2
	add	r2, r8, #48
	lsr	r1, r1, #10
	strb	r1, [sp, #529]
	movhs	r1, #1
	strbhs	r1, [sp, #532]
	cmp	lr, #10
	mov	r1, r2
	addhs	lr, lr, #246
	strb	lr, [r1, r7]!
	cmp	r12, #10
	ldr	r5, [sp, #380]                  @ 4-byte Reload
	strb	r3, [r1, #1]
	orr	r3, r7, #2
	blo	.LBB5_441
@ %bb.440:
	mov	r1, #205
	mul	r1, r12, r1
	ubfx	r1, r1, #11, #5
	strb	r1, [r2, r3]
	add	r3, r7, #3
.LBB5_441:
	mov	r1, #205
	cmp	r11, #2
	mul	r1, r12, r1
	lsr	r7, r1, #11
	ubfx	r1, r1, #11, #5
	add	r1, r1, r7, lsl #2
	sub	r7, r12, r1, lsl #1
	mov	r1, r2
	strb	r7, [r1, r3]!
	add	r7, r3, #1
	bne	.LBB5_445
@ %bb.442:
	mov	r6, #12
	ldr	r0, [sp, #456]                  @ 4-byte Reload
	strb	r6, [r2, r7]
	add	r7, r3, #3
	cmp	r0, #10
	strb	r6, [r1, #2]
	blo	.LBB5_444
@ %bb.443:
	mov	r1, #205
	mul	r1, r0, r1
	ubfx	r1, r1, #11, #5
	strb	r1, [r2, r7]
	add	r7, r3, #4
.LBB5_444:
	mov	r1, #205
	mul	r3, r0, r1
	lsr	r6, r3, #11
	ubfx	r3, r3, #11, #5
	add	r3, r3, r6, lsl #2
	sub	r0, r0, r3, lsl #1
	strb	r0, [r2, r7]!
	ldr	r3, [sp, #452]                  @ 4-byte Reload
	add	r7, r7, #4
	uxtb	r0, r3
	smulbb	r0, r0, r1
	lsr	r0, r0, #11
	add	r1, r0, r0, lsl #2
	strb	r0, [r2, #2]
	mov	r0, #11
	sub	r1, r3, r1, lsl #1
	strb	r1, [r2, #3]
	strb	r0, [r2, #1]
.LBB5_445:
	ldr	r0, [sp, #424]                  @ 4-byte Reload
	mov	r12, #0
	ldr	r1, [sp, #444]                  @ 4-byte Reload
	add	r0, r0, r5
	movw	r5, #34079
	movt	r5, #20971
	str	r7, [sp, #524]
	lsl	r1, r1, #2
	umull	r1, r2, r1, r5
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	add	r2, r1, r2, lsr #5
	mov	r1, #55
	mul	r3, r10, r1
	mul	r1, r9, r1
	umull	r3, r6, r3, r5
	umull	r1, r3, r1, r5
	mov	r5, #0
	add	r1, r8, #128
	str	r1, [sp, #456]                  @ 4-byte Spill
	lsr	r6, r6, #5
	add	r1, r8, #64
	str	r1, [sp, #452]                  @ 4-byte Spill
	lsr	r3, r3, #5
	b	.LBB5_447
.LBB5_446:                              @   in Loop: Header=BB5_447 Depth=1
	add	r12, r12, #1
	add	r5, r1, r5
	cmp	r7, r12
	str	r4, [lr, #128]
	beq	.LBB5_450
.LBB5_447:                              @ =>This Inner Loop Header: Depth=1
	add	lr, r8, r12, lsl #2
	add	r1, r8, r12
	mov	r4, r9
	str	r5, [lr, #64]
	ldrb	r11, [r1, #48]
	mov	r1, r10
	cmp	r11, #10
	blo	.LBB5_446
@ %bb.448:                              @   in Loop: Header=BB5_447 Depth=1
	mov	r4, r0
	mov	r1, r3
	beq	.LBB5_446
@ %bb.449:                              @   in Loop: Header=BB5_447 Depth=1
	cmp	r11, #11
	ldr	r4, [sp, #460]                  @ 4-byte Reload
	mov	r1, r2
	movne	r4, #0
	movne	r1, r6
	b	.LBB5_446
.LBB5_450:
	mvn	r0, #3
	ldr	r1, [sp, #452]                  @ 4-byte Reload
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	add	r0, r0, r7, lsl #2
	movw	r4, #34079
	ldr	r6, [sp, #428]                  @ 4-byte Reload
	ldr	r1, [r1, r0]
	movt	r4, #20971
	ldr	r0, [r2, r0]
	movw	r7, #45613
	add	lr, r0, r1
	ldr	r0, [sp, #444]                  @ 4-byte Reload
	movt	r7, #61341
	ldr	r9, [sp, #236]                  @ 4-byte Reload
	ldr	r2, [sp, #436]                  @ 4-byte Reload
	lsl	r0, r0, #4
	ldr	r5, [sp, #448]                  @ 4-byte Reload
	umull	r0, r1, r0, r4
	add	r11, r2, r9
	add	r0, lr, r1, lsr #5
	mov	r1, #100
	mul	r1, r6, r1
	add	r1, r1, #500
	smmul	r1, r1, r7
	asr	r3, r1, #6
	add	r1, r3, r1, lsr #31
	add	r1, r11, r1
	rsb	r3, r0, r1, lsl #2
	mov	r0, #75
	mul	r0, r6, r0
	ldr	r6, [sp, #432]                  @ 4-byte Reload
	str	r3, [sp, #672]
	add	r0, r0, #500
	smmul	r0, r0, r7
	asr	r1, r0, #6
	add	r0, r1, r0, lsr #31
	ldr	r1, [sp, #196]                  @ 4-byte Reload
	add	r8, r5, r1
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	add	r0, r8, r0
	rsb	r7, r1, r0, lsl #2
	mov	r1, #560
	mul	r1, r6, r1
	ldr	r0, [sp, #440]                  @ 4-byte Reload
	mov	r6, #0
	sub	r0, r7, r0
	str	r0, [sp, #676]
	str	r6, [sp, #168]                  @ 4-byte Spill
	umull	r1, r4, r1, r4
	sub	r1, r3, r4, lsr #5
	cmp	r1, r2, lsl #2
	bge	.LBB5_452
@ %bb.451:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	b	.LBB5_480
.LBB5_452:
	lsr	r4, r4, #5
	sub	r0, r0, r4
	cmp	r0, r5, lsl #2
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r10, [sp, #372]                 @ 4-byte Reload
	blt	.LBB5_196
@ %bb.453:
	add	r4, r4, #3
	mvn	r12, #1
	and	r9, r12, r0, asr #2
	add	r0, r7, r4
	mov	r7, r8
	mov	r6, r11
	cmp	r8, r0, asr #2
	and	r12, r12, r1, asr #2
	asrgt	r7, r0, #2
	str	r9, [sp, #688]
	add	r7, r7, #1
	str	r12, [sp, #680]
	bic	r0, r7, #1
	add	r7, lr, r4
	add	r3, r7, r3
	str	r0, [sp, #692]
	mvn	r7, #0
	cmp	r11, r3, asr #2
	asrgt	r6, r3, #2
	add	r3, r6, #1
	bic	r3, r3, #1
	ldr	r6, [sp, #440]                  @ 4-byte Reload
	cmp	r3, r11
	str	r3, [sp, #684]
	subgt	r3, r3, #2
	strgt	r3, [sp, #684]
	cmp	r0, r8
	add	r7, r7, r6, lsr #3
	subgt	r0, r0, #2
	lsr	r1, r6, #3
	sub	r2, r0, r9
	strgt	r0, [sp, #692]
	ldr	r0, [sp, #824]
	add	r2, r7, r2, lsl #2
	str	r1, [sp, #696]
	sdiv	r10, r2, r1
	sub	r2, r3, r12
	str	r10, [sp, #704]
	cmp	r0, #0
	add	r2, r7, r2, lsl #2
	sdiv	r11, r2, r1
	str	r11, [sp, #700]
	beq	.LBB5_461
@ %bb.454:
	mul	r2, r10, r11
	cmp	r2, #4096
	bhi	.LBB5_461
@ %bb.455:
	ldr	r3, [r5, #52]
	cmp	r10, #1
	add	r0, r3, #119808
	str	r0, [sp, #356]                  @ 4-byte Spill
	add	r0, r3, #111616
	str	r0, [sp, #368]                  @ 4-byte Spill
	blt	.LBB5_478
@ %bb.456:
	ldr	r0, [sp, #116]                  @ 4-byte Reload
	movw	r2, #46058
	movt	r2, #1
	ldr	r5, [sp, #380]                  @ 4-byte Reload
	add	r7, sp, #480
	lsl	r8, r11, #1
	ldr	r0, [r0, #48]
	str	r0, [sp, #344]                  @ 4-byte Spill
	add	r0, r3, r2
	str	r0, [sp, #392]                  @ 4-byte Spill
	ldr	r0, [sp, #440]                  @ 4-byte Reload
	str	r3, [sp, #340]                  @ 4-byte Spill
	str	r1, [sp, #408]                  @ 4-byte Spill
	lsr	r2, r0, #6
	lsl	r0, r9, #2
	str	r0, [sp, #352]                  @ 4-byte Spill
	lsl	r0, r12, #2
	str	r0, [sp, #348]                  @ 4-byte Spill
	rsb	r0, r1, r1, lsl #3
	str	r2, [sp, #404]                  @ 4-byte Spill
	lsr	r0, r0, #3
	str	r10, [sp, #376]                 @ 4-byte Spill
	str	r0, [sp, #432]                  @ 4-byte Spill
	add	r0, r1, r1, lsl #2
	lsr	r0, r0, #3
	str	r0, [sp, #428]                  @ 4-byte Spill
	add	r0, r1, r1, lsl #1
	lsr	r4, r0, #3
	mov	r0, #0
	str	r0, [sp, #388]                  @ 4-byte Spill
	ldr	r0, [sp, #368]                  @ 4-byte Reload
	str	r0, [sp, #384]                  @ 4-byte Spill
	str	r4, [sp, #400]                  @ 4-byte Spill
	b	.LBB5_458
.LBB5_457:                              @   in Loop: Header=BB5_458 Depth=1
	ldr	r3, [sp, #388]                  @ 4-byte Reload
	ldr	r10, [sp, #376]                 @ 4-byte Reload
	ldr	r0, [sp, #384]                  @ 4-byte Reload
	add	r3, r3, #1
	cmp	r3, r10
	str	r3, [sp, #388]                  @ 4-byte Spill
	add	r0, r0, r8
	str	r0, [sp, #384]                  @ 4-byte Spill
	beq	.LBB5_462
.LBB5_458:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_460 Depth 2
	cmp	r11, #1
	blt	.LBB5_457
@ %bb.459:                              @   in Loop: Header=BB5_458 Depth=1
	ldr	r3, [sp, #388]                  @ 4-byte Reload
	mov	r6, r11
	ldr	r0, [sp, #352]                  @ 4-byte Reload
	mla	r0, r3, r1, r0
	ldr	r3, [sp, #432]                  @ 4-byte Reload
	add	r3, r0, r3
	str	r3, [sp, #424]                  @ 4-byte Spill
	ldr	r3, [sp, #428]                  @ 4-byte Reload
	add	r3, r0, r3
	str	r3, [sp, #420]                  @ 4-byte Spill
	add	r3, r0, r4
	add	r0, r0, r2
	str	r3, [sp, #416]                  @ 4-byte Spill
	str	r0, [sp, #412]                  @ 4-byte Spill
	ldr	r0, [sp, #348]                  @ 4-byte Reload
	ldr	r3, [sp, #384]                  @ 4-byte Reload
.LBB5_460:                              @   Parent Loop BB5_458 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	str	r6, [sp, #440]                  @ 4-byte Spill
	add	r10, r2, r0
	ldr	r6, [sp, #412]                  @ 4-byte Reload
	str	r0, [sp, #460]                  @ 4-byte Spill
	mov	r0, r7
	mov	r1, r10
	str	r3, [sp, #444]                  @ 4-byte Spill
	mov	r2, r6
	bl	run_e
	str	r0, [sp, #456]                  @ 4-byte Spill
	mov	r2, r6
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	add	r1, r4, r0
	mov	r0, r7
	str	r1, [sp, #448]                  @ 4-byte Spill
	bl	run_e
	cmp	r0, r5
	ldr	r0, [sp, #456]                  @ 4-byte Reload
	mov	r9, #0
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	movwle	r9, #1
	cmp	r0, r5
	ldr	r0, [sp, #428]                  @ 4-byte Reload
	mov	r2, r6
	addle	r9, r9, #1
	add	r1, r0, r1
	mov	r0, r7
	str	r1, [sp, #456]                  @ 4-byte Spill
	bl	run_e
	cmp	r0, r5
	ldr	r0, [sp, #432]                  @ 4-byte Reload
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	mov	r2, r6
	addle	r9, r9, #1
	add	r1, r0, r1
	mov	r0, r7
	str	r1, [sp, #452]                  @ 4-byte Spill
	bl	run_e
	ldr	r4, [sp, #416]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r1, r10
	addle	r9, r9, #1
	str	r10, [sp, #436]                 @ 4-byte Spill
	mov	r2, r4
	bl	run_e
	ldr	r6, [sp, #448]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	mov	r1, r6
	bl	run_e
	ldr	r1, [sp, #456]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	ldr	r1, [sp, #452]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	ldr	r4, [sp, #420]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r1, r10
	addle	r9, r9, #1
	mov	r2, r4
	bl	run_e
	cmp	r0, r5
	mov	r0, r7
	mov	r1, r6
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	ldr	r10, [sp, #456]                 @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	mov	r1, r10
	bl	run_e
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	mov	r1, r6
	bl	run_e
	ldr	r4, [sp, #424]                  @ 4-byte Reload
	cmp	r0, r5
	ldr	r1, [sp, #436]                  @ 4-byte Reload
	mov	r0, r7
	addle	r9, r9, #1
	mov	r2, r4
	bl	run_e
	ldr	r1, [sp, #448]                  @ 4-byte Reload
	cmp	r0, r5
	mov	r0, r7
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	cmp	r0, r5
	mov	r0, r7
	mov	r1, r10
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	cmp	r0, r5
	mov	r0, r7
	mov	r1, r6
	mov	r2, r4
	addle	r9, r9, #1
	bl	run_e
	cmp	r0, r5
	ldr	r3, [sp, #444]                  @ 4-byte Reload
	addle	r9, r9, #1
	ldr	r6, [sp, #440]                  @ 4-byte Reload
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	lsl	r0, r9, #4
	ldr	r2, [sp, #404]                  @ 4-byte Reload
	strh	r0, [r3], #2
	subs	r6, r6, #1
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	ldr	r4, [sp, #400]                  @ 4-byte Reload
	add	r0, r0, r1
	bne	.LBB5_460
	b	.LBB5_457
.LBB5_461:
	mov	r0, #0
	str	r0, [sp, #700]
	mov	r0, #1
	str	r0, [sp, #168]                  @ 4-byte Spill
	b	.LBB5_479
.LBB5_462:
	ldr	r0, [sp, #344]                  @ 4-byte Reload
	movw	r1, #14880
	movt	r1, #1
	mov	r12, #0
	add	r9, r0, r1
	b	.LBB5_464
.LBB5_463:                              @   in Loop: Header=BB5_464 Depth=1
	ldr	r0, [sp, #392]                  @ 4-byte Reload
	add	r12, r12, #1
	cmp	r12, r10
	add	r0, r0, r8
	str	r0, [sp, #392]                  @ 4-byte Spill
	beq	.LBB5_469
.LBB5_464:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_466 Depth 2
                                        @       Child Loop BB5_467 Depth 3
	cmp	r11, #1
	blt	.LBB5_463
@ %bb.465:                              @   in Loop: Header=BB5_464 Depth=1
	mul	r0, r12, r11
	ldr	r1, [sp, #356]                  @ 4-byte Reload
	mov	r6, #0
	add	r3, r1, r0, lsl #1
	ldr	r1, [sp, #392]                  @ 4-byte Reload
.LBB5_466:                              @   Parent Loop BB5_464 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_467 Depth 3
	mvn	r5, #22
	mov	r4, r1
	mov	r0, r9
	mov	r2, #0
.LBB5_467:                              @   Parent Loop BB5_464 Depth=1
                                        @     Parent Loop BB5_466 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r7, r6, r5
	add	r7, r7, #12
	cmp	r7, r11
	ldrhlo	r7, [r4]
	add	r4, r4, #2
	ldrlo	lr, [r0]
	add	r0, r0, #4
	mlalo	r2, lr, r7, r2
	adds	r5, r5, #1
	blo	.LBB5_467
@ %bb.468:                              @   in Loop: Header=BB5_466 Depth=2
	add	r2, r2, #2048
	add	r0, r3, r6, lsl #1
	add	r6, r6, #1
	add	r1, r1, #2
	lsr	r2, r2, #12
	cmp	r6, r11
	strh	r2, [r0]
	bne	.LBB5_466
	b	.LBB5_463
.LBB5_469:
	mov	r0, #22
	ldr	r1, [sp, #340]                  @ 4-byte Reload
	mls	r0, r11, r0, r1
	movw	r1, #14880
	movt	r1, #1
	mov	r2, #0
	add	r0, r0, #119808
	str	r0, [sp, #460]                  @ 4-byte Spill
	ldr	r0, [sp, #344]                  @ 4-byte Reload
	add	lr, r0, r1
	b	.LBB5_471
.LBB5_470:                              @   in Loop: Header=BB5_471 Depth=1
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	add	r2, r2, #1
	cmp	r2, r10
	add	r0, r0, r8
	str	r0, [sp, #460]                  @ 4-byte Spill
	beq	.LBB5_478
.LBB5_471:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_474 Depth 2
                                        @       Child Loop BB5_476 Depth 3
	cmp	r11, #1
	blt	.LBB5_470
@ %bb.472:                              @   in Loop: Header=BB5_471 Depth=1
	mul	r0, r2, r11
	ldr	r1, [sp, #368]                  @ 4-byte Reload
	mov	r6, #0
	add	r9, r1, r0, lsl #1
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	b	.LBB5_474
.LBB5_473:                              @   in Loop: Header=BB5_474 Depth=2
	add	r3, r3, #32768
	add	r0, r9, r6, lsl #1
	add	r6, r6, #1
	add	r1, r1, #2
	lsr	r3, r3, #16
	cmp	r6, r11
	strh	r3, [r0]
	beq	.LBB5_470
.LBB5_474:                              @   Parent Loop BB5_471 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB5_476 Depth 3
	mvn	r4, #22
	mov	r0, r1
	mov	r5, lr
	mov	r3, #0
	b	.LBB5_476
.LBB5_475:                              @   in Loop: Header=BB5_476 Depth=3
	add	r0, r0, r8
	add	r5, r5, #4
	adds	r4, r4, #1
	bhs	.LBB5_473
.LBB5_476:                              @   Parent Loop BB5_471 Depth=1
                                        @     Parent Loop BB5_474 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r7, r2, r4
	adds	r7, r7, #12
	bmi	.LBB5_475
@ %bb.477:                              @   in Loop: Header=BB5_476 Depth=3
	cmp	r7, r10
	ldrhlt	r7, [r0]
	ldrlt	r12, [r5]
	mlalt	r3, r12, r7, r3
	b	.LBB5_475
.LBB5_478:
	ldr	r0, [sp, #356]                  @ 4-byte Reload
	str	r0, [sp, #716]
	ldr	r0, [sp, #368]                  @ 4-byte Reload
	str	r0, [sp, #708]
	mov	r0, #1
	str	r0, [sp, #168]                  @ 4-byte Spill
	ldr	r5, [sp, #116]                  @ 4-byte Reload
.LBB5_479:
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r9, [sp, #236]                  @ 4-byte Reload
.LBB5_480:
	ldr	r10, [sp, #372]                 @ 4-byte Reload
	b	.LBB5_196
.Lfunc_end5:
	.size	process, .Lfunc_end5-process
                                        @ -- End function
	.p2align	2                               @ -- Begin function grain_span
	.type	grain_span,%function
grain_span:                             @ @grain_span
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #48
	ldr	r4, [sp, #84]
	bic	r6, r3, #127
	str	r3, [sp, #16]                   @ 4-byte Spill
	cmp	r6, r4
	bhs	.LBB6_32
@ %bb.1:
	mov	r11, r0
	ldr	r9, [r0, #4]
	mov	r7, r2
	lsr	r0, r2, #7
	movw	r2, #51831
	add	r5, r6, #128
	movt	r2, #34283
	mov	r10, r1
	mul	r0, r0, r2
	str	r1, [sp, #4]                    @ 4-byte Spill
	str	r11, [sp]                       @ 4-byte Spill
	str	r0, [sp, #12]                   @ 4-byte Spill
	lsl	r0, r7, #8
	str	r0, [sp, #8]                    @ 4-byte Spill
	b	.LBB6_3
.LBB6_2:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	r5, [sp, #44]                   @ 4-byte Reload
	ldr	r6, [sp, #28]                   @ 4-byte Reload
	add	r5, r5, #128
	cmp	r6, r4
	bhs	.LBB6_32
.LBB6_3:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB6_6 Depth 2
                                        @     Child Loop BB6_10 Depth 2
                                        @     Child Loop BB6_13 Depth 2
                                        @     Child Loop BB6_17 Depth 2
                                        @     Child Loop BB6_20 Depth 2
                                        @     Child Loop BB6_24 Depth 2
                                        @     Child Loop BB6_27 Depth 2
                                        @     Child Loop BB6_31 Depth 2
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	movw	r1, #31153
	mov	r12, r6
	movt	r1, #40503
	cmp	r0, r6
	ldr	r2, [r11, #8]
	movhi	r12, r0
	lsr	r0, r6, #7
	mul	r0, r0, r1
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	add	r6, r6, #128
	cmp	r6, r4
	mov	r7, r4
	movlo	r7, r6
	str	r5, [sp, #44]                   @ 4-byte Spill
	mov	lr, r7
	add	r8, r10, r12
	eor	r0, r0, r1
	ldr	r1, [r11]
	eor	r0, r0, r2
	movw	r2, #15469
	movt	r2, #11291
	str	r1, [sp, #40]                   @ 4-byte Spill
	eor	r0, r0, r0, lsr #15
	ldr	r1, [r11, #12]
	mov	r3, r7
	str	r6, [sp, #28]                   @ 4-byte Spill
	mul	r0, r0, r2
	movw	r2, #11577
	movt	r2, #10618
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r2
	eor	r2, r0, r0, lsr #15
	add	r0, r2, r12
	str	r0, [sp, #36]                   @ 4-byte Spill
	uxtb	r0, r0
	sub	r0, r12, r0
	add	r0, r0, #256
	str	r0, [sp, #24]                   @ 4-byte Spill
	cmp	r0, r7
	movlo	lr, r0
	cmp	r4, r5
	movlo	r5, r4
	ldr	r4, [sp, #8]                    @ 4-byte Reload
	add	r0, r12, #4
	cmp	r1, #0
	add	r2, r2, r4
	str	r5, [sp, #20]                   @ 4-byte Spill
	and	r2, r2, #65280
	str	r2, [sp, #32]                   @ 4-byte Spill
	beq	.LBB6_18
@ %bb.4:                                @   in Loop: Header=BB6_3 Depth=1
	mov	r7, r12
	cmp	r0, lr
	bhi	.LBB6_8
@ %bb.5:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	uxtab	r0, r2, r0
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	add	r11, r2, r0
	mov	r2, #0
.LBB6_6:                                @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r0, r11
	mov	r7, r8
	ldrb	r5, [r0, r2]!
	ldrb	r6, [r7, r2]!
	add	r2, r2, #4
	add	r5, r1, r5, lsl #8
	ldrb	r4, [r7, #2]
	ldrb	r10, [r7, #3]
	ldrb	r5, [r5, r6]
	strb	r5, [r7]
	ldrb	r5, [r0, #1]
	ldrb	r6, [r7, #1]
	add	r5, r1, r5, lsl #8
	ldrb	r5, [r5, r6]
	strb	r5, [r7, #1]
	ldrb	r5, [r0, #2]
	add	r5, r1, r5, lsl #8
	ldrb	r4, [r5, r4]
	strb	r4, [r7, #2]
	ldrb	r0, [r0, #3]
	add	r0, r1, r0, lsl #8
	ldrb	r0, [r0, r10]
	strb	r0, [r7, #3]
	add	r7, r12, r2
	add	r0, r7, #4
	cmp	r0, lr
	bls	.LBB6_6
@ %bb.7:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	ldr	r11, [sp]                       @ 4-byte Reload
.LBB6_8:                                @   in Loop: Header=BB6_3 Depth=1
	cmp	r7, lr
	bhs	.LBB6_11
@ %bb.9:                                @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	add	r5, r10, r7
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	add	r0, r7, r0
	ldr	r4, [sp, #84]
	uxtab	r0, r0, r2
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r2, r0
	ldr	r2, [sp, #44]                   @ 4-byte Reload
	cmp	r4, r2
	movlo	r2, r4
	ldr	r4, [sp, #24]                   @ 4-byte Reload
	cmp	r2, r4
	movhs	r2, r4
	sub	r2, r7, r2
.LBB6_10:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r0], #1
	adds	r2, r2, #1
	ldrb	r6, [r5]
	add	r4, r1, r4, lsl #8
	ldrb	r4, [r4, r6]
	strb	r4, [r5], #1
	blo	.LBB6_10
.LBB6_11:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r8, [r11, #12]
	add	r0, lr, #4
	mov	r4, r3
	cmp	r0, r3
	bhi	.LBB6_15
@ %bb.12:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r1, [sp, #84]
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	cmp	r1, r0
	movlo	r0, r1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	cmp	r0, r1
	movhs	r0, r1
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	add	r2, r0, #2
	add	r0, r0, r1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	uxtab	r0, r0, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r1, r0
	sub	r5, r0, #256
.LBB6_13:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r7, r10
	ldrb	r0, [r5]
	ldrb	r6, [r7, r2]!
	ldrb	r4, [r7, #-2]
	add	r0, r8, r0, lsl #8
	ldrb	r1, [r7, #-1]
	ldrb	lr, [r7, #1]
	ldrb	r0, [r0, r4]
	strb	r0, [r7, #-2]
	ldrb	r0, [r5, #1]
	add	r0, r8, r0, lsl #8
	ldrb	r0, [r0, r1]
	add	r1, r2, #6
	strb	r0, [r7, #-1]
	ldrb	r0, [r5, #2]
	cmp	r1, r3
	add	r0, r8, r0, lsl #8
	ldrb	r0, [r0, r6]
	strb	r0, [r7]
	ldrb	r0, [r5, #3]
	add	r5, r5, #4
	add	r0, r8, r0, lsl #8
	ldrb	r0, [r0, lr]
	strb	r0, [r7, #1]
	add	r0, r2, #4
	mov	r2, r0
	bls	.LBB6_13
@ %bb.14:                               @   in Loop: Header=BB6_3 Depth=1
	sub	lr, r0, #2
	mov	r4, r3
.LBB6_15:                               @   in Loop: Header=BB6_3 Depth=1
	cmp	lr, r4
	ldr	r4, [sp, #84]
	bhs	.LBB6_2
@ %bb.16:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	add	r7, r10, lr
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, lr, r0
	uxtab	r0, r0, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r1, r0
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	sub	r0, r0, #256
	sub	r2, lr, r1
.LBB6_17:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r0], #1
	adds	r2, r2, #1
	ldrb	r6, [r7]
	add	r1, r8, r1, lsl #8
	ldrb	r1, [r1, r6]
	strb	r1, [r7], #1
	blo	.LBB6_17
	b	.LBB6_2
.LBB6_18:                               @   in Loop: Header=BB6_3 Depth=1
	mov	r2, r12
	cmp	r0, lr
	bhi	.LBB6_22
@ %bb.19:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	mov	r11, #0
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	uxtab	r0, r1, r0
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r10, r1, r0
.LBB6_20:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r0, r8
	mov	r1, r10
	ldrb	r4, [r0, r11]!
	ldrsb	r2, [r1, r11]!
	add	r11, r11, #4
	ldr	r5, [r9, r4, lsl #2]
	mul	r2, r5, r2
	ldrb	r5, [r0, #3]
	add	r2, r2, #524288
	add	r2, r4, r2, asr #20
	ldrb	r4, [r0, #2]
	usat	r2, #8, r2
	strb	r2, [r0]
	ldrb	r2, [r0, #1]
	ldrsb	r7, [r1, #1]
	ldr	r6, [r9, r2, lsl #2]
	mul	r6, r6, r7
	add	r6, r6, #524288
	add	r2, r2, r6, asr #20
	usat	r2, #8, r2
	strb	r2, [r0, #1]
	ldr	r2, [r9, r4, lsl #2]
	ldrsb	r6, [r1, #2]
	mul	r2, r2, r6
	add	r2, r2, #524288
	add	r2, r4, r2, asr #20
	usat	r2, #8, r2
	strb	r2, [r0, #2]
	ldr	r2, [r9, r5, lsl #2]
	ldrsb	r1, [r1, #3]
	mul	r1, r2, r1
	add	r2, r12, r11
	add	r1, r1, #524288
	add	r1, r5, r1, asr #20
	usat	r1, #8, r1
	strb	r1, [r0, #3]
	add	r0, r2, #4
	cmp	r0, lr
	bls	.LBB6_20
@ %bb.21:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	mov	r7, r3
	ldr	r11, [sp]                       @ 4-byte Reload
.LBB6_22:                               @   in Loop: Header=BB6_3 Depth=1
	cmp	r2, lr
	bhs	.LBB6_25
@ %bb.23:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r2, r0
	ldr	r4, [sp, #84]
	uxtab	r0, r0, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r1, r0
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	cmp	r4, r1
	movlo	r1, r4
	ldr	r4, [sp, #24]                   @ 4-byte Reload
	cmp	r1, r4
	movhs	r1, r4
	sub	r6, r2, r1
	add	r2, r10, r2
.LBB6_24:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r2]
	adds	r6, r6, #1
	ldrsb	r5, [r0], #1
	ldr	r4, [r9, r1, lsl #2]
	mul	r4, r4, r5
	add	r4, r4, #524288
	add	r1, r1, r4, asr #20
	usat	r1, #8, r1
	strb	r1, [r2], #1
	blo	.LBB6_24
.LBB6_25:                               @   in Loop: Header=BB6_3 Depth=1
	add	r0, lr, #4
	cmp	r0, r7
	bhi	.LBB6_29
@ %bb.26:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r1, [sp, #84]
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	cmp	r1, r0
	movlo	r0, r1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	cmp	r0, r1
	movhs	r0, r1
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	add	r2, r0, #2
	add	r0, r0, r1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	uxtab	r0, r0, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r1, r0
	sub	r6, r0, #256
.LBB6_27:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r0, r10
	ldrsb	r5, [r6]
	ldrb	r8, [r0, r2]!
	ldrb	r7, [r0, #-2]
	ldrb	r1, [r0, #-1]
	ldrb	lr, [r0, #1]
	ldr	r4, [r9, r7, lsl #2]
	mul	r4, r4, r5
	add	r4, r4, #524288
	add	r4, r7, r4, asr #20
	usat	r4, #8, r4
	strb	r4, [r0, #-2]
	ldr	r4, [r9, r1, lsl #2]
	ldrsb	r5, [r6, #1]
	mul	r4, r4, r5
	add	r4, r4, #524288
	add	r4, r1, r4, asr #20
	usat	r4, #8, r4
	strb	r4, [r0, #-1]
	ldr	r4, [r9, r8, lsl #2]
	ldrsb	r5, [r6, #2]
	mul	r4, r4, r5
	add	r4, r4, #524288
	add	r1, r8, r4, asr #20
	usat	r1, #8, r1
	strb	r1, [r0]
	ldrsb	r4, [r6, #3]
	add	r6, r6, #4
	ldr	r1, [r9, lr, lsl #2]
	mul	r1, r1, r4
	add	r1, r1, #524288
	add	r1, lr, r1, asr #20
	usat	r1, #8, r1
	strb	r1, [r0, #1]
	add	r0, r2, #4
	add	r1, r2, #6
	mov	r2, r0
	cmp	r1, r3
	bls	.LBB6_27
@ %bb.28:                               @   in Loop: Header=BB6_3 Depth=1
	sub	lr, r0, #2
	mov	r7, r3
.LBB6_29:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r4, [sp, #84]
	cmp	lr, r7
	bhs	.LBB6_2
@ %bb.30:                               @   in Loop: Header=BB6_3 Depth=1
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	add	r5, r10, lr
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, lr, r0
	uxtab	r0, r0, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	sub	r0, r0, r12
	add	r0, r1, r0
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	sub	r0, r0, #256
	sub	r2, lr, r1
.LBB6_31:                               @   Parent Loop BB6_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r5]
	adds	r2, r2, #1
	ldrsb	r6, [r0], #1
	ldr	r7, [r9, r1, lsl #2]
	mul	r7, r7, r6
	add	r7, r7, #524288
	add	r1, r1, r7, asr #20
	usat	r1, #8, r1
	strb	r1, [r5], #1
	blo	.LBB6_31
	b	.LBB6_2
.LBB6_32:
	add	sp, sp, #48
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
	.p2align	2                               @ -- Begin function run_e
	.type	run_e,%function
run_e:                                  @ @run_e
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #44
	ldr	r7, [r0, #196]
	ldr	lr, [r0, #20]
	sub	r12, r2, r7
	mvn	r2, #-1073741824
	rsb	r7, lr, #0
	cmp	r12, r7
	ble	.LBB8_33
@ %bb.1:
	ldr	r7, [r0]
	str	r7, [sp, #40]                   @ 4-byte Spill
	add	r7, r7, lr
	cmp	r12, r7
	bge	.LBB8_33
@ %bb.2:
	ldr	r3, [r0, #44]
	cmp	r3, #0
	beq	.LBB8_33
@ %bb.3:
	ldr	r7, [sp, #40]                   @ 4-byte Reload
	movw	r5, #34079
	ldr	r2, [r0, #192]
	movt	r5, #20971
	mov	r11, #0
	str	r3, [sp, #8]                    @ 4-byte Spill
	add	r6, r7, r7, lsr #31
	sub	r9, r1, r2
	sub	r1, r12, r6, lsr #1
	add	r1, r1, r1, lsl #3
	lsl	r8, r1, #2
	mov	r1, #70
	mul	r1, r7, r1
	smmul	r1, r1, r5
	asr	r4, r1, #5
	add	r4, r4, r1, lsr #31
	mov	r1, #0
	subs	r2, r12, r4
	movle	r2, r1
	sublt	r2, r4, r12
	rsb	r4, r7, r7, lsl #4
	add	r7, r9, r8, asr #8
	lsl	r4, r4, #1
	smmul	r4, r4, r5
	asr	r5, r4, #5
	add	r4, r5, r4, lsr #31
	subs	r5, r12, r4
	movle	r5, r1
	sublt	r5, r4, r12
	cmp	r5, r2
	movge	r5, r2
	sub	r2, r12, r6, asr #1
	cmp	r2, #0
	str	r5, [sp]                        @ 4-byte Spill
	rsbmi	r2, r2, #0
	str	r2, [sp, #4]                    @ 4-byte Spill
	asr	r2, r6, #1
	str	r2, [sp, #36]                   @ 4-byte Spill
	mvn	r2, #-1073741824
	b	.LBB8_6
.LBB8_4:                                @   in Loop: Header=BB8_6 Depth=1
	mov	r2, r9
.LBB8_5:                                @   in Loop: Header=BB8_6 Depth=1
	add	r1, r1, #1
	cmp	r3, r1
	beq	.LBB8_33
.LBB8_6:                                @ =>This Inner Loop Header: Depth=1
	mov	r9, r2
	add	r2, r0, r1, lsl #2
	ldr	r5, [r2, #64]
	sub	r6, r5, lr
	cmp	r7, r6
	blt	.LBB8_32
@ %bb.7:                                @   in Loop: Header=BB8_6 Depth=1
	add	r6, r0, r1
	ldrb	r4, [r6, #48]
	cmp	r4, #12
	beq	.LBB8_4
@ %bb.8:                                @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [r2, #128]
	add	r6, r5, lr
	add	r2, r6, r2
	cmp	r7, r2
	bgt	.LBB8_4
@ %bb.9:                                @   in Loop: Header=BB8_6 Depth=1
	cmp	r4, #9
	bhi	.LBB8_14
@ %bb.10:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r10, [r0, #4]
	ldr	r6, [r0, #8]
	ldr	r2, [r0, #12]
	add	r3, r10, r5
	sub	r5, r5, r10
	str	r6, [sp, #20]                   @ 4-byte Spill
	add	r2, r2, r5
	add	r6, r6, r10
	str	r2, [sp, #16]                   @ 4-byte Spill
	sub	r2, r2, r6
	str	r3, [sp, #24]                   @ 4-byte Spill
	add	r3, r6, r3
	str	r3, [sp, #32]                   @ 4-byte Spill
	str	r2, [sp, #28]                   @ 4-byte Spill
	movw	r2, :lower16:(SEG7-(.LPC8_0+8))
	movt	r2, :upper16:(SEG7-(.LPC8_0+8))
.LPC8_0:
	add	r2, pc, r2
	ldrb	r8, [r2, r4]
	mvn	r2, #-1073741824
	tst	r8, #1
	beq	.LBB8_12
@ %bb.11:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	subs	r4, r7, r2
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	movle	r4, r11
	subs	r2, r2, r7
	movle	r2, r4
	subs	r4, r12, r10
	rsbmi	r4, r4, #0
	add	r2, r2, r4
	mvn	r4, #-1073741824
	cmn	r2, #-1073741823
	movge	r2, r4
.LBB8_12:                               @   in Loop: Header=BB8_6 Depth=1
	tst	r8, #2
	bne	.LBB8_17
@ %bb.13:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r3, #0
	mov	r11, r2
	b	.LBB8_18
.LBB8_14:                               @   in Loop: Header=BB8_6 Depth=1
	cmp	r4, #11
	beq	.LBB8_30
@ %bb.15:                               @   in Loop: Header=BB8_6 Depth=1
	mvn	r2, #-1073741824
	cmp	r4, #10
	bne	.LBB8_31
@ %bb.16:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [r0, #4]
	ldr	r4, [r0, #28]
	ldr	r6, [r0, #24]
	sub	r4, r4, r2
	ldr	r8, [r0, #32]
	subs	r4, r12, r4
	add	r2, r2, r6
	movle	r4, r11
	subs	r2, r2, r12
	movle	r2, r4
	sub	r4, r12, r6
	ldr	r6, [r0, #36]
	mul	r4, r4, r6
	add	r6, r5, r8
	sub	r6, r7, r6
	add	r6, r6, r4, asr #16
	cmp	r6, #0
	rsbmi	r6, r6, #0
	add	r2, r2, r6
	b	.LBB8_31
.LBB8_17:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r4, [sp, #36]                   @ 4-byte Reload
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	sub	r4, r4, r6
	subs	r5, r12, r4
	add	r4, r3, r10, lsl #1
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	movle	r5, r11
	subs	r4, r4, r12
	movle	r4, r5
	subs	r5, r7, r3
	rsbmi	r5, r5, #0
	mov	r3, #0
	add	r11, r4, r5
	cmp	r2, r11
	movlt	r11, r2
.LBB8_18:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	tst	r8, #4
	sub	r2, r2, r10
	str	r2, [sp, #12]                   @ 4-byte Spill
	bne	.LBB8_20
@ %bb.19:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r5, r11
	b	.LBB8_21
.LBB8_20:                               @   in Loop: Header=BB8_6 Depth=1
	sub	r2, r2, r6
	subs	r4, r12, r2
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	movle	r4, r3
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	add	r2, r6, r2
	subs	r2, r2, r12
	movle	r2, r4
	subs	r5, r7, r3
	rsbmi	r5, r5, #0
	add	r5, r2, r5
	cmp	r11, r5
	movlt	r5, r11
.LBB8_21:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r11, #0
	tst	r8, #8
	bne	.LBB8_26
@ %bb.22:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r2, r5
	tst	r8, #16
	beq	.LBB8_27
.LBB8_23:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	sub	r5, r3, r6
	ldr	r3, [sp, #36]                   @ 4-byte Reload
	subs	r4, r12, r5
	add	r5, r6, r3
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	movle	r4, r11
	subs	r5, r5, r12
	movle	r5, r4
	subs	r4, r7, r3
	rsbmi	r4, r4, #0
	add	r4, r5, r4
	cmp	r2, r4
	movlt	r4, r2
	tst	r8, #32
	beq	.LBB8_28
.LBB8_24:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	sub	r2, r2, r6
	subs	r5, r12, r2
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	movle	r5, r11
	add	r2, r2, r10, lsl #1
	subs	r2, r2, r12
	movle	r2, r5
	subs	r6, r7, r3
	rsbmi	r6, r6, #0
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	add	r5, r2, r6
	cmp	r4, r5
	movlt	r5, r4
	tst	r8, #64
	beq	.LBB8_29
.LBB8_25:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	subs	r2, r7, r2
	movle	r2, r11
	subs	r6, r4, r7
	movle	r6, r2
	ldr	r2, [sp, #4]                    @ 4-byte Reload
	add	r2, r6, r2
	cmp	r5, r2
	movlt	r2, r5
	b	.LBB8_31
.LBB8_26:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	subs	r4, r7, r2
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	movle	r4, r11
	subs	r2, r2, r7
	movle	r2, r4
	subs	r4, r12, r3
	rsbmi	r4, r4, #0
	add	r2, r2, r4
	cmp	r5, r2
	movlt	r2, r5
	tst	r8, #16
	bne	.LBB8_23
.LBB8_27:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r4, r2
	tst	r8, #32
	bne	.LBB8_24
.LBB8_28:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r5, r4
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	tst	r8, #64
	bne	.LBB8_25
.LBB8_29:                               @   in Loop: Header=BB8_6 Depth=1
	mov	r2, r5
	b	.LBB8_31
.LBB8_30:                               @   in Loop: Header=BB8_6 Depth=1
	ldr	r6, [r0, #40]
	sub	r2, r7, r5
	ldr	r4, [sp]                        @ 4-byte Reload
	add	r6, r6, r6, lsr #31
	asr	r6, r6, #1
	subs	r2, r2, r6
	rsbmi	r2, r2, #0
	add	r2, r2, r4
.LBB8_31:                               @   in Loop: Header=BB8_6 Depth=1
	cmp	r9, r2
	movlt	r2, r9
	b	.LBB8_5
.LBB8_32:
	mov	r2, r9
.LBB8_33:
	mov	r0, r2
	add	sp, sp, #44
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end8:
	.size	run_e, .Lfunc_end8-run_e
                                        @ -- End function
	.p2align	2                               @ -- Begin function seg_row
	.type	seg_row,%function
seg_row:                                @ @seg_row
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #80
	ldr	r5, [r0, #20]
	mov	r7, r1
	mov	r4, #0
	rsb	r1, r5, #0
	cmp	r7, r1
	ble	.LBB9_107
@ %bb.1:
	ldr	r1, [r0]
	add	r1, r1, r5
	cmp	r7, r1
	bge	.LBB9_107
@ %bb.2:
	ldr	r1, [r0, #44]
	str	r2, [sp, #36]                   @ 4-byte Spill
	cmp	r1, #0
	beq	.LBB9_107
@ %bb.3:
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	lr, #0
	str	r7, [sp, #60]                   @ 4-byte Spill
	sub	r1, r1, #20
	str	r1, [sp, #4]                    @ 4-byte Spill
	add	r1, r0, #128
	str	r1, [sp, #32]                   @ 4-byte Spill
	add	r1, r0, #64
	str	r1, [sp, #28]                   @ 4-byte Spill
	add	r1, r0, #48
	str	r1, [sp, #24]                   @ 4-byte Spill
	str	r0, [sp, #12]                   @ 4-byte Spill
	str	r5, [sp, #64]                   @ 4-byte Spill
	b	.LBB9_6
.LBB9_4:                                @   in Loop: Header=BB9_6 Depth=1
	ldr	r0, [sp, #12]                   @ 4-byte Reload
.LBB9_5:                                @   in Loop: Header=BB9_6 Depth=1
	add	lr, lr, #1
	ldr	r1, [r0, #44]
	cmp	lr, r1
	bhs	.LBB9_107
.LBB9_6:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB9_19 Depth 2
                                        @     Child Loop BB9_24 Depth 2
                                        @     Child Loop BB9_101 Depth 2
                                        @     Child Loop BB9_11 Depth 2
                                        @     Child Loop BB9_36 Depth 2
                                        @     Child Loop BB9_52 Depth 2
                                        @     Child Loop BB9_47 Depth 2
                                        @     Child Loop BB9_64 Depth 2
                                        @     Child Loop BB9_80 Depth 2
                                        @     Child Loop BB9_90 Depth 2
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	ldr	r2, [r1, lr, lsl #2]
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r6, [r1, lr, lsl #2]
	add	r1, r6, r5
	sub	r11, r6, r5
	add	r1, r1, r2
	str	r1, [sp, #68]                   @ 4-byte Spill
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	ldrb	r3, [r1, lr]
	cmp	r3, #9
	bhi	.LBB9_14
@ %bb.7:                                @   in Loop: Header=BB9_6 Depth=1
	str	r4, [sp, #72]                   @ 4-byte Spill
	ldr	r4, [r0, #4]
	ldr	r2, [r0, #8]
	ldr	r9, [r0]
	add	r1, r4, r6
	str	r2, [sp, #20]                   @ 4-byte Spill
	add	r2, r2, r4
	ldr	r0, [r0, #12]
	add	r8, r2, r1
	str	r1, [sp, #76]                   @ 4-byte Spill
	sub	r1, r6, r4
	add	r10, r1, r0
	str	r2, [sp, #48]                   @ 4-byte Spill
	movw	r0, :lower16:(SEG7-(.LPC9_0+8))
	sub	r2, r10, r2
	movt	r0, :upper16:(SEG7-(.LPC9_0+8))
	str	r4, [sp, #40]                   @ 4-byte Spill
.LPC9_0:
	add	r0, pc, r0
	str	r11, [sp, #52]                  @ 4-byte Spill
	str	r2, [sp, #16]                   @ 4-byte Spill
	ldrb	r3, [r0, r3]
	str	r3, [sp, #56]                   @ 4-byte Spill
	tst	r3, #1
	beq	.LBB9_32
@ %bb.8:                                @   in Loop: Header=BB9_6 Depth=1
	subs	r11, r7, r4
	rsbmi	r11, r11, #0
	cmp	r11, r5
	bge	.LBB9_27
@ %bb.9:                                @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	mov	r0, #0
	cmp	r1, #0
	beq	.LBB9_31
@ %bb.10:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r1, r1, lsl #2
	ldr	r2, [sp, #4]                    @ 4-byte Reload
	str	r9, [sp]                        @ 4-byte Spill
	add	r9, r2, r0, lsl #2
	mov	r0, r1
.LBB9_11:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r3, r9
	ldr	r12, [r3], #20
	cmp	r12, r8
	ble	.LBB9_29
@ %bb.12:                               @   in Loop: Header=BB9_11 Depth=2
	mov	r1, r9
	sub	r9, r9, #20
	subs	r0, r0, #1
	ldm	r1, {r2, r4, r5, r6, r7}
	stm	r3, {r2, r4, r5, r6, r7}
	bne	.LBB9_11
@ %bb.13:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB9_30
.LBB9_14:                               @   in Loop: Header=BB9_6 Depth=1
	cmp	r3, #11
	beq	.LBB9_21
@ %bb.15:                               @   in Loop: Header=BB9_6 Depth=1
	cmp	r3, #10
	bne	.LBB9_5
@ %bb.16:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [r0, #4]
	mov	r3, #0
	ldr	r2, [r0, #28]
	ldr	r12, [r0, #24]
	sub	r2, r2, r1
	subs	r2, r7, r2
	add	r1, r1, r12
	movle	r2, r3
	subs	r9, r1, r7
	movle	r9, r2
	cmp	r9, r5
	bge	.LBB9_5
@ %bb.17:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r2, [r0, #36]
	sub	r3, r7, r12
	ldr	r1, [r0, #32]
	mov	r12, #0
	cmp	r4, #0
	mul	r0, r3, r2
	add	r1, r1, r6
	sub	r8, r1, r0, asr #16
	beq	.LBB9_105
@ %bb.18:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	str	r11, [sp, #52]                  @ 4-byte Spill
	mov	r11, r4
	add	r3, r1, r0, lsl #2
	mov	r10, r4
.LBB9_19:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB9_103
@ %bb.20:                               @   in Loop: Header=BB9_19 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r10, r10, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB9_19
	b	.LBB9_104
.LBB9_21:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r9, [r0]
	movw	r2, #34079
	movt	r2, #20971
	ldr	r0, [r0, #40]
	mov	r12, r4
	rsb	r1, r9, r9, lsl #4
	add	r0, r0, r0, lsr #31
	lsl	r1, r1, #1
	smmul	r1, r1, r2
	mov	r2, #0
	add	r8, r6, r0, asr #1
	asr	r3, r1, #5
	add	r1, r3, r1, lsr #31
	subs	r10, r7, r1
	movle	r10, r2
	sublt	r10, r1, r7
	cmp	r10, r5
	bge	.LBB9_28
@ %bb.22:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, #0
	cmp	r12, #0
	str	r11, [sp, #52]                  @ 4-byte Spill
	beq	.LBB9_96
@ %bb.23:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r12, r12, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r12
	add	r4, r1, r0, lsl #2
.LBB9_24:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r4
	ldr	r7, [r1], #20
	cmp	r7, r8
	ble	.LBB9_95
@ %bb.25:                               @   in Loop: Header=BB9_24 Depth=2
	mov	r3, r4
	sub	r4, r4, #20
	subs	r11, r11, #1
	ldm	r3, {r0, r2, r5, r6, r7}
	stm	r1, {r0, r2, r5, r6, r7}
	bne	.LBB9_24
@ %bb.26:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB9_97
.LBB9_27:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	b	.LBB9_32
.LBB9_28:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r4, r12
	b	.LBB9_98
.LBB9_29:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
.LBB9_30:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	ldr	r9, [sp]                        @ 4-byte Reload
.LBB9_31:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r0, r0, lsl #2
	str	r8, [r1, r0, lsl #2]!
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	str	r11, [r1, #8]
	str	r0, [r1, #12]
	mov	r11, r0
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	str	r2, [r1, #4]
	add	r0, r0, #1
	str	r0, [sp, #72]                   @ 4-byte Spill
.LBB9_32:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r9, r9, lsr #31
	str	r0, [sp, #8]                    @ 4-byte Spill
	tst	r3, #2
	asr	r6, r0, #1
	str	r6, [sp, #44]                   @ 4-byte Spill
	beq	.LBB9_42
@ %bb.33:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r1, #0
	sub	r0, r6, r0
	subs	r0, r7, r0
	movle	r0, r1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	add	r1, r1, r4, lsl #1
	subs	r12, r1, r7
	movle	r12, r0
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	cmp	r12, r0
	bge	.LBB9_39
@ %bb.34:                               @   in Loop: Header=BB9_6 Depth=1
	str	r9, [sp]                        @ 4-byte Spill
	mov	r0, #0
	ldr	r9, [sp, #72]                   @ 4-byte Reload
	cmp	r9, #0
	beq	.LBB9_41
@ %bb.35:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r9, r9, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	add	r3, r1, r0, lsl #2
.LBB9_36:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r10
	ble	.LBB9_40
@ %bb.37:                               @   in Loop: Header=BB9_36 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r9, r9, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB9_36
@ %bb.38:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, #0
	b	.LBB9_41
.LBB9_39:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	b	.LBB9_42
.LBB9_40:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, r9
.LBB9_41:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r0, r0, lsl #2
	str	r10, [r1, r0, lsl #2]!
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
	ldr	r9, [sp]                        @ 4-byte Reload
	str	r0, [r1, #16]
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	str	r11, [r1, #12]
	add	r0, r0, #1
	str	r12, [r1, #8]
	str	r10, [r1, #4]
	str	r0, [sp, #72]                   @ 4-byte Spill
.LBB9_42:                               @   in Loop: Header=BB9_6 Depth=1
	sub	r12, r9, r4
	tst	r3, #4
	bne	.LBB9_49
@ %bb.43:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	tst	r3, #8
	beq	.LBB9_70
.LBB9_44:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	subs	r9, r0, r12
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	rsbmi	r9, r9, #0
	cmp	r9, r0
	bge	.LBB9_60
@ %bb.45:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r10, #0
	cmp	r4, #0
	str	r4, [sp, #72]                   @ 4-byte Spill
	beq	.LBB9_56
@ %bb.46:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	add	r3, r1, r0, lsl #2
.LBB9_47:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB9_57
@ %bb.48:                               @   in Loop: Header=BB9_47 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r11, r11, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB9_47
	b	.LBB9_58
.LBB9_49:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r3, [sp, #48]                   @ 4-byte Reload
	mov	r1, #0
	ldr	r2, [sp, #60]                   @ 4-byte Reload
	sub	r0, r12, r3
	subs	r0, r2, r0
	movle	r0, r1
	add	r1, r3, r6
	subs	r9, r1, r2
	movle	r9, r0
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	cmp	r9, r0
	bge	.LBB9_55
@ %bb.50:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r11, [sp, #72]                  @ 4-byte Reload
	mov	r0, #0
	cmp	r11, #0
	beq	.LBB9_67
@ %bb.51:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r11, r11, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	add	r5, r1, r0, lsl #2
.LBB9_52:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r7, [r1], #20
	cmp	r7, r10
	ble	.LBB9_66
@ %bb.53:                               @   in Loop: Header=BB9_52 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r11, r11, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB9_52
@ %bb.54:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB9_68
.LBB9_55:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	b	.LBB9_69
.LBB9_56:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	b	.LBB9_59
.LBB9_57:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r10, r11
.LBB9_58:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB9_59:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r10, r10, lsl #2
	str	r8, [r1, r0, lsl #2]!
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	add	r4, r4, #1
	str	r0, [r1, #16]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	str	r11, [r1, #12]
	str	r9, [r1, #8]
	str	r0, [r1, #4]
.LBB9_60:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
	tst	r3, #16
	beq	.LBB9_71
.LBB9_61:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r2, [sp, #48]                   @ 4-byte Reload
	mov	r1, #0
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	sub	r0, r12, r2
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	subs	r0, r7, r0
	movle	r0, r1
	add	r1, r2, r6
	subs	r9, r1, r7
	movle	r9, r0
	cmp	r9, r5
	bge	.LBB9_75
@ %bb.62:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB9_74
@ %bb.63:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB9_64:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	r7, [r1], #20
	cmp	r7, r0
	ble	.LBB9_72
@ %bb.65:                               @   in Loop: Header=BB9_64 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB9_64
	b	.LBB9_73
.LBB9_66:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, r11
.LBB9_67:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
.LBB9_68:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r0, r0, lsl #2
	str	r10, [r1, r0, lsl #2]!
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	add	r4, r4, #1
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	str	r11, [r1, #12]
	str	r9, [r1, #8]
	str	r10, [r1, #4]
.LBB9_69:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
	tst	r3, #8
	bne	.LBB9_44
.LBB9_70:                               @   in Loop: Header=BB9_6 Depth=1
	tst	r3, #16
	bne	.LBB9_61
.LBB9_71:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	b	.LBB9_76
.LBB9_72:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, r10
.LBB9_73:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB9_74:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r12, r12, lsl #2
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	add	r4, r4, #1
	str	r2, [r1, r0, lsl #2]!
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	str	r11, [r1, #12]
	str	r9, [r1, #8]
	str	r2, [r1, #4]
.LBB9_75:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
.LBB9_76:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	tst	r3, #32
	beq	.LBB9_86
@ %bb.77:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r1, #0
	sub	r0, r6, r0
	subs	r0, r7, r0
	movle	r0, r1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	add	r1, r1, r2, lsl #1
	subs	r9, r1, r7
	movle	r9, r0
	cmp	r9, r5
	bge	.LBB9_85
@ %bb.78:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB9_84
@ %bb.79:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB9_80:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	r7, [r1], #20
	cmp	r7, r0
	ble	.LBB9_82
@ %bb.81:                               @   in Loop: Header=BB9_80 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB9_80
	b	.LBB9_83
.LBB9_82:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, r10
.LBB9_83:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB9_84:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r12, r12, lsl #2
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	add	r4, r4, #1
	str	r2, [r1, r0, lsl #2]!
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	str	r11, [r1, #12]
	str	r9, [r1, #8]
	str	r2, [r1, #4]
.LBB9_85:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
.LBB9_86:                               @   in Loop: Header=BB9_6 Depth=1
	tst	r3, #64
	beq	.LBB9_4
@ %bb.87:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	sub	r9, r7, r0, asr #1
	cmp	r9, #0
	rsbmi	r9, r9, #0
	cmp	r9, r5
	bge	.LBB9_4
@ %bb.88:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB9_92
@ %bb.89:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB9_90:                               @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r7, [r1], #20
	cmp	r7, r8
	ble	.LBB9_93
@ %bb.91:                               @   in Loop: Header=BB9_90 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB9_90
	b	.LBB9_94
.LBB9_92:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	b	.LBB9_106
.LBB9_93:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, r10
.LBB9_94:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	b	.LBB9_106
.LBB9_95:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, r11
.LBB9_96:                               @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
.LBB9_97:                               @   in Loop: Header=BB9_6 Depth=1
	add	r0, r0, r0, lsl #2
	add	r4, r12, #1
	str	r8, [r1, r0, lsl #2]!
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	str	r11, [r1, #12]
	str	r10, [r1, #8]
	str	r8, [r1, #4]
.LBB9_98:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r0, #70
	movw	r1, #34079
	mul	r0, r9, r0
	movt	r1, #20971
	smmul	r0, r0, r1
	asr	r1, r0, #5
	add	r0, r1, r0, lsr #31
	subs	r9, r7, r0
	mov	r1, #0
	movle	r9, r1
	sublt	r9, r0, r7
	cmp	r9, r5
	bge	.LBB9_4
@ %bb.99:                               @   in Loop: Header=BB9_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB9_105
@ %bb.100:                              @   in Loop: Header=BB9_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	str	r11, [sp, #52]                  @ 4-byte Spill
	mov	r11, r4
	add	r3, r1, r0, lsl #2
	mov	r10, r4
.LBB9_101:                              @   Parent Loop BB9_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB9_103
@ %bb.102:                              @   in Loop: Header=BB9_101 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r10, r10, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB9_101
	b	.LBB9_104
.LBB9_103:                              @   in Loop: Header=BB9_6 Depth=1
	mov	r12, r10
.LBB9_104:                              @   in Loop: Header=BB9_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB9_105:                              @   in Loop: Header=BB9_6 Depth=1
	mov	r2, r8
.LBB9_106:                              @   in Loop: Header=BB9_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	add	r0, r12, r12, lsl #2
	add	r4, r4, #1
	str	r8, [r1, r0, lsl #2]!
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	str	r0, [r1, #16]
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	str	r11, [r1, #12]
	str	r9, [r1, #8]
	str	r2, [r1, #4]
	b	.LBB9_5
.LBB9_107:
	mov	r0, r4
	add	sp, sp, #80
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end9:
	.size	seg_row, .Lfunc_end9-seg_row
                                        @ -- End function
	.p2align	2                               @ -- Begin function px_light
	.type	px_light,%function
px_light:                               @ @px_light
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	ldr	r7, [sp, #40]
	mov	r12, r0
	ldr	r6, [sp, #36]
	mov	r4, #0
	ldr	r5, [r0, #20]
	mov	r0, #0
	cmp	r6, r5
	bge	.LBB10_2
@ %bb.1:
	ldr	r5, [r12]
	lsl	r6, r6, #10
	sdiv	r6, r6, r5
	movw	r5, #9760
	add	r6, r1, r6, lsl #1
	movt	r5, #1
	ldrh	r4, [r6, r5]
.LBB10_2:
	orrs	r6, r4, r7
	beq	.LBB10_7
@ %bb.3:
	mov	r6, #10496
	add	r3, r6, r3, lsl #8
	add	r2, r2, #97
	mov	lr, #256
	uxtah	r3, r1, r3
	cmp	r4, #0
	uxtab	r2, r3, r2
	ldrsb	r3, [r2]
	mov	r2, #11
	movw	r9, :lower16:(GAIN_H-(.LPC10_0+8))
	movt	r9, :upper16:(GAIN_H-(.LPC10_0+8))
	smulbb	r2, r3, r2
.LPC10_0:
	add	r9, pc, r9
	add	r2, lr, r2, asr #5
	mul	r8, r2, r7
	beq	.LBB10_5
@ %bb.4:
	ldr	r7, [r12, #232]
	b	.LBB10_6
.LBB10_5:
	ldr	r7, [r12, #232]
	add	r6, r7, r7, lsl #1
	ldr	r6, [r9, r6, lsl #2]
	mul	r6, r8, r6
	cmp	r6, #1048576
	blo	.LBB10_7
.LBB10_6:
	mov	r0, #22
	ldr	r6, [sp, #52]
	smulbb	r0, r3, r0
	add	r3, r7, r7, lsl #1
	ldr	r11, [sp, #44]
	add	r0, lr, r0, asr #5
	mul	lr, r0, r4
	movw	r0, :lower16:(GAIN_C-(.LPC10_1+8))
	movt	r0, :upper16:(GAIN_C-(.LPC10_1+8))
.LPC10_1:
	add	r0, pc, r0
	movw	r4, #359
	mul	r4, r6, r4
	ldr	r7, [r0, r3, lsl #2]!
	ldr	r3, [r9, r3, lsl #2]!
	ldr	r10, [r0, #8]
	mul	r7, lr, r7
	ldr	r12, [r9, #8]
	sub	r4, r4, #45824
	mul	r3, r8, r3
	add	r4, r11, r4, asr #8
	usat	r2, #8, r4
	asr	r3, r3, #20
	add	r3, r3, r7, asr #16
	add	r7, r1, #2080
	add	r7, r7, #73728
	add	r1, r1, #2592
	add	r4, r7, r2, lsl #1
	ldrh	r6, [r4]
	add	r4, r1, #73728
	add	r5, r3, r6
	movw	r3, #4095
	cmp	r5, r3
	ldrb	r6, [r4, r6]
	movge	r5, r3
	ldrb	r1, [r4, r5]
	ldr	r5, [sp, #48]
	add	r1, r2, r1
	sub	r1, r1, r6
	mvn	r6, #182
	usat	r1, #8, r1
	sub	r1, r1, r2
	ldr	r2, [r0, #4]
	mul	r0, lr, r2
	ldr	r2, [r9, #4]
	mul	r2, r8, r2
	asr	r2, r2, #20
	add	r0, r2, r0, asr #16
	mvn	r2, #87
	mul	r2, r5, r2
	ldr	r5, [sp, #52]
	mla	r2, r5, r6, r2
	mul	r5, r8, r12
	add	r2, r2, #34816
	add	r2, r11, r2, asr #8
	usat	r2, #8, r2
	asr	r5, r5, #20
	add	r6, r7, r2, lsl #1
	ldrh	r6, [r6]
	add	r0, r0, r6
	cmp	r0, r3
	ldrb	r6, [r4, r6]
	movge	r0, r3
	ldrb	r0, [r4, r0]
	add	r0, r2, r0
	sub	r0, r0, r6
	mov	r6, #77
	usat	r0, #8, r0
	sub	r0, r0, r2
	mov	r2, #150
	mul	r2, r0, r2
	mla	r9, r1, r6, r2
	ldr	r2, [sp, #48]
	mul	r6, lr, r10
	add	r6, r5, r6, asr #16
	movw	r5, #454
	mul	r5, r2, r5
	movw	r2, #57984
	sub	r2, r5, r2
	add	r2, r11, r2, asr #8
	usat	r2, #8, r2
	add	r7, r7, r2, lsl #1
	ldrh	r7, [r7]
	add	r6, r6, r7
	cmp	r6, r3
	ldrb	r7, [r4, r7]
	movlt	r3, r6
	ldrb	r3, [r4, r3]
	add	r3, r2, r3
	sub	r3, r3, r7
	ldr	r7, [sp, #56]
	usat	r3, #8, r3
	sub	r2, r3, r2
	mov	r3, #29
	mla	r3, r2, r3, r9
	add	r3, r3, #128
	asr	r3, r3, #8
	str	r3, [r7]
	mvn	r3, #42
	mul	r3, r1, r3
	mvn	r7, #84
	mla	r3, r0, r7, r3
	ldr	r7, [sp, #60]
	add	r3, r3, r2, lsl #7
	str	r3, [r7]
	mvn	r3, #106
	mul	r0, r0, r3
	add	r0, r0, r1, lsl #7
	mvn	r1, #20
	mla	r0, r2, r1, r0
	ldr	r1, [sp, #64]
	str	r0, [r1]
	mov	r0, #1
.LBB10_7:
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end10:
	.size	px_light, .Lfunc_end10-px_light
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

	.type	SEG7,%object                    @ @SEG7
    .p2align 4                          @ 原来的只读常量段，并进 .text
SEG7:
	.ascii	"?\006[Ofm}\007\177o"
	.size	SEG7, 10

	.type	GAIN_H,%object                  @ @GAIN_H
	.p2align	2, 0x0
GAIN_H:
	.long	141                             @ 0x8d
	.long	31                              @ 0x1f
	.long	3                               @ 0x3
	.long	56                              @ 0x38
	.long	56                              @ 0x38
	.long	56                              @ 0x38
	.size	GAIN_H, 24

	.type	GAIN_C,%object                  @ @GAIN_C
	.p2align	2, 0x0
GAIN_C:
	.long	819                             @ 0x333
	.long	344                             @ 0x158
	.long	49                              @ 0x31
	.long	410                             @ 0x19a
	.long	410                             @ 0x19a
	.long	410                             @ 0x19a
	.size	GAIN_C, 24

