@ 由 tools/build_tex.py 从 src/tex_fx23.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	crop_rect                       @ -- Begin function crop_rect
	.p2align	2
	.type	crop_rect,%function
crop_rect:                              @ @crop_rect
@ %bb.0:
	push	{r4, r5, r6, r7, r8, lr}
	ldr	lr, [sp, #24]
	mov	r12, r0
	ldr	r8, [sp, #28]
	cmp	r1, #8192
	ldr	r5, [sp, #32]
	mov	r0, #0
	str	r0, [r3]
	cmpls	r12, #8192
	str	r0, [lr]
	str	r12, [r8]
	str	r1, [r5]
	bls	.LBB0_2
.LBB0_1:
	pop	{r4, r5, r6, r7, r8, pc}
.LBB0_2:
	sub	r4, r2, #8
	cmn	r4, #7
	blo	.LBB0_1
@ %bb.3:
	movw	r4, :lower16:(active_rect.AR-(.LPC0_0+8))
	movt	r4, :upper16:(active_rect.AR-(.LPC0_0+8))
.LPC0_0:
	add	r4, pc, r4
	ldrb	r2, [r4, r2, lsl #1]!
	ldrb	r6, [r4, #1]
	mul	r7, r1, r2
	mul	r4, r12, r6
	cmp	r4, r7
	bls	.LBB0_6
@ %bb.4:
	add	r1, r7, r6, lsl #3
	cmp	r1, r6, lsl #4
	lslhs	r2, r6, #4
	udivhs	r1, r1, r2
	lslhs	r1, r1, #4
	cmphs	r12, r1
	bls	.LBB0_1
@ %bb.5:
	str	r1, [r8]
	sub	r0, r12, r1
	movw	r1, #8176
	b	.LBB0_8
.LBB0_6:
	add	r3, r4, r2, lsl #3
	cmp	r3, r2, lsl #4
	lslhs	r2, r2, #4
	udivhs	r2, r3, r2
	lslhs	r2, r2, #4
	cmphs	r1, r2
	bls	.LBB0_1
@ %bb.7:
	sub	r0, r1, r2
	movw	r1, #8190
	mov	r3, lr
	str	r2, [r5]
.LBB0_8:
	and	r0, r1, r0, lsr #1
	str	r0, [r3]
	mov	r0, #1
	pop	{r4, r5, r6, r7, r8, pc}
.Lfunc_end0:
	.size	crop_rect, .Lfunc_end0-crop_rect
                                        @ -- End function
	.globl	tex_crop_wh                     @ -- Begin function tex_crop_wh
	.p2align	2
	.type	tex_crop_wh,%function
tex_crop_wh:                            @ @tex_crop_wh
@ %bb.0:
	push	{r4, r5, r6, lr}
	sub	sp, sp, #8
	mov	r6, r0
	cmp	r1, #8192
	mov	r0, #0
	cmpls	r6, #8192
	bls	.LBB1_2
.LBB1_1:
	add	sp, sp, #8
	pop	{r4, r5, r6, pc}
.LBB1_2:
	sub	r3, r2, #8
	cmn	r3, #7
	blo	.LBB1_1
@ %bb.3:
	movw	r5, :lower16:(active_rect.AR-(.LPC1_0+8))
	movt	r5, :upper16:(active_rect.AR-(.LPC1_0+8))
.LPC1_0:
	add	r5, pc, r5
	ldrb	r2, [r5, r2, lsl #1]!
	ldrb	r4, [r5, #1]
	mul	r3, r1, r2
	mul	r5, r6, r4
	cmp	r5, r3
	bls	.LBB1_6
@ %bb.4:
	add	r2, r3, r4, lsl #3
	cmp	r2, r4, lsl #4
	lslhs	r3, r4, #4
	udivhs	r2, r2, r3
	lslhs	r2, r2, #4
	cmphs	r6, r2
	bls	.LBB1_1
@ %bb.5:
	sub	r12, r6, r2
	add	lr, sp, #4
	movw	r0, #8176
	b	.LBB1_8
.LBB1_6:
	add	r3, r5, r2, lsl #3
	cmp	r3, r2, lsl #4
	lslhs	r2, r2, #4
	udivhs	r2, r3, r2
	lslhs	r4, r2, #4
	cmphs	r1, r4
	bls	.LBB1_1
@ %bb.7:
	sub	r12, r1, r4
	mov	lr, sp
	movw	r0, #8190
	mov	r2, r6
	mov	r1, r4
.LBB1_8:
	and	r0, r0, r12, lsr #1
	str	r0, [lr]
	orr	r0, r2, r1, lsl #16
	add	sp, sp, #8
	pop	{r4, r5, r6, pc}
.Lfunc_end1:
	.size	tex_crop_wh, .Lfunc_end1-tex_crop_wh
                                        @ -- End function
	.globl	tex_uncrop                      @ -- Begin function tex_uncrop
	.p2align	2
	.type	tex_uncrop,%function
tex_uncrop:                             @ @tex_uncrop
@ %bb.0:
	push	{r4, r5, r6, r7, r11, lr}
	sub	sp, sp, #8
	movw	r5, #23
	mov	r12, r0
	add	r6, r0, #-2147483625
	mov	r0, #0
	movt	r5, #54528
	cmp	r6, r5
	blo	.LBB2_8
@ %bb.1:
	ands	r6, r12, #3
	bne	.LBB2_8
@ %bb.2:
	add	r5, r12, #23
	lsr	r6, r12, #20
	cmp	r6, r5, lsr #20
	bhi	.LBB2_7
@ %bb.3:
	movw	r4, #16384
	lsr	r5, r5, #20
	movt	r4, #21248
	orr	r4, r4, r6, lsl #2
	sub	r6, r5, r6
	add	lr, r6, #1
	movw	r5, #32771
.LBB2_4:                                @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r4]
	and	r7, r6, r5
	cmp	r7, #2
	bne	.LBB2_8
@ %bb.5:                                @   in Loop: Header=BB2_4 Depth=1
	ands	r6, r6, #3072
	beq	.LBB2_8
@ %bb.6:                                @   in Loop: Header=BB2_4 Depth=1
	add	r4, r4, #4
	subs	lr, lr, #1
	bne	.LBB2_4
.LBB2_7:
	mov	r0, #0
	cmp	r2, #8192
	cmpls	r1, #8192
	str	r0, [sp]
	str	r0, [sp, #4]
	bls	.LBB2_9
.LBB2_8:
	add	sp, sp, #8
	pop	{r4, r5, r6, r7, r11, pc}
.LBB2_9:
	sub	r7, r3, #8
	cmn	r7, #7
	blo	.LBB2_8
@ %bb.10:
	movw	r7, :lower16:(active_rect.AR-(.LPC2_0+8))
	movt	r7, :upper16:(active_rect.AR-(.LPC2_0+8))
.LPC2_0:
	add	r7, pc, r7
	ldrb	r3, [r7, r3, lsl #1]!
	ldrb	r6, [r7, #1]
	mul	r5, r2, r3
	mul	r4, r1, r6
	cmp	r4, r5
	bls	.LBB2_13
@ %bb.11:
	add	r3, r5, r6, lsl #3
	cmp	r3, r6, lsl #4
	lslhs	r7, r6, #4
	udivhs	r3, r3, r7
	lslhs	r3, r3, #4
	cmphs	r1, r3
	bls	.LBB2_8
@ %bb.12:
	sub	r4, r1, r3
	add	r5, sp, #4
	movw	r6, #8176
	mov	lr, r2
	b	.LBB2_15
.LBB2_13:
	add	r6, r4, r3, lsl #3
	cmp	r6, r3, lsl #4
	lslhs	r3, r3, #4
	udivhs	r3, r6, r3
	lslhs	lr, r3, #4
	cmphs	r2, lr
	bls	.LBB2_8
@ %bb.14:
	sub	r4, r2, lr
	mov	r5, sp
	movw	r6, #8190
	mov	r3, r1
.LBB2_15:
	and	r4, r6, r4, lsr #1
	str	r4, [r5]
	ldrb	r4, [r12]
	sub	r5, r4, #3
	cmn	r5, #2
	blo	.LBB2_8
@ %bb.16:
	ldrh	r5, [r12, #16]
	cmp	r3, r5
	ldrheq	r3, [r12, #18]
	cmpeq	lr, r3
	bne	.LBB2_8
@ %bb.17:
	strh	r2, [r12, #18]
	strh	r1, [r12, #16]
	ldrh	r0, [r12, #20]
	ldr	r2, [sp]
	ldr	r1, [sp, #4]
	ldr	r7, [r12, #4]
	mla	r3, r2, r0, r1
	ldr	r6, [r12, #8]
	sub	r3, r7, r3
	str	r3, [r12, #4]
	subs	r3, r4, #1
	movwne	r3, #1
	lsr	r2, r2, r3
	mla	r0, r2, r0, r1
	sub	r0, r6, r0
	str	r0, [r12, #8]
	mov	r0, #1
	add	sp, sp, #8
	pop	{r4, r5, r6, r7, r11, pc}
.Lfunc_end2:
	.size	tex_uncrop, .Lfunc_end2-tex_uncrop
                                        @ -- End function
	.p2align	2                               @ -- Begin function ram_ok
	.type	ram_ok,%function
ram_ok:                                 @ @ram_ok
@ %bb.0:
	mov	r2, r0
	mov	r0, #0
	cmp	r2, #1426063360
	blo	.LBB3_6
@ %bb.1:
	cmp	r1, #0
	beq	.LBB3_6
@ %bb.2:
	adds	r1, r1, r2
	bhs	.LBB3_6
@ %bb.3:
	cmp	r1, #-2147483648
	bxhi	lr
.LBB3_4:
	sub	r1, r1, #1
	lsr	r2, r2, #20
	cmp	r2, r1, lsr #20
	bls	.LBB3_7
@ %bb.5:
	mov	r0, #1
.LBB3_6:
	bx	lr
.LBB3_7:
	push	{r11, lr}
	lsr	r3, r1, #20
	movw	r1, #16384
	movt	r1, #21248
	movw	r12, #32771
	orr	r1, r1, r2, lsl #2
	sub	r2, r3, r2
	add	lr, r2, #1
.LBB3_8:                                @ =>This Inner Loop Header: Depth=1
	ldr	r3, [r1]
	and	r2, r3, r12
	cmp	r2, #2
	popne	{r11, pc}
.LBB3_9:                                @   in Loop: Header=BB3_8 Depth=1
	ands	r2, r3, #3072
	beq	.LBB3_12
@ %bb.10:                               @   in Loop: Header=BB3_8 Depth=1
	add	r1, r1, #4
	subs	lr, lr, #1
	bne	.LBB3_8
@ %bb.11:
	mov	r0, #1
.LBB3_12:
	pop	{r11, pc}
.Lfunc_end3:
	.size	ram_ok, .Lfunc_end3-ram_ok
                                        @ -- End function
	.globl	tex_cr_clear                    @ -- Begin function tex_cr_clear
	.p2align	2
	.type	tex_cr_clear,%function
tex_cr_clear:                           @ @tex_cr_clear
@ %bb.0:
	mov	r1, #0
	str	r1, [r0, #56]
	str	r1, [r0]
	bx	lr
.Lfunc_end4:
	.size	tex_cr_clear, .Lfunc_end4-tex_cr_clear
                                        @ -- End function
	.globl	tex_cr_put                      @ -- Begin function tex_cr_put
	.p2align	2
	.type	tex_cr_put,%function
tex_cr_put:                             @ @tex_cr_put
@ %bb.0:
	cmp	r2, #7
	cmnls	r1, #-1073741823
	bls	.LBB5_2
@ %bb.1:
	bx	lr
.LBB5_2:
	push	{r11, lr}
	uxth	r12, r1
	lsrs	lr, r12, #14
	bne	.LBB5_4
@ %bb.3:
	movw	lr, #49152
	movt	lr, #4095
	and	r1, lr, r1, lsr #2
	orr	r1, r1, r2, lsl #28
	bic	r2, r3, #255
	orr	r1, r1, r12
	movw	r3, #31153
	orr	r1, r1, #-2147483648
	str	r1, [r0]
	eor	r1, r1, r2
	movt	r3, #40503
	mul	r1, r1, r3
	orr	r1, r2, r1, lsr #24
	str	r1, [r0, #56]
.LBB5_4:
	pop	{r11, lr}
	bx	lr
.Lfunc_end5:
	.size	tex_cr_put, .Lfunc_end5-tex_cr_put
                                        @ -- End function
	.globl	tex_exif_fix                    @ -- Begin function tex_exif_fix
	.p2align	2
	.type	tex_exif_fix,%function
tex_exif_fix:                           @ @tex_exif_fix
@ %bb.0:
	push	{r4, r5, r6, lr}
	sub	sp, sp, #8
	mov	lr, r2
	ldr	r2, [r0]
	cmn	r2, #1
	bgt	.LBB6_4
@ %bb.1:
	ldr	r0, [r0, #56]
	movw	r5, #30000
	bic	r6, r0, #255
	sub	r1, r1, r6
	cmp	r1, r5
	bhi	.LBB6_4
@ %bb.2:
	eor	r1, r6, r2
	movw	r6, #31153
	movt	r6, #40503
	uxtb	r0, r0
	mul	r1, r1, r6
	lsr	r1, r1, #24
	cmp	r0, r1
	bne	.LBB6_4
@ %bb.3:
	ubfx	r0, r2, #14, #14
	cmp	r0, #8192
	movls	r1, r2
	bfcls	r1, #14, #18
	cmpls	r1, #8192
	bls	.LBB6_5
.LBB6_4:
	mov	r0, lr
	add	sp, sp, #8
	pop	{r4, r5, r6, pc}
.LBB6_5:
	ands	r6, r2, #1879048192
	beq	.LBB6_4
@ %bb.6:
	mov	r6, #14
	and	r2, r6, r2, lsr #27
	movw	r6, :lower16:(active_rect.AR-(.LPC6_0+8))
	movt	r6, :upper16:(active_rect.AR-(.LPC6_0+8))
.LPC6_0:
	add	r6, pc, r6
	ldrb	r2, [r6, r2]!
	ldrb	r6, [r6, #1]
	smulbb	r5, r0, r2
	smulbb	r4, r1, r6
	cmp	r4, r5
	bls	.LBB6_9
@ %bb.7:
	add	r2, r5, r6, lsl #3
	cmp	r2, r6, lsl #4
	lslhs	r6, r6, #4
	udivhs	r2, r2, r6
	lslhs	r12, r2, #4
	cmphs	r1, r12
	bls	.LBB6_4
@ %bb.8:
	sub	r4, r1, r12
	add	r5, sp, #4
	movw	r6, #8176
	mov	r2, r0
	b	.LBB6_11
.LBB6_9:
	add	r6, r4, r2, lsl #3
	cmp	r6, r2, lsl #4
	lslhs	r2, r2, #4
	udivhs	r2, r6, r2
	lslhs	r2, r2, #4
	cmphs	r0, r2
	bls	.LBB6_4
@ %bb.10:
	sub	r4, r0, r2
	mov	r5, sp
	movw	r6, #8190
	mov	r12, r1
.LBB6_11:
	orrs	r2, r12, r2, lsl #16
	and	r4, r6, r4, lsr #1
	str	r4, [r5]
	beq	.LBB6_4
@ %bb.12:
	cmp	r3, #0
	beq	.LBB6_14
@ %bb.13:
	cmp	lr, r0
	lsreq	lr, r2, #16
	b	.LBB6_4
.LBB6_14:
	cmp	lr, r1
	moveq	lr, r12
	b	.LBB6_4
.Lfunc_end6:
	.size	tex_exif_fix, .Lfunc_end6-tex_exif_fix
                                        @ -- End function
	.globl	tex_post                        @ -- Begin function tex_post
	.p2align	2
	.type	tex_post,%function
tex_post:                               @ @tex_post
@ %bb.0:
	ldr	r3, [r0]
	cmn	r3, #1
	ble	.LBB7_2
.LBB7_1:
	mov	r0, #0
	bx	lr
.LBB7_2:
	push	{r11, lr}
	ldr	r12, [r0, #56]
	bic	r0, r12, #255
	sub	lr, r1, r0
	movw	r1, #30000
	cmp	lr, r1
	pop	{r11, lr}
	bhi	.LBB7_1
@ %bb.3:
	movw	r1, #31153
	eor	r0, r0, r3
	movt	r1, #40503
	mul	r0, r0, r1
	uxtb	r1, r12
	lsr	r0, r0, #24
	cmp	r1, r0
	bne	.LBB7_1
@ %bb.4:
	mov	r1, r3
	ubfx	r12, r3, #14, #14
	bfc	r1, #14, #18
	ubfx	r3, r3, #28, #3
	mov	r0, r2
	mov	r2, r12
	b	tex_uncrop
.Lfunc_end7:
	.size	tex_post, .Lfunc_end7-tex_post
                                        @ -- End function
	.globl	tex_run                         @ -- Begin function tex_run
	.p2align	2
	.type	tex_run,%function
tex_run:                                @ @tex_run
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #196
	ldr	r1, [r0, #4]
	cmp	r1, #3
	ldrls	r1, [r0, #8]
	cmpls	r1, #3
	bls	.LBB8_4
.LBB8_1:
	mov	r1, #225
.LBB8_2:
	str	r1, [r0, #60]
.LBB8_3:
	mov	r0, r1
	add	sp, sp, #196
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB8_4:
	ldr	r1, [r0, #12]
	cmp	r1, #2
	ldrls	r5, [r0, #16]
	cmpls	r5, #7
	bhi	.LBB8_1
@ %bb.5:
	ldr	r1, [r0, #104]
	cmp	r1, #4
	bhs	.LBB8_1
@ %bb.6:
	ldr	r6, [r0]
	tst	r6, #3
	bne	.LBB8_1
@ %bb.7:
	str	r0, [sp, #56]                   @ 4-byte Spill
	mov	r0, r6
	mov	r1, #92
	bl	ram_ok
	mov	r1, r0
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB8_1
@ %bb.8:
	ldr	r4, [r6, #52]
	movw	r1, #2888
	mov	r0, r4
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB8_11
@ %bb.9:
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
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	beq	.LBB8_12
@ %bb.10:
	mov	r1, #227
	b	.LBB8_2
.LBB8_11:
	mov	r1, #226
	b	.LBB8_17
.LBB8_12:
	ldr	r4, [r6, #60]
	tst	r4, #3
	bne	.LBB8_15
@ %bb.13:
	mov	r0, r4
	mov	r1, #24
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB8_15
@ %bb.14:
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	ldr	r0, [r4]
	str	r0, [r1, #64]
	ldr	r0, [r4, #4]
	str	r0, [r1, #68]
	ldr	r0, [r4, #8]
	str	r0, [r1, #72]
	ldr	r0, [r4, #12]
	str	r0, [r1, #76]
	ldr	r0, [r4, #16]
	str	r0, [r1, #80]
	ldr	r0, [r4, #20]
	str	r0, [r1, #84]
.LBB8_15:
	str	r4, [sp, #20]                   @ 4-byte Spill
	mov	r1, #16
	ldr	r4, [r6, #56]
	ldr	r7, [r6, #76]
	mov	r0, r4
	bl	ram_ok
	cmp	r0, #0
	ldrbne	r0, [r4, #12]
	cmpne	r0, #0
	bne	.LBB8_18
.LBB8_16:
	mov	r1, #229
.LBB8_17:
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	b	.LBB8_2
.LBB8_18:
	mov	r0, r7
	mov	r1, #20
	bl	ram_ok
	cmp	r0, #0
	beq	.LBB8_16
@ %bb.19:
	ldrb	r0, [r7, #16]
	cmp	r0, #1
	bne	.LBB8_16
@ %bb.20:
	ldr	r4, [sp, #20]                   @ 4-byte Reload
	add	r1, sp, #100
	mov	r2, #640
	mov	r3, #480
	mov	r0, r4
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB8_59
@ %bb.21:
	ldr	r12, [sp, #56]                  @ 4-byte Reload
	add	r9, r6, #64
	movw	r6, #34079
	add	r11, sp, #72
	mov	r10, #0
	mov	r8, #1
	movt	r6, #20971
	b	.LBB8_24
.LBB8_22:                               @   in Loop: Header=BB8_24 Depth=1
	ldr	r12, [sp, #56]                  @ 4-byte Reload
.LBB8_23:                               @   in Loop: Header=BB8_24 Depth=1
	add	r10, r10, #1
	cmp	r10, #3
	beq	.LBB8_33
.LBB8_24:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB8_29 Depth 2
	ldr	r0, [r9, r10, lsl #2]
	cmp	r0, r4
	beq	.LBB8_23
@ %bb.25:                               @   in Loop: Header=BB8_24 Depth=1
	mov	r1, r11
	mov	r2, #320
	mov	r3, #160
	bl	desc_ok
	cmp	r0, #0
	beq	.LBB8_22
@ %bb.26:                               @   in Loop: Header=BB8_24 Depth=1
	ldr	r1, [sp, #108]
	ldr	r2, [sp, #112]
	ldr	r7, [sp, #84]
	ldr	r12, [sp, #56]                  @ 4-byte Reload
	mul	r0, r1, r2
	umull	r3, r0, r0, r6
	ldr	r3, [sp, #80]
	mul	r2, r2, r3
	mls	r1, r1, r7, r2
	cmp	r1, #0
	rsbmi	r1, r1, #0
	cmp	r1, r0, lsr #5
	bhi	.LBB8_23
@ %bb.27:                               @   in Loop: Header=BB8_24 Depth=1
	cmp	r8, #0
	beq	.LBB8_31
@ %bb.28:                               @   in Loop: Header=BB8_24 Depth=1
	add	r7, sp, #100
	mov	r6, #0
	str	r8, [sp, #44]                   @ 4-byte Spill
.LBB8_29:                               @   Parent Loop BB8_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r0, r11
	mov	r1, r7
	bl	img_overlap
	orr	r6, r0, r6
	add	r7, r7, #24
	subs	r8, r8, #1
	bne	.LBB8_29
@ %bb.30:                               @   in Loop: Header=BB8_24 Depth=1
	ldr	r12, [sp, #56]                  @ 4-byte Reload
	cmp	r6, #0
	ldr	r8, [sp, #44]                   @ 4-byte Reload
	bne	.LBB8_32
.LBB8_31:                               @   in Loop: Header=BB8_24 Depth=1
	add	r0, r8, r8, lsl #1
	add	r1, sp, #100
	add	r8, r8, #1
	add	lr, r1, r0, lsl #3
	mov	r1, r11
	ldm	r1, {r0, r2, r3, r4, r6, r7}
	stm	lr, {r0, r2, r3, r4, r6, r7}
	ldr	r4, [sp, #20]                   @ 4-byte Reload
.LBB8_32:                               @   in Loop: Header=BB8_24 Depth=1
	movw	r6, #34079
	movt	r6, #20971
	b	.LBB8_23
.LBB8_33:
	ldr	r0, [r12, #52]
	mov	r1, #0
	str	r1, [sp, #36]                   @ 4-byte Spill
	cmp	r0, #0
	str	r1, [sp, #40]                   @ 4-byte Spill
	beq	.LBB8_36
@ %bb.34:
	tst	r0, #3
	str	r1, [sp, #40]                   @ 4-byte Spill
	bne	.LBB8_36
@ %bb.35:
	mov	r1, #128000
	bl	ram_ok
	ldr	r12, [sp, #56]                  @ 4-byte Reload
	str	r0, [sp, #40]                   @ 4-byte Spill
.LBB8_36:
	ldr	r0, [sp, #108]
	ldr	r1, [sp, #112]
	str	r0, [sp, #16]                   @ 4-byte Spill
	ldr	r0, [r12, #96]
	str	r0, [sp, #28]                   @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB8_39
@ %bb.37:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	tst	r0, #3
	bne	.LBB8_39
@ %bb.38:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r4, r1
	mov	r1, #16
	bl	ram_ok
	mov	r1, r4
	str	r0, [sp, #36]                   @ 4-byte Spill
.LBB8_39:
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	add	r3, sp, #72
	orr	r0, r2, r1, lsl #16
	str	r0, [sp, #12]                   @ 4-byte Spill
	add	r0, sp, #60
	str	r0, [sp, #8]
	add	r0, sp, #64
	str	r0, [sp, #4]
	add	r0, sp, #68
	str	r0, [sp]
	mov	r0, r2
	mov	r2, r5
	bl	crop_rect
	ldr	r10, [sp, #56]                  @ 4-byte Reload
	cmp	r8, #0
	str	r0, [sp, #32]                   @ 4-byte Spill
	beq	.LBB8_55
@ %bb.40:
	ldr	r1, [r10, #40]
	mov	r3, #1000
	ldr	r0, [r10, #44]
	movw	r12, #15469
	ldr	r7, [r10, #20]
	movt	r12, #11291
	mla	r0, r1, r3, r0
	movw	r1, #17767
	movt	r1, #291
	ldr	r6, [r10, #24]
	movw	r3, #11577
	ldr	r5, [r10, #28]
	movt	r3, #10618
	ldr	r4, [r10, #32]
	add	r0, r0, r1
	movw	r1, #4185
	mul	r1, r7, r1
	movw	r7, #44640
	eor	r0, r0, r0, lsr #15
	mul	r7, r6, r7
	str	r8, [sp, #44]                   @ 4-byte Spill
	mul	r0, r0, r12
	add	r1, r7, r1, lsl #7
	mov	r7, #1440
	mla	r1, r5, r7, r1
	rsb	r7, r4, r4, lsl #4
	mov	r5, #0
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r3
	add	r1, r1, r7, lsl #2
	ldr	r7, [r10, #36]
	add	r1, r1, r7
	eor	r1, r1, r1, lsr #15
	mul	r1, r1, r12
	eor	r1, r1, r1, lsr #12
	mul	r1, r1, r3
	eor	r3, r0, r1
	eor	r1, r1, r3, lsr #15
	eor	r0, r1, r0
	str	r0, [sp, #24]                   @ 4-byte Spill
	b	.LBB8_42
.LBB8_41:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	clz	r1, r5
	str	r0, [sp]
	mov	r2, r9
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	lsr	r1, r1, #5
	ldr	r10, [sp, #56]                  @ 4-byte Reload
	cmp	r0, #0
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	movwne	r0, #1
	and	r0, r1, r0
	str	r0, [sp, #4]
	mov	r0, r7
	mov	r1, r10
	bl	process
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	ldr	r1, [sp, #48]                   @ 4-byte Reload
	ldr	r2, [r10, #56]
	blx	r2
	ldr	r2, [r10, #56]
	mov	r0, r6
	mov	r1, r8
	blx	r2
	ldr	r8, [sp, #44]                   @ 4-byte Reload
	add	r5, r5, #1
	cmp	r5, r8
	beq	.LBB8_55
.LBB8_42:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB8_44 Depth 2
                                        @     Child Loop BB8_47 Depth 2
	add	r0, r5, r5, lsl #1
	add	r1, sp, #100
	ldr	r11, [sp, #36]                  @ 4-byte Reload
	mov	r9, #256
	add	r7, r1, r0, lsl #3
	cmp	r5, #0
	ldr	r6, [r7, #8]
	beq	.LBB8_49
@ %bb.43:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	lsl	r0, r6, #16
	mov	r3, #1073741824
	udiv	r0, r0, r1
.LBB8_44:                               @   Parent Loop BB8_42 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	lsr	r3, r3, #2
	cmp	r1, r0
	bhi	.LBB8_44
@ %bb.45:                               @   in Loop: Header=BB8_42 Depth=1
	mov	r11, #0
	mov	r9, #0
	cmp	r1, #0
	beq	.LBB8_48
@ %bb.46:                               @   in Loop: Header=BB8_42 Depth=1
	mov	r3, #0
.LBB8_47:                               @   Parent Loop BB8_42 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r3, r1
	add	r9, r1, r3, lsr #1
	cmp	r0, r2
	lsrlo	r9, r3, #1
	subhs	r0, r0, r2
	lsrs	r1, r1, #2
	mov	r3, r9
	bne	.LBB8_47
.LBB8_48:                               @   in Loop: Header=BB8_42 Depth=1
	cmp	r9, #64
	mov	r0, #256
	movls	r9, #64
	cmp	r9, #256
	movhs	r9, r0
.LBB8_49:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r4, [r7, #12]
	ldr	r8, [r7, #16]
	sub	r1, r4, #1
	ldr	r0, [r7]
	ldr	r2, [r10, #56]
	mla	r1, r1, r8, r6
	str	r0, [sp, #52]                   @ 4-byte Spill
	str	r1, [sp, #48]                   @ 4-byte Spill
	blx	r2
	ldr	r0, [r7, #20]
	mvn	r1, #0
	ldr	r2, [r7, #4]
	subs	r0, r0, #1
	movwne	r0, #1
	add	r0, r1, r4, lsr r0
	mla	r8, r0, r8, r6
	mov	r6, r2
	ldr	r2, [r10, #56]
	mov	r0, r6
	mov	r1, r8
	blx	r2
	cmp	r11, #0
	beq	.LBB8_41
@ %bb.50:                               @   in Loop: Header=BB8_42 Depth=1
	mov	r0, r7
	bl	fp
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	ldr	r1, [r1, #4]
	cmp	r1, r2
	bne	.LBB8_41
@ %bb.51:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r1, [r1, #8]
	cmp	r1, r0
	bne	.LBB8_41
@ %bb.52:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r2, [sp, #56]                   @ 4-byte Reload
	ldr	r1, [r1, #12]
	ldr	r2, [r2, #92]
	sub	r2, r2, r1
	lsr	r2, r2, #4
	cmp	r2, #124
	bhi	.LBB8_41
@ %bb.53:                               @   in Loop: Header=BB8_42 Depth=1
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	ldr	r2, [r2]
	eor	r2, r3, r2
	eor	r0, r2, r0
	eor	r0, r0, r1
	movw	r1, #58889
	movt	r1, #16727
	cmp	r0, r1
	bne	.LBB8_41
@ %bb.54:
	mov	r1, #230
	ldr	r10, [sp, #56]                  @ 4-byte Reload
	b	.LBB8_62
.LBB8_55:
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB8_57
@ %bb.56:
	add	r0, sp, #100
	bl	fp
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	ldr	r10, [sp, #56]                  @ 4-byte Reload
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	str	r0, [r3, #8]
	str	r2, [r3, #4]
	ldr	r1, [r10, #92]
	str	r1, [r3, #12]
	eor	r0, r0, r1
	movw	r1, #58889
	eor	r0, r0, r2
	movt	r1, #16727
	eor	r0, r0, r1
	str	r0, [r3]
.LBB8_57:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB8_60
@ %bb.58:
	ldr	r0, [sp, #68]
	ldr	r3, [sp, #116]
	ldr	r1, [sp, #100]
	ldr	r6, [sp, #72]
	mla	r1, r3, r0, r1
	ldr	r5, [sp, #20]                   @ 4-byte Reload
	ldr	r2, [sp, #104]
	ldr	r7, [sp, #120]
	add	r1, r1, r6
	str	r1, [r5, #4]
	add	r1, r6, r2
	subs	r2, r7, #1
	movwne	r2, #1
	lsr	r0, r0, r2
	mla	r0, r0, r3, r1
	ldr	r1, [sp, #60]
	str	r0, [r5, #8]
	ldr	r0, [sp, #64]
	strh	r0, [r5, #16]
	orr	r0, r0, r1, lsl #16
	strh	r1, [r5, #18]
	str	r0, [r10, #108]
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	str	r0, [r10, #112]
	mov	r0, #65536
	b	.LBB8_61
.LBB8_59:
	mov	r1, #228
	b	.LBB8_17
.LBB8_60:
	mov	r0, #0
.LBB8_61:
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	orr	r0, r0, r8, lsl #8
	orr	r0, r0, r1
	orr	r1, r0, #160
.LBB8_62:
	str	r1, [r10, #60]
	b	.LBB8_3
.Lfunc_end8:
	.size	tex_run, .Lfunc_end8-tex_run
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
	blo	.LBB9_9
@ %bb.1:
	ands	r7, r12, #3
	bne	.LBB9_9
@ %bb.2:
	add	r7, r12, #23
	lsr	r6, r12, #20
	cmp	r6, r7, lsr #20
	bhi	.LBB9_7
@ %bb.3:
	lsr	r5, r7, #20
	movw	r7, #16384
	movt	r7, #21248
	movw	lr, #32771
	orr	r7, r7, r6, lsl #2
	sub	r6, r5, r6
	add	r6, r6, #1
.LBB9_4:                                @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r7]
	and	r5, r4, lr
	cmp	r5, #2
	bne	.LBB9_9
@ %bb.5:                                @   in Loop: Header=BB9_4 Depth=1
	ands	r4, r4, #3072
	beq	.LBB9_9
@ %bb.6:                                @   in Loop: Header=BB9_4 Depth=1
	add	r7, r7, #4
	subs	r6, r6, #1
	bne	.LBB9_4
.LBB9_7:
	ldrb	r6, [r12]
	sub	r7, r6, #3
	cmn	r7, #2
	blo	.LBB9_9
@ %bb.8:
	ldrh	r7, [r12, #16]
	cmp	r2, r7
	ldrhls	r4, [r12, #18]
	cmpls	r3, r4
	bls	.LBB9_10
.LBB9_9:
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.LBB9_10:
	cmp	r7, #8192
	cmpls	r4, #8192
	bhi	.LBB9_9
@ %bb.11:
	orr	r2, r4, r7
	tst	r2, #1
	bne	.LBB9_9
@ %bb.12:
	ldrh	r5, [r12, #20]
	cmp	r5, r7
	blo	.LBB9_9
@ %bb.13:
	cmp	r5, #8192
	bhi	.LBB9_9
@ %bb.14:
	ands	r2, r5, #1
	bne	.LBB9_9
@ %bb.15:
	ldr	r9, [r12, #8]
	ldr	r10, [r12, #4]
	orr	r2, r9, r10
	tst	r2, #1
	bne	.LBB9_9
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
	beq	.LBB9_19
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
	beq	.LBB9_9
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
.LBB9_19:
	mov	r0, #0
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lfunc_end9:
	.size	desc_ok, .Lfunc_end9-desc_ok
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
	bhi	.LBB10_4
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
	bhi	.LBB10_4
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
	bhi	.LBB10_4
@ %bb.3:
	cmp	r2, r6
	mov	r2, #0
	movwhi	r2, #1
	mov	r0, #0
	cmp	r1, r7
	movwhi	r0, #1
	and	r0, r0, r2
.LBB10_4:
	add	sp, sp, #8
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end10:
	.size	img_overlap, .Lfunc_end10-img_overlap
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
.LBB11_1:                               @ =>This Inner Loop Header: Depth=1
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
	bne	.LBB11_1
@ %bb.2:
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end11:
	.size	fp, .Lfunc_end11-fp
                                        @ -- End function
	.p2align	2                               @ -- Begin function process
	.type	process,%function
process:                                @ @process
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #788
	mov	r7, #0
	str	r0, [sp, #308]                  @ 4-byte Spill
	str	r7, [sp, #732]
	str	r7, [sp, #728]
	ldr	r7, [r0, #8]
	ldr	lr, [r0, #12]
	ldr	r0, [r1, #16]
	ldr	r6, [sp, #828]
	sub	r5, r0, #8
	str	r1, [sp, #116]                  @ 4-byte Spill
	cmp	r6, #0
	str	r2, [sp, #364]                  @ 4-byte Spill
	str	r3, [sp, #360]                  @ 4-byte Spill
	beq	.LBB12_7
@ %bb.1:
	cmp	r7, #8192
	cmpls	lr, #8192
	bhi	.LBB12_8
@ %bb.2:
	cmn	r5, #7
	blo	.LBB12_8
@ %bb.3:
	movw	r1, :lower16:(active_rect.AR-(.LPC12_0+8))
	movt	r1, :upper16:(active_rect.AR-(.LPC12_0+8))
.LPC12_0:
	add	r1, pc, r1
	ldrb	r0, [r1, r0, lsl #1]!
	ldrb	r1, [r1, #1]
	mul	r6, lr, r0
	mul	r5, r7, r1
	cmp	r5, r6
	bls	.LBB12_16
@ %bb.4:
	add	r0, r6, r1, lsl #3
	cmp	r0, r1, lsl #4
	blo	.LBB12_20
@ %bb.5:
	lsl	r1, r1, #4
	udiv	r0, r0, r1
	lsl	r5, r0, #4
	cmp	r7, r5
	bls	.LBB12_20
@ %bb.6:
	sub	r0, r7, r5
	add	r1, sp, #732
	movw	r6, #8176
	b	.LBB12_13
.LBB12_7:
	cmn	r5, #7
	bhs	.LBB12_10
.LBB12_8:
	mov	r4, lr
	cmp	r0, #0
	bne	.LBB12_21
@ %bb.9:
	str	r7, [sp, #236]                  @ 4-byte Spill
	b	.LBB12_114
.LBB12_10:
	movw	r6, :lower16:(active_rect.AR-(.LPC12_1+8))
	movt	r6, :upper16:(active_rect.AR-(.LPC12_1+8))
.LPC12_1:
	add	r6, pc, r6
	ldrb	r0, [r6, r0, lsl #1]!
	ldrb	r6, [r6, #1]
	mul	r1, lr, r0
	mul	r5, r7, r6
	cmp	r5, r1
	bls	.LBB12_14
@ %bb.11:
	add	r0, r6, r1, lsl #1
	lsl	r1, r6, #1
	udiv	r0, r0, r1
	bic	r5, r0, #1
	cmp	r7, r5
	bls	.LBB12_20
@ %bb.12:
	sub	r0, r7, r5
	add	r1, sp, #732
	mvn	r6, #-2147483647
.LBB12_13:
	mov	r4, lr
	mov	r7, r5
	b	.LBB12_19
.LBB12_14:
	add	r1, r0, r5, lsl #1
	lsl	r0, r0, #1
	udiv	r0, r1, r0
	bic	r4, r0, #1
	cmp	lr, r4
	bls	.LBB12_20
@ %bb.15:
	sub	r0, lr, r4
	add	r1, sp, #728
	mvn	r6, #-2147483647
	b	.LBB12_19
.LBB12_16:
	add	r1, r5, r0, lsl #3
	cmp	r1, r0, lsl #4
	blo	.LBB12_20
@ %bb.17:
	lsl	r0, r0, #4
	udiv	r0, r1, r0
	lsl	r4, r0, #4
	cmp	lr, r4
	bls	.LBB12_20
@ %bb.18:
	sub	r0, lr, r4
	add	r1, sp, #728
	movw	r6, #8190
.LBB12_19:
	and	r0, r6, r0, lsr #1
	str	r0, [r1]
	b	.LBB12_21
.LBB12_20:
	mov	r4, lr
.LBB12_21:
	ldr	r11, [sp, #728]
	cmp	lr, #0
	ldr	r9, [sp, #732]
	str	r7, [sp, #236]                  @ 4-byte Spill
	str	r4, [sp, #440]                  @ 4-byte Spill
	beq	.LBB12_67
@ %bb.22:
	sub	r0, r9, #4
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	str	r0, [sp, #456]                  @ 4-byte Spill
	sub	r0, r9, #3
	add	r10, r9, r7
	add	r8, r11, r4
	sub	lr, r9, #2
	sub	r1, r9, #1
	str	r0, [sp, #460]                  @ 4-byte Spill
	mov	r0, #0
	mov	r6, #0
	b	.LBB12_24
.LBB12_23:                              @   in Loop: Header=BB12_24 Depth=1
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	add	r6, r6, #1
	ldr	r2, [r3, #12]
	cmp	r6, r2
	bhs	.LBB12_68
.LBB12_24:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_42 Depth 2
                                        @     Child Loop BB12_44 Depth 2
                                        @     Child Loop BB12_46 Depth 2
                                        @     Child Loop BB12_29 Depth 2
                                        @     Child Loop BB12_31 Depth 2
                                        @     Child Loop BB12_33 Depth 2
                                        @     Child Loop BB12_57 Depth 2
                                        @     Child Loop BB12_59 Depth 2
                                        @     Child Loop BB12_61 Depth 2
	ldr	r2, [r3]
	cmp	r6, r11
	ldr	r3, [r3, #16]
	mla	r3, r3, r6, r2
	blo	.LBB12_36
@ %bb.25:                               @   in Loop: Header=BB12_24 Depth=1
	cmp	r6, r8
	bhs	.LBB12_36
@ %bb.26:                               @   in Loop: Header=BB12_24 Depth=1
	cmp	r9, #0
	andsne	r2, r3, #3
	bne	.LBB12_47
@ %bb.27:                               @   in Loop: Header=BB12_24 Depth=1
	mov	r2, r9
	mov	r5, r3
.LBB12_28:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r2, #16
	blo	.LBB12_30
.LBB12_29:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #16
	str	r0, [r5, #12]
	str	r0, [r5, #8]
	cmp	r2, #15
	str	r0, [r5, #4]
	str	r0, [r5], #16
	bhi	.LBB12_29
.LBB12_30:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r2, #4
	blo	.LBB12_32
.LBB12_31:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #4
	str	r0, [r5], #4
	cmp	r2, #3
	bhi	.LBB12_31
.LBB12_32:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r2, #0
	beq	.LBB12_34
.LBB12_33:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r0, [r5], #1
	subs	r2, r2, #1
	bne	.LBB12_33
.LBB12_34:                              @   in Loop: Header=BB12_24 Depth=1
	ldr	r2, [sp, #308]                  @ 4-byte Reload
	ldr	r2, [r2, #8]
	sub	r5, r2, r10
	add	r2, r3, r9
	ldr	r3, [sp, #236]                  @ 4-byte Reload
	add	r2, r2, r3
	tst	r2, #3
	cmpne	r5, #0
	bne	.LBB12_53
@ %bb.35:                               @   in Loop: Header=BB12_24 Depth=1
	mov	r4, r5
	mov	r3, r2
	cmp	r4, #16
	bhs	.LBB12_57
	b	.LBB12_58
.LBB12_36:                              @   in Loop: Header=BB12_24 Depth=1
	ldr	r2, [sp, #308]                  @ 4-byte Reload
	tst	r3, #3
	ldr	r2, [r2, #8]
	cmpne	r2, #0
	bne	.LBB12_38
@ %bb.37:                               @   in Loop: Header=BB12_24 Depth=1
	mov	r4, r2
	mov	r5, r3
	cmp	r4, #16
	bhs	.LBB12_42
	b	.LBB12_43
.LBB12_38:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r5, r3
	subs	r4, r2, #1
	strb	r0, [r5], #1
	beq	.LBB12_41
@ %bb.39:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r12, r5, #3
	strbne	r0, [r3, #1]
	addne	r5, r3, #2
	subsne	r4, r2, #2
	beq	.LBB12_41
@ %bb.40:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r7, r5, #3
	strbne	r0, [r3, #2]
	addne	r5, r3, #3
	subsne	r4, r2, #3
	bne	.LBB12_64
.LBB12_41:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #16
	blo	.LBB12_43
.LBB12_42:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #16
	str	r0, [r5, #12]
	str	r0, [r5, #8]
	cmp	r4, #15
	str	r0, [r5, #4]
	str	r0, [r5], #16
	bhi	.LBB12_42
.LBB12_43:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #4
	blo	.LBB12_45
.LBB12_44:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #4
	str	r0, [r5], #4
	cmp	r4, #3
	bhi	.LBB12_44
.LBB12_45:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #0
	beq	.LBB12_23
.LBB12_46:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r0, [r5], #1
	subs	r4, r4, #1
	bne	.LBB12_46
	b	.LBB12_23
.LBB12_47:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r5, r3
	cmp	r1, #0
	strb	r0, [r5], #1
	beq	.LBB12_62
@ %bb.48:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r2, r5, #3
	mov	r2, r1
	beq	.LBB12_28
@ %bb.49:                               @   in Loop: Header=BB12_24 Depth=1
	add	r5, r3, #2
	cmp	lr, #0
	strb	r0, [r3, #1]
	beq	.LBB12_63
@ %bb.50:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r2, r5, #3
	mov	r2, lr
	beq	.LBB12_28
@ %bb.51:                               @   in Loop: Header=BB12_24 Depth=1
	ldr	r7, [sp, #460]                  @ 4-byte Reload
	add	r5, r3, #3
	strb	r0, [r3, #2]
	cmp	r7, #0
	beq	.LBB12_66
@ %bb.52:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r2, r5, #3
	mov	r2, r7
	addne	r5, r3, #4
	ldrne	r2, [sp, #456]                  @ 4-byte Reload
	strbne	r0, [r3, #3]
	b	.LBB12_28
.LBB12_53:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r3, r2
	subs	r4, r5, #1
	strb	r0, [r3], #1
	beq	.LBB12_56
@ %bb.54:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r7, r3, #3
	strbne	r0, [r2, #1]
	addne	r3, r2, #2
	subsne	r4, r5, #2
	beq	.LBB12_56
@ %bb.55:                               @   in Loop: Header=BB12_24 Depth=1
	ands	r7, r3, #3
	strbne	r0, [r2, #2]
	addne	r3, r2, #3
	subsne	r4, r5, #3
	bne	.LBB12_65
.LBB12_56:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #16
	blo	.LBB12_58
.LBB12_57:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #16
	str	r0, [r3, #12]
	str	r0, [r3, #8]
	cmp	r4, #15
	str	r0, [r3, #4]
	str	r0, [r3], #16
	bhi	.LBB12_57
.LBB12_58:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #4
	blo	.LBB12_60
.LBB12_59:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r4, #4
	str	r0, [r3], #4
	cmp	r4, #3
	bhi	.LBB12_59
.LBB12_60:                              @   in Loop: Header=BB12_24 Depth=1
	cmp	r4, #0
	beq	.LBB12_23
.LBB12_61:                              @   Parent Loop BB12_24 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r0, [r3], #1
	subs	r4, r4, #1
	bne	.LBB12_61
	b	.LBB12_23
.LBB12_62:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r2, r1
	b	.LBB12_28
.LBB12_63:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r2, lr
	b	.LBB12_28
.LBB12_64:                              @   in Loop: Header=BB12_24 Depth=1
	ands	r7, r5, #3
	subne	r4, r2, #4
	addne	r5, r3, #4
	strbne	r0, [r3, #3]
	cmp	r4, #16
	bhs	.LBB12_42
	b	.LBB12_43
.LBB12_65:                              @   in Loop: Header=BB12_24 Depth=1
	ands	r7, r3, #3
	subne	r4, r5, #4
	addne	r3, r2, #4
	strbne	r0, [r2, #3]
	cmp	r4, #16
	bhs	.LBB12_57
	b	.LBB12_58
.LBB12_66:                              @   in Loop: Header=BB12_24 Depth=1
	mov	r2, r7
	b	.LBB12_28
.LBB12_67:
	ldr	r3, [sp, #308]                  @ 4-byte Reload
	mov	r2, #0
.LBB12_68:
	ldr	r0, [r3, #20]
	subs	r0, r0, #1
	movwne	r0, #1
	lsrs	r0, r2, r0
	str	r0, [sp, #460]                  @ 4-byte Spill
	beq	.LBB12_113
@ %bb.69:
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	sub	r6, r9, #1
	movw	r5, #32896
	sub	lr, r9, #3
	add	r0, r9, r0
	str	r0, [sp, #444]                  @ 4-byte Spill
	ldr	r0, [sp, #440]                  @ 4-byte Reload
	sub	r4, r9, #2
	mov	r8, #0
	movt	r5, #32896
	add	r0, r11, r0
	mov	r7, #128
	mov	r10, r6
	str	r0, [sp, #448]                  @ 4-byte Spill
	sub	r0, r9, #4
	str	r0, [sp, #436]                  @ 4-byte Spill
	str	lr, [sp, #456]                  @ 4-byte Spill
	str	r4, [sp, #452]                  @ 4-byte Spill
	b	.LBB12_71
.LBB12_70:                              @   in Loop: Header=BB12_71 Depth=1
	ldr	lr, [sp, #456]                  @ 4-byte Reload
	add	r8, r8, #1
	ldr	r4, [sp, #452]                  @ 4-byte Reload
	mov	r6, r10
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	cmp	r8, r0
	beq	.LBB12_113
.LBB12_71:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_77 Depth 2
                                        @     Child Loop BB12_79 Depth 2
                                        @     Child Loop BB12_81 Depth 2
                                        @     Child Loop BB12_103 Depth 2
                                        @     Child Loop BB12_105 Depth 2
                                        @     Child Loop BB12_107 Depth 2
                                        @     Child Loop BB12_88 Depth 2
                                        @     Child Loop BB12_90 Depth 2
                                        @     Child Loop BB12_92 Depth 2
	ldr	r1, [sp, #308]                  @ 4-byte Reload
	ldr	r2, [r1, #16]
	ldr	r3, [r1, #20]
	ldr	r0, [r1, #4]
	mla	r12, r2, r8, r0
	subs	r0, r3, #1
	movwne	r0, #1
	cmp	r11, r8, lsl r0
	ldrls	r1, [sp, #448]                  @ 4-byte Reload
	lslls	r0, r8, r0
	cmpls	r0, r1
	blo	.LBB12_74
@ %bb.72:                               @   in Loop: Header=BB12_71 Depth=1
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	tst	r12, #3
	ldr	r2, [r0, #8]
	cmpne	r2, #0
	bne	.LBB12_84
@ %bb.73:                               @   in Loop: Header=BB12_71 Depth=1
	mov	lr, r2
	mov	r0, r12
	cmp	lr, #16
	bhs	.LBB12_88
	b	.LBB12_89
.LBB12_74:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	r9, #0
	andsne	r0, r12, #3
	bne	.LBB12_93
@ %bb.75:                               @   in Loop: Header=BB12_71 Depth=1
	mov	r2, r9
	mov	r0, r12
.LBB12_76:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	r2, #16
	blo	.LBB12_78
.LBB12_77:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #16
	str	r5, [r0, #12]
	str	r5, [r0, #8]
	cmp	r2, #15
	str	r5, [r0, #4]
	str	r5, [r0], #16
	bhi	.LBB12_77
.LBB12_78:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	r2, #4
	blo	.LBB12_80
.LBB12_79:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r2, r2, #4
	str	r5, [r0], #4
	cmp	r2, #3
	bhi	.LBB12_79
.LBB12_80:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	r2, #0
	beq	.LBB12_82
.LBB12_81:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r0], #1
	subs	r2, r2, #1
	bne	.LBB12_81
.LBB12_82:                              @   in Loop: Header=BB12_71 Depth=1
	ldr	r0, [sp, #308]                  @ 4-byte Reload
	ldr	r1, [sp, #444]                  @ 4-byte Reload
	ldr	r0, [r0, #8]
	sub	r3, r0, r1
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	add	r0, r12, r9
	add	r2, r0, r1
	tst	r2, #3
	cmpne	r3, #0
	bne	.LBB12_99
@ %bb.83:                               @   in Loop: Header=BB12_71 Depth=1
	mov	r6, r3
	mov	r0, r2
	cmp	r6, #16
	bhs	.LBB12_103
	b	.LBB12_104
.LBB12_84:                              @   in Loop: Header=BB12_71 Depth=1
	mov	r0, r12
	subs	lr, r2, #1
	strb	r7, [r0], #1
	beq	.LBB12_87
@ %bb.85:                               @   in Loop: Header=BB12_71 Depth=1
	ands	r3, r0, #3
	strbne	r7, [r12, #1]
	addne	r0, r12, #2
	subsne	lr, r2, #2
	beq	.LBB12_87
@ %bb.86:                               @   in Loop: Header=BB12_71 Depth=1
	ands	r3, r0, #3
	strbne	r7, [r12, #2]
	addne	r0, r12, #3
	subsne	lr, r2, #3
	bne	.LBB12_110
.LBB12_87:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	lr, #16
	blo	.LBB12_89
.LBB12_88:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	lr, lr, #16
	str	r5, [r0, #12]
	str	r5, [r0, #8]
	cmp	lr, #15
	str	r5, [r0, #4]
	str	r5, [r0], #16
	bhi	.LBB12_88
.LBB12_89:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	lr, #4
	blo	.LBB12_91
.LBB12_90:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	lr, lr, #4
	str	r5, [r0], #4
	cmp	lr, #3
	bhi	.LBB12_90
.LBB12_91:                              @   in Loop: Header=BB12_71 Depth=1
	cmp	lr, #0
	beq	.LBB12_70
.LBB12_92:                              @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r0], #1
	subs	lr, lr, #1
	bne	.LBB12_92
	b	.LBB12_70
.LBB12_93:                              @   in Loop: Header=BB12_71 Depth=1
	mov	r0, r12
	cmp	r6, #0
	strb	r7, [r0], #1
	beq	.LBB12_108
@ %bb.94:                               @   in Loop: Header=BB12_71 Depth=1
	ands	r2, r0, #3
	mov	r2, r6
	beq	.LBB12_76
@ %bb.95:                               @   in Loop: Header=BB12_71 Depth=1
	add	r0, r12, #2
	cmp	r4, #0
	strb	r7, [r12, #1]
	beq	.LBB12_109
@ %bb.96:                               @   in Loop: Header=BB12_71 Depth=1
	ands	r2, r0, #3
	mov	r2, r4
	beq	.LBB12_76
@ %bb.97:                               @   in Loop: Header=BB12_71 Depth=1
	add	r0, r12, #3
	cmp	lr, #0
	strb	r7, [r12, #2]
	beq	.LBB12_112
@ %bb.98:                               @   in Loop: Header=BB12_71 Depth=1
	ands	r2, r0, #3
	mov	r2, lr
	addne	r0, r12, #4
	ldrne	r2, [sp, #436]                  @ 4-byte Reload
	strbne	r7, [r12, #3]
	b	.LBB12_76
.LBB12_99:                              @   in Loop: Header=BB12_71 Depth=1
	mov	r0, r2
	subs	r6, r3, #1
	strb	r7, [r0], #1
	beq	.LBB12_102
@ %bb.100:                              @   in Loop: Header=BB12_71 Depth=1
	ands	r1, r0, #3
	strbne	r7, [r2, #1]
	addne	r0, r2, #2
	subsne	r6, r3, #2
	beq	.LBB12_102
@ %bb.101:                              @   in Loop: Header=BB12_71 Depth=1
	ands	r1, r0, #3
	strbne	r7, [r2, #2]
	addne	r0, r2, #3
	subsne	r6, r3, #3
	bne	.LBB12_111
.LBB12_102:                             @   in Loop: Header=BB12_71 Depth=1
	cmp	r6, #16
	blo	.LBB12_104
.LBB12_103:                             @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r6, r6, #16
	str	r5, [r0, #12]
	str	r5, [r0, #8]
	cmp	r6, #15
	str	r5, [r0, #4]
	str	r5, [r0], #16
	bhi	.LBB12_103
.LBB12_104:                             @   in Loop: Header=BB12_71 Depth=1
	cmp	r6, #4
	blo	.LBB12_106
.LBB12_105:                             @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r6, r6, #4
	str	r5, [r0], #4
	cmp	r6, #3
	bhi	.LBB12_105
.LBB12_106:                             @   in Loop: Header=BB12_71 Depth=1
	cmp	r6, #0
	beq	.LBB12_70
.LBB12_107:                             @   Parent Loop BB12_71 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strb	r7, [r0], #1
	subs	r6, r6, #1
	bne	.LBB12_107
	b	.LBB12_70
.LBB12_108:                             @   in Loop: Header=BB12_71 Depth=1
	mov	r2, r6
	b	.LBB12_76
.LBB12_109:                             @   in Loop: Header=BB12_71 Depth=1
	mov	r2, r4
	b	.LBB12_76
.LBB12_110:                             @   in Loop: Header=BB12_71 Depth=1
	ands	r3, r0, #3
	subne	lr, r2, #4
	addne	r0, r12, #4
	strbne	r7, [r12, #3]
	cmp	lr, #16
	bhs	.LBB12_88
	b	.LBB12_89
.LBB12_111:                             @   in Loop: Header=BB12_71 Depth=1
	ands	r1, r0, #3
	subne	r6, r3, #4
	addne	r0, r2, #4
	strbne	r7, [r2, #3]
	cmp	r6, #16
	bhs	.LBB12_103
	b	.LBB12_104
.LBB12_112:                             @   in Loop: Header=BB12_71 Depth=1
	mov	r2, lr
	b	.LBB12_76
.LBB12_113:
	ldr	lr, [sp, #440]                  @ 4-byte Reload
	ldr	r1, [sp, #116]                  @ 4-byte Reload
.LBB12_114:
	ldr	r12, [r1, #100]
	ldr	r0, [sp, #824]
	cmp	r12, #10
	str	lr, [sp, #196]                  @ 4-byte Spill
	bne	.LBB12_117
@ %bb.115:
	cmp	r0, #0
	bne	.LBB12_119
@ %bb.116:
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
	b	.LBB12_190
.LBB12_117:
	cmp	r0, #0
	beq	.LBB12_178
@ %bb.118:
	cmp	r12, #36
	bne	.LBB12_178
.LBB12_119:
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
	b	.LBB12_121
.LBB12_120:                             @   in Loop: Header=BB12_121 Depth=1
	add	r11, r11, #1
	sub	r5, r5, #1
	add	r4, r4, #1
	add	r9, r9, #1
	add	r0, r0, #2
	add	r10, r10, #2
	cmp	r11, #65
	beq	.LBB12_178
.LBB12_121:                             @ =>This Inner Loop Header: Depth=1
	add	r7, r2, r11
	udiv	r8, r7, r11
	cmp	r8, #2048
	bhi	.LBB12_120
@ %bb.122:                              @   in Loop: Header=BB12_121 Depth=1
	add	r6, r3, r11
	str	r6, [sp, #432]                  @ 4-byte Spill
	udiv	r6, r6, r11
	cmp	r6, #1024
	bhi	.LBB12_120
@ %bb.123:                              @   in Loop: Header=BB12_121 Depth=1
	mul	r7, r8, r6
	cmp	r7, #94208
	bhi	.LBB12_120
@ %bb.124:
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
.LBB12_125:                             @ =>This Inner Loop Header: Depth=1
	mul	r0, r5, r7
	subs	r0, r0, r2
	mlsls	r0, r5, r7, r2
	add	r5, r5, #256
	cmp	r0, r3
	sublo	r1, r7, #1
	add	r7, r7, #1
	movlo	r3, r0
	cmp	r7, #66
	bne	.LBB12_125
@ %bb.126:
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
.LBB12_127:                             @ =>This Inner Loop Header: Depth=1
	udiv	r2, r0, r3
	add	r0, r0, #256
	strb	r2, [r5, r1]
	add	r1, r1, #1
	cmp	r10, r1
	bne	.LBB12_127
@ %bb.128:
	ldr	lr, [sp, #196]                  @ 4-byte Reload
	ldr	r2, [sp, #416]                  @ 4-byte Reload
	cmp	lr, #0
	str	r3, [sp, #424]                  @ 4-byte Spill
	str	r5, [sp, #400]                  @ 4-byte Spill
	beq	.LBB12_178
@ %bb.129:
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
	b	.LBB12_131
.LBB12_130:                             @   in Loop: Header=BB12_131 Depth=1
	ldr	r0, [sp, #436]                  @ 4-byte Reload
	add	r8, r8, #1
	ldr	lr, [sp, #196]                  @ 4-byte Reload
	ldr	r2, [sp, #416]                  @ 4-byte Reload
	add	r0, r0, #1
	cmp	r0, lr
	beq	.LBB12_178
.LBB12_131:                             @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_135 Depth 2
                                        @     Child Loop BB12_144 Depth 2
                                        @     Child Loop BB12_155 Depth 2
                                        @       Child Loop BB12_160 Depth 3
                                        @     Child Loop BB12_173 Depth 2
	str	r0, [sp, #436]                  @ 4-byte Spill
	rsb	r0, r11, r0, lsl #1
	mov	r5, #0
	mov	r1, #0
	cmn	r0, #-2147483646
	bhi	.LBB12_133
@ %bb.132:                              @   in Loop: Header=BB12_131 Depth=1
	ldr	r3, [sp, #424]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r3
	mls	r0, r1, r3, r0
	ldr	r3, [sp, #400]                  @ 4-byte Reload
	ldrb	r5, [r3, r0]
.LBB12_133:                             @   in Loop: Header=BB12_131 Depth=1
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
	bhi	.LBB12_130
@ %bb.134:                              @   in Loop: Header=BB12_131 Depth=1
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
.LBB12_135:                             @   Parent Loop BB12_131 Depth=1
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
	bne	.LBB12_135
@ %bb.136:                              @   in Loop: Header=BB12_131 Depth=1
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	cmp	r5, #0
	beq	.LBB12_130
@ %bb.137:                              @   in Loop: Header=BB12_131 Depth=1
	ldr	r0, [sp, #376]                  @ 4-byte Reload
	ldr	r7, [sp, #436]                  @ 4-byte Reload
	ldr	r1, [lr, #16]
	add	r2, r7, r0
	ldr	r0, [lr]
	ldr	r3, [lr, #20]
	cmp	r3, #1
	bne	.LBB12_139
@ %bb.138:                              @   in Loop: Header=BB12_131 Depth=1
	mul	r2, r1, r2
	ldr	r3, [lr, #4]
	add	r2, r3, r2
	b	.LBB12_141
.LBB12_139:                             @   in Loop: Header=BB12_131 Depth=1
	mov	r3, #0
	tst	r7, #1
	str	r3, [sp, #448]                  @ 4-byte Spill
	bne	.LBB12_142
@ %bb.140:                              @   in Loop: Header=BB12_131 Depth=1
	lsr	r2, r2, #1
	ldr	r3, [lr, #4]
	mla	r2, r1, r2, r3
.LBB12_141:                             @   in Loop: Header=BB12_131 Depth=1
	ldr	r3, [sp, #392]                  @ 4-byte Reload
	add	r2, r2, r3
	str	r2, [sp, #448]                  @ 4-byte Spill
.LBB12_142:                             @   in Loop: Header=BB12_131 Depth=1
	ldr	lr, [sp, #448]                  @ 4-byte Reload
	cmp	r10, #0
	beq	.LBB12_130
@ %bb.143:                              @   in Loop: Header=BB12_131 Depth=1
	ldr	r2, [sp, #392]                  @ 4-byte Reload
	mov	r9, #0
	ldr	r3, [sp, #428]                  @ 4-byte Reload
	add	r0, r0, r2
	mla	r12, r1, r8, r0
	ldr	r0, [sp, #356]                  @ 4-byte Reload
	mov	r1, #2
.LBB12_144:                             @   Parent Loop BB12_131 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r12, r9]
	ldrb	r7, [r3, #1]
	ldrb	r2, [r6, r5]
	cmp	r7, r2
	bls	.LBB12_150
@ %bb.145:                              @   in Loop: Header=BB12_144 Depth=2
	sub	r2, r7, r2
	ldr	r7, [sp, #460]                  @ 4-byte Reload
	ldrb	r4, [r7, r2]
	cmp	r4, #0
	beq	.LBB12_150
@ %bb.146:                              @   in Loop: Header=BB12_144 Depth=2
	cmp	lr, #0
	beq	.LBB12_149
@ %bb.147:                              @   in Loop: Header=BB12_144 Depth=2
	ands	r2, r9, #1
	bne	.LBB12_149
@ %bb.148:                              @   in Loop: Header=BB12_144 Depth=2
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
.LBB12_149:                             @   in Loop: Header=BB12_144 Depth=2
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	eor	r2, r5, #255
	mul	r2, r2, r7
	mul	r2, r2, r4
	add	r2, r2, #32768
	add	r2, r5, r2, lsr #16
	strb	r2, [r12, r9]
.LBB12_150:                             @   in Loop: Header=BB12_144 Depth=2
	add	r9, r9, #1
	add	r0, r0, #2
	cmp	r9, r10
	bhs	.LBB12_152
@ %bb.151:                              @   in Loop: Header=BB12_144 Depth=2
	add	r2, r1, #2
	cmp	r1, r11
	mov	r1, r2
	blo	.LBB12_144
.LBB12_152:                             @   in Loop: Header=BB12_131 Depth=1
	cmp	r9, r10
	bhs	.LBB12_130
@ %bb.153:                              @   in Loop: Header=BB12_131 Depth=1
	ldr	r2, [sp, #424]                  @ 4-byte Reload
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	udiv	r4, r0, r2
	cmp	r4, r1
	bhs	.LBB12_169
@ %bb.154:                              @   in Loop: Header=BB12_131 Depth=1
	mls	r0, r4, r2, r0
	add	r1, lr, #1
	str	r1, [sp, #420]                  @ 4-byte Spill
	str	r8, [sp, #404]                  @ 4-byte Spill
.LBB12_155:                             @   Parent Loop BB12_131 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB12_160 Depth 3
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
	beq	.LBB12_165
@ %bb.156:                              @   in Loop: Header=BB12_155 Depth=2
	cmp	r9, r2
	bhs	.LBB12_167
@ %bb.157:                              @   in Loop: Header=BB12_155 Depth=2
	ldr	r2, [sp, #372]                  @ 4-byte Reload
	str	r5, [sp, #380]                  @ 4-byte Spill
	sub	r2, r2, r0
	add	lr, r9, r2, lsr #1
	ldr	r2, [sp, #400]                  @ 4-byte Reload
	cmp	r10, lr
	movlo	lr, r10
	add	r10, r2, r0
	b	.LBB12_160
.LBB12_158:                             @   in Loop: Header=BB12_160 Depth=3
	ldr	r6, [sp, #456]                  @ 4-byte Reload
	eor	r2, r11, #255
	mul	r2, r2, r6
	ldr	r6, [sp, #452]                  @ 4-byte Reload
	mul	r2, r2, r5
	add	r2, r2, #32768
	add	r2, r11, r2, lsr #16
	strb	r2, [r12, r9]
.LBB12_159:                             @   in Loop: Header=BB12_160 Depth=3
	add	r9, r9, #1
	cmp	lr, r9
	beq	.LBB12_166
.LBB12_160:                             @   Parent Loop BB12_131 Depth=1
                                        @     Parent Loop BB12_155 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r2, [r10], #2
	ldrb	r11, [r12, r9]
	mul	r5, r2, r8
	rsb	r2, r2, #256
	mla	r2, r2, r1, r5
	ldrb	r5, [r6, r11]
	cmp	r5, r2, lsr #16
	bhs	.LBB12_159
@ %bb.161:                              @   in Loop: Header=BB12_160 Depth=3
	lsr	r2, r2, #16
	ldr	r3, [sp, #460]                  @ 4-byte Reload
	sub	r2, r2, r5
	ldrb	r5, [r3, r2]
	cmp	r5, #0
	beq	.LBB12_159
@ %bb.162:                              @   in Loop: Header=BB12_160 Depth=3
	ldr	r2, [sp, #448]                  @ 4-byte Reload
	cmp	r2, #0
	beq	.LBB12_158
@ %bb.163:                              @   in Loop: Header=BB12_160 Depth=3
	ands	r2, r9, #1
	bne	.LBB12_158
@ %bb.164:                              @   in Loop: Header=BB12_160 Depth=3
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
	b	.LBB12_158
.LBB12_165:                             @   in Loop: Header=BB12_155 Depth=2
	mov	r9, r2
	b	.LBB12_167
.LBB12_166:                             @   in Loop: Header=BB12_155 Depth=2
	mov	r9, lr
	ldr	r10, [sp, #236]                 @ 4-byte Reload
	ldr	r11, [sp, #368]                 @ 4-byte Reload
	ldr	lr, [sp, #448]                  @ 4-byte Reload
	ldr	r5, [sp, #380]                  @ 4-byte Reload
.LBB12_167:                             @   in Loop: Header=BB12_155 Depth=2
	ldr	r8, [sp, #404]                  @ 4-byte Reload
	cmp	r9, r10
	bhs	.LBB12_130
@ %bb.168:                              @   in Loop: Header=BB12_155 Depth=2
	ldr	r2, [sp, #424]                  @ 4-byte Reload
	bic	r1, r5, #1
	sub	r0, r0, r2
	add	r0, r0, r1
	ldr	r1, [sp, #408]                  @ 4-byte Reload
	cmp	r4, r1
	blo	.LBB12_155
.LBB12_169:                             @   in Loop: Header=BB12_131 Depth=1
	ldr	r0, [sp, #352]                  @ 4-byte Reload
	ldrh	r0, [r0]
	cmp	r0, #256
	blo	.LBB12_130
@ %bb.170:                              @   in Loop: Header=BB12_131 Depth=1
	lsr	r0, r0, #8
	b	.LBB12_173
.LBB12_171:                             @   in Loop: Header=BB12_173 Depth=2
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	eor	r2, r1, #255
	mul	r2, r2, r7
	mul	r2, r2, r5
	add	r2, r2, #32768
	add	r1, r1, r2, lsr #16
	strb	r1, [r12, r9]
.LBB12_172:                             @   in Loop: Header=BB12_173 Depth=2
	add	r9, r9, #1
	cmp	r10, r9
	beq	.LBB12_130
.LBB12_173:                             @   Parent Loop BB12_131 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r12, r9]
	ldrb	r2, [r6, r1]
	cmp	r0, r2
	bls	.LBB12_172
@ %bb.174:                              @   in Loop: Header=BB12_173 Depth=2
	ldr	r3, [sp, #460]                  @ 4-byte Reload
	sub	r2, r0, r2
	ldrb	r5, [r3, r2]
	cmp	r5, #0
	beq	.LBB12_172
@ %bb.175:                              @   in Loop: Header=BB12_173 Depth=2
	cmp	lr, #0
	beq	.LBB12_171
@ %bb.176:                              @   in Loop: Header=BB12_173 Depth=2
	ands	r2, r9, #1
	bne	.LBB12_171
@ %bb.177:                              @   in Loop: Header=BB12_173 Depth=2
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
	b	.LBB12_171
.LBB12_178:
	ldr	r10, [sp, #824]
	mov	r0, #0
	str	r0, [sp, #192]                  @ 4-byte Spill
	cmp	r10, #0
	movwne	r10, #1
	beq	.LBB12_189
@ %bb.179:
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
	beq	.LBB12_191
@ %bb.180:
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
.LBB12_181:                             @ =>This Inner Loop Header: Depth=1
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
	bne	.LBB12_183
@ %bb.182:                              @   in Loop: Header=BB12_181 Depth=1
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
	bne	.LBB12_181
	b	.LBB12_188
.LBB12_183:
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
.LBB12_184:                             @ =>This Inner Loop Header: Depth=1
	mul	r6, r0, r5
	subs	r6, r6, r7
	mlsls	r6, r0, r5, r7
	add	r0, r0, #256
	cmp	r6, r4
	sublo	r1, r5, #1
	add	r5, r5, #1
	movlo	r4, r6
	cmp	r5, #66
	bne	.LBB12_184
@ %bb.185:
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
.LBB12_186:                             @ =>This Inner Loop Header: Depth=1
	add	r7, r4, r3
	udiv	r6, r1, r5
	add	r3, r3, #1
	add	r1, r1, #256
	cmp	r5, r3
	strb	r6, [r7, r2]
	bne	.LBB12_186
@ %bb.187:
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
.LBB12_188:
	sub	r0, r10, #1
	mov	r10, #1
	str	r6, [sp, #120]                  @ 4-byte Spill
	str	r0, [sp, #108]                  @ 4-byte Spill
	b	.LBB12_190
.LBB12_189:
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
.LBB12_190:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
.LBB12_191:
	ldr	r2, [r5, #104]
	mov	r0, #0
	ldr	r9, [sp, #236]                  @ 4-byte Reload
	cmp	r2, #0
	str	r0, [sp, #168]                  @ 4-byte Spill
	str	r2, [sp, #164]                  @ 4-byte Spill
	beq	.LBB12_199
@ %bb.192:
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
	bne	.LBB12_200
@ %bb.193:
	ldr	r11, [r5, #52]
	mov	r12, r9
	ldr	r7, [sp, #204]                  @ 4-byte Reload
	cmp	r6, #0
	add	r9, r11, #98304
	beq	.LBB12_196
@ %bb.194:
	rsb	r4, r12, #1
	movw	r1, #1023
	mov	r5, r9
.LBB12_195:                             @ =>This Inner Loop Header: Depth=1
	mul	r2, r4, r4
	add	r4, r4, #4
	umull	r2, r0, r2, r7
	lsr	r2, r2, #28
	orr	r0, r2, r0, lsl #4
	cmp	r0, r1
	movhs	r0, r1
	subs	r6, r6, #1
	strh	r0, [r5], #2
	bne	.LBB12_195
.LBB12_196:
	add	r7, r11, #107520
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r5, [sp, #212]                  @ 4-byte Reload
	mov	r0, #0
	movw	r1, #1023
	mov	r4, r7
	str	r9, [sp, #724]
.LBB12_197:                             @ =>This Inner Loop Header: Depth=1
	cmp	r0, r1
	movw	r2, #1023
	movlo	r2, r0
	add	r0, r0, #1
	add	r2, r5, r2, lsl #1
	cmp	r0, #2048
	ldrh	r2, [r2]
	strh	r2, [r4], #2
	bne	.LBB12_197
@ %bb.198:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	movw	r4, #0
	add	r0, sp, #720
	mov	r9, r12
	movt	r4, #4092
	b	.LBB12_201
.LBB12_199:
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
	b	.LBB12_202
.LBB12_200:
	add	r0, sp, #724
	ldr	r6, [sp, #308]                  @ 4-byte Reload
.LBB12_201:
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
.LBB12_202:
	ldr	r11, [r5, #12]
	str	r1, [sp, #220]                  @ 4-byte Spill
	cmp	r11, #0
	beq	.LBB12_206
@ %bb.203:
	ldr	r8, [r5, #20]
	movw	r0, #2100
	sub	r0, r8, r0
	cmn	r0, #100
	blo	.LBB12_206
@ %bb.204:
	ldr	lr, [r5, #24]
	sub	r0, lr, #13
	cmn	r0, #12
	ldrhs	r12, [r5, #28]
	subhs	r0, r12, #32
	cmnhs	r0, #31
	blo	.LBB12_206
@ %bb.205:
	ldr	r0, [r5, #32]
	str	r0, [sp, #456]                  @ 4-byte Spill
	cmp	r0, #23
	ldrls	r0, [r5, #36]
	strls	r0, [sp, #452]                  @ 4-byte Spill
	cmpls	r0, #59
	bls	.LBB12_444
.LBB12_206:
	ldr	r1, [r5, #4]
	cmp	r1, #0
	mov	r0, r1
	movwne	r0, #1
	and	r0, r10, r0
	str	r0, [sp, #160]                  @ 4-byte Spill
	cmp	r0, #1
	bne	.LBB12_210
@ %bb.207:
	ldr	r12, [r5, #48]
	ldr	r3, [r5, #52]
	add	r1, r12, r1, lsl #9
	ldr	r4, [sp, #196]                  @ 4-byte Reload
	ldr	r0, [sp, #364]                  @ 4-byte Reload
	add	r2, r1, #65024
	add	r1, r3, #106496
	mov	r3, #0
.LBB12_208:                             @ =>This Inner Loop Header: Depth=1
	add	r7, r2, r3
	ldrsh	r7, [r7]
	mul	r7, r0, r7
	str	r7, [r1, r3, lsl #1]
	add	r3, r3, #2
	cmp	r3, #512
	bne	.LBB12_208
@ %bb.209:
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
	b	.LBB12_211
.LBB12_210:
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
	bne	.LBB12_443
.LBB12_211:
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
	beq	.LBB12_443
@ %bb.212:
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
	b	.LBB12_214
.LBB12_213:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #216]                  @ 4-byte Reload
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	add	r0, r0, #1
	str	r0, [sp, #216]                  @ 4-byte Spill
	add	r10, r10, #1
	ldr	r0, [sp, #196]                  @ 4-byte Reload
	cmp	r10, r0
	beq	.LBB12_443
.LBB12_214:                             @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_219 Depth 2
                                        @     Child Loop BB12_223 Depth 2
                                        @     Child Loop BB12_234 Depth 2
                                        @       Child Loop BB12_237 Depth 3
                                        @       Child Loop BB12_241 Depth 3
                                        @     Child Loop BB12_247 Depth 2
                                        @     Child Loop BB12_249 Depth 2
                                        @     Child Loop BB12_228 Depth 2
                                        @     Child Loop BB12_267 Depth 2
                                        @     Child Loop BB12_282 Depth 2
                                        @     Child Loop BB12_255 Depth 2
                                        @     Child Loop BB12_291 Depth 2
                                        @     Child Loop BB12_272 Depth 2
                                        @     Child Loop BB12_307 Depth 2
                                        @     Child Loop BB12_261 Depth 2
                                        @     Child Loop BB12_299 Depth 2
                                        @     Child Loop BB12_319 Depth 2
                                        @       Child Loop BB12_338 Depth 3
                                        @         Child Loop BB12_395 Depth 4
                                        @         Child Loop BB12_407 Depth 4
                                        @         Child Loop BB12_418 Depth 4
                                        @         Child Loop BB12_429 Depth 4
                                        @     Child Loop BB12_442 Depth 2
	ldr	r0, [r6, #16]
	ldr	r11, [r6]
	ldr	r4, [sp, #176]                  @ 4-byte Reload
	str	r0, [sp, #456]                  @ 4-byte Spill
	ldr	r0, [sp, #192]                  @ 4-byte Reload
	str	r10, [sp, #224]                 @ 4-byte Spill
	cmp	r0, #0
	beq	.LBB12_250
@ %bb.215:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	lr, [sp, #120]                  @ 4-byte Reload
	mov	r3, #0
	mov	r1, #0
	rsb	r0, lr, r10, lsl #1
	cmn	r0, #-2147483646
	bhi	.LBB12_217
@ %bb.216:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #200]                  @ 4-byte Reload
	add	r0, r0, #1
	udiv	r1, r0, r2
	mls	r0, r1, r2, r0
	ldr	r2, [sp, #100]                  @ 4-byte Reload
	ldrb	r3, [r2, r0]
.LBB12_217:                             @   in Loop: Header=BB12_214 Depth=1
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
	beq	.LBB12_226
@ %bb.218:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r5, [sp, #172]                  @ 4-byte Reload
	ldr	r0, [sp, #92]                   @ 4-byte Reload
	ldr	r6, [sp, #148]                  @ 4-byte Reload
	mla	r1, r1, r5, r0
	ldr	r0, [sp, #88]                   @ 4-byte Reload
	mul	r2, r3, r0
	rsb	r3, r3, #256
	mul	r7, r3, r0
	mov	r3, #0
.LBB12_219:                             @   Parent Loop BB12_214 Depth=1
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
	bne	.LBB12_219
@ %bb.220:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r4, [sp, #176]                  @ 4-byte Reload
	cmp	r3, #0
	beq	.LBB12_226
@ %bb.221:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #80]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB12_229
@ %bb.222:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	mov	r3, #1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	mov	r12, #128
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	add	r0, r11, r0
	ldr	r5, [sp, #148]                  @ 4-byte Reload
	mla	r1, r2, r1, r0
	mov	r0, #0
.LBB12_223:                             @   Parent Loop BB12_214 Depth=1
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
	bhs	.LBB12_225
@ %bb.224:                              @   in Loop: Header=BB12_223 Depth=2
	add	r3, r3, #1
	cmp	r3, lr
	mov	r3, r2
	blo	.LBB12_223
.LBB12_225:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r0, r8
	blo	.LBB12_231
	b	.LBB12_250
.LBB12_226:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r8, #0
	beq	.LBB12_250
@ %bb.227:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	add	r0, r11, r0
	mla	r0, r2, r1, r0
	ldr	r1, [sp, #236]                  @ 4-byte Reload
.LBB12_228:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r0]
	subs	r1, r1, #1
	ldrb	r2, [r4, r2]
	strb	r2, [r0], #1
	bne	.LBB12_228
	b	.LBB12_250
.LBB12_229:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r8, #0
	beq	.LBB12_250
@ %bb.230:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r0, #0
	mov	r2, #1
.LBB12_231:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB12_250
@ %bb.232:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #120]                  @ 4-byte Reload
	ldr	r3, [sp, #104]                  @ 4-byte Reload
	sub	r2, r2, r1
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	udiv	lr, r2, r1
	cmp	lr, r3
	bhs	.LBB12_245
@ %bb.233:                              @   in Loop: Header=BB12_214 Depth=1
	mls	r9, lr, r1, r2
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	ldr	r7, [sp, #456]                  @ 4-byte Reload
	add	r2, r11, r2
	mla	r2, r7, r3, r2
	str	r2, [sp, #460]                  @ 4-byte Spill
.LBB12_234:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB12_237 Depth 3
                                        @       Child Loop BB12_241 Depth 3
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
	beq	.LBB12_239
@ %bb.235:                              @   in Loop: Header=BB12_234 Depth=2
	cmp	r0, r10
	bhs	.LBB12_243
@ %bb.236:                              @   in Loop: Header=BB12_234 Depth=2
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	mov	r12, r11
	sub	r11, r7, r2
	lsl	r6, r2, #8
	add	r2, r1, r0
	ldr	r1, [sp, #100]                  @ 4-byte Reload
	mov	r7, r4
	sub	r0, r0, r10
	add	r4, r1, r9
.LBB12_237:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_234 Depth=2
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
	blo	.LBB12_237
@ %bb.238:                              @   in Loop: Header=BB12_234 Depth=2
	mov	r0, r10
	mov	r4, r7
	mov	r11, r12
	b	.LBB12_243
.LBB12_239:                             @   in Loop: Header=BB12_234 Depth=2
	cmp	r0, r10
	bhs	.LBB12_243
@ %bb.240:                              @   in Loop: Header=BB12_234 Depth=2
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	add	r2, r1, r0
	sub	r0, r0, r10
.LBB12_241:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_234 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r7, [r2]
	adds	r0, r0, #1
	ldrb	r7, [r4, r7]
	strb	r7, [r2], #1
	blo	.LBB12_241
@ %bb.242:                              @   in Loop: Header=BB12_234 Depth=2
	mov	r0, r10
.LBB12_243:                             @   in Loop: Header=BB12_234 Depth=2
	ldr	r10, [sp, #224]                 @ 4-byte Reload
	ldr	r1, [sp, #236]                  @ 4-byte Reload
	cmp	r0, r1
	bhs	.LBB12_250
@ %bb.244:                              @   in Loop: Header=BB12_234 Depth=2
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	bic	r3, r8, #1
	sub	r2, r9, r1
	add	r9, r2, r3
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	cmp	lr, r2
	blo	.LBB12_234
.LBB12_245:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	ldrh	r1, [r1]
	lsrs	r1, r1, #8
	beq	.LBB12_248
@ %bb.246:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	ldr	r3, [sp, #456]                  @ 4-byte Reload
	mla	r2, r3, r2, r0
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	add	r3, r11, r3
	add	r2, r3, r2
	ldr	r3, [sp, #236]                  @ 4-byte Reload
	sub	r0, r3, r0
.LBB12_247:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r3, [r2]
	mov	r6, #128
	subs	r0, r0, #1
	eor	r7, r3, #255
	smlabb	r7, r7, r1, r6
	add	r7, r4, r7, lsr #8
	ldrb	r3, [r7, r3]
	strb	r3, [r2], #1
	bne	.LBB12_247
	b	.LBB12_250
.LBB12_248:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	ldr	r2, [sp, #456]                  @ 4-byte Reload
	mla	r1, r2, r1, r0
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	add	r2, r11, r2
	add	r1, r2, r1
	ldr	r2, [sp, #236]                  @ 4-byte Reload
	sub	r0, r2, r0
.LBB12_249:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r1]
	subs	r0, r0, #1
	ldrb	r2, [r4, r2]
	strb	r2, [r1], #1
	bne	.LBB12_249
.LBB12_250:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r9, [sp, #180]                  @ 4-byte Reload
	str	r11, [sp, #452]                 @ 4-byte Spill
	add	r0, r10, r9
	str	r0, [sp, #460]                  @ 4-byte Spill
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB12_309
@ %bb.251:                              @   in Loop: Header=BB12_214 Depth=1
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
	beq	.LBB12_258
@ %bb.252:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r3, [sp, #220]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.LBB12_265
@ %bb.253:                              @   in Loop: Header=BB12_214 Depth=1
	cmp	r3, #0
	str	r5, [sp, #436]                  @ 4-byte Spill
	beq	.LBB12_275
@ %bb.254:                              @   in Loop: Header=BB12_214 Depth=1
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
.LBB12_255:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r12], #2
	add	r2, r6, r2, lsl #1
	ldrh	lr, [r2]
	cmp	lr, #255
	bhi	.LBB12_284
@ %bb.256:                              @   in Loop: Header=BB12_255 Depth=2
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
	bne	.LBB12_255
@ %bb.257:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r5, r3
	b	.LBB12_285
.LBB12_258:                             @   in Loop: Header=BB12_214 Depth=1
	str	lr, [sp, #448]                  @ 4-byte Spill
	cmp	r1, #0
	ldr	lr, [sp, #220]                  @ 4-byte Reload
	beq	.LBB12_270
@ %bb.259:                              @   in Loop: Header=BB12_214 Depth=1
	str	r12, [sp, #444]                 @ 4-byte Spill
	cmp	lr, #0
	ldr	r12, [sp, #204]                 @ 4-byte Reload
	str	r5, [sp, #436]                  @ 4-byte Spill
	beq	.LBB12_293
@ %bb.260:                              @   in Loop: Header=BB12_214 Depth=1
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
.LBB12_261:                             @   Parent Loop BB12_214 Depth=1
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
	bhi	.LBB12_264
@ %bb.262:                              @   in Loop: Header=BB12_261 Depth=2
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
	bne	.LBB12_261
@ %bb.263:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r5, lr
.LBB12_264:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r4, [sp, #440]                  @ 4-byte Reload
	b	.LBB12_294
.LBB12_265:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r3, #0
	beq	.LBB12_276
@ %bb.266:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r12, r0
	ldr	r5, [sp, #144]                  @ 4-byte Reload
	mla	r7, r10, r1, r0
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	add	r6, r0, r8, lsl #1
	mov	r0, #0
.LBB12_267:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r5], #2
	add	r2, r6, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB12_277
@ %bb.268:                              @   in Loop: Header=BB12_267 Depth=2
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
	bne	.LBB12_267
@ %bb.269:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r0, r3
	b	.LBB12_277
.LBB12_270:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r5, [sp, #204]                  @ 4-byte Reload
	cmp	lr, #0
	beq	.LBB12_301
@ %bb.271:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #96]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r12, r0
	ldr	r6, [sp, #68]                   @ 4-byte Reload
	ldr	r4, [sp, #212]                  @ 4-byte Reload
	mla	r1, r10, r1, r0
	mov	r0, #0
.LBB12_272:                             @   Parent Loop BB12_214 Depth=1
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
	bhi	.LBB12_302
@ %bb.273:                              @   in Loop: Header=BB12_272 Depth=2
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
	bne	.LBB12_272
@ %bb.274:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r0, lr
	b	.LBB12_302
.LBB12_275:                             @   in Loop: Header=BB12_214 Depth=1
	mov	r5, #0
	b	.LBB12_286
.LBB12_276:                             @   in Loop: Header=BB12_214 Depth=1
	mov	r0, #0
.LBB12_277:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB12_280
@ %bb.278:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	ldr	r1, [sp, #124]                  @ 4-byte Reload
	ldrh	r2, [r2]
	add	r1, r1, r8, lsl #1
	add	r1, r1, r2, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB12_309
@ %bb.279:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	ldr	r3, [sp, #48]                   @ 4-byte Reload
	add	r2, lr, r2
	ldrb	r7, [r2, r3]
	mul	r1, r1, r7
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r3]
	ldr	r3, [sp, #220]                  @ 4-byte Reload
.LBB12_280:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r3, r0
	bls	.LBB12_309
@ %bb.281:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r1, r12, r1
	ldr	r7, [sp, #64]                   @ 4-byte Reload
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r2, r1
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	add	r3, r2, r8, lsl #1
.LBB12_282:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r7], #-2
	add	r2, r3, r2, lsl #1
	ldrh	r2, [r2]
	cmp	r2, #255
	bhi	.LBB12_309
@ %bb.283:                              @   in Loop: Header=BB12_282 Depth=2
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
	bhi	.LBB12_282
	b	.LBB12_309
.LBB12_284:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r3, [sp, #220]                  @ 4-byte Reload
.LBB12_285:                             @   in Loop: Header=BB12_214 Depth=1
	add	lr, sp, #440
	ldm	lr, {r4, r12, lr}               @ 12-byte Folded Reload
.LBB12_286:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB12_289
@ %bb.287:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	ldrh	r1, [r1]
	add	r0, r0, r8, lsl #1
	add	r0, r0, r1, lsl #1
	ldrh	r1, [r0]
	cmp	r1, #255
	bhi	.LBB12_309
@ %bb.288:                              @   in Loop: Header=BB12_214 Depth=1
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
.LBB12_289:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	r3, r5
	bls	.LBB12_309
@ %bb.290:                              @   in Loop: Header=BB12_214 Depth=1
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
.LBB12_291:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrh	r2, [r4], #-2
	add	r2, r12, r2, lsl #1
	ldrh	r6, [r2]
	cmp	r6, #255
	bhi	.LBB12_309
@ %bb.292:                              @   in Loop: Header=BB12_291 Depth=2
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
	bhi	.LBB12_291
	b	.LBB12_309
.LBB12_293:                             @   in Loop: Header=BB12_214 Depth=1
	mov	r5, #0
.LBB12_294:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r3, [sp, #444]                  @ 4-byte Reload
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	tst	r0, #1
	bne	.LBB12_297
@ %bb.295:                              @   in Loop: Header=BB12_214 Depth=1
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
	bhi	.LBB12_309
@ %bb.296:                              @   in Loop: Header=BB12_214 Depth=1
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
.LBB12_297:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	lr, r5
	bls	.LBB12_309
@ %bb.298:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #84]                   @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	add	r0, r3, r2
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r1, r0
	add	r0, r4, r2
	ldr	r4, [sp, #56]                   @ 4-byte Reload
	add	r0, r0, r11
.LBB12_299:                             @   Parent Loop BB12_214 Depth=1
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
	bhi	.LBB12_309
@ %bb.300:                              @   in Loop: Header=BB12_299 Depth=2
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
	bhi	.LBB12_299
	b	.LBB12_309
.LBB12_301:                             @   in Loop: Header=BB12_214 Depth=1
	mov	r0, #0
	ldr	r4, [sp, #212]                  @ 4-byte Reload
.LBB12_302:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #128]                  @ 4-byte Reload
	tst	r1, #1
	bne	.LBB12_305
@ %bb.303:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	movw	r2, #1023
	ldr	r3, [sp, #448]                  @ 4-byte Reload
	add	r1, r8, r1
	cmp	r1, r2
	movhs	r1, r2
	add	r1, r4, r1, lsl #1
	ldrh	r1, [r1]
	cmp	r1, #255
	bhi	.LBB12_309
@ %bb.304:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	add	r2, r3, r2
	ldr	lr, [sp, #220]                  @ 4-byte Reload
	ldrb	r3, [r2, r7]
	mul	r1, r1, r3
	add	r1, r1, #128
	lsr	r1, r1, #8
	strb	r1, [r2, r7]
.LBB12_305:                             @   in Loop: Header=BB12_214 Depth=1
	cmp	lr, r0
	bls	.LBB12_309
@ %bb.306:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r1, [sp, #84]                   @ 4-byte Reload
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	add	r1, r12, r1
	ldr	r7, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #220]                  @ 4-byte Reload
	mla	r1, r10, r2, r1
.LBB12_307:                             @   Parent Loop BB12_214 Depth=1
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
	bhi	.LBB12_309
@ %bb.308:                              @   in Loop: Header=BB12_307 Depth=2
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
	bhi	.LBB12_307
.LBB12_309:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r8, [sp, #208]                  @ 4-byte Reload
	ldr	r11, [sp, #188]                 @ 4-byte Reload
	ldr	r5, [sp, #184]                  @ 4-byte Reload
	ldr	r7, [sp, #224]                  @ 4-byte Reload
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB12_315
@ %bb.310:                              @   in Loop: Header=BB12_214 Depth=1
	add	r2, sp, #452
	mov	r3, #0
	ldm	r2, {r0, r1, r2}                @ 12-byte Folded Reload
	mla	r0, r1, r2, r0
	add	r4, r0, r8
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	cmp	r7, r0
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	blo	.LBB12_313
@ %bb.311:                              @   in Loop: Header=BB12_214 Depth=1
	add	r6, sp, #464
	cmp	r7, r0
	bhs	.LBB12_314
@ %bb.312:                              @   in Loop: Header=BB12_214 Depth=1
	mov	r0, r6
	mov	r1, r4
	mov	r2, r7
	str	r5, [sp]
	bl	grain_span
	mov	r3, r11
	b	.LBB12_314
.LBB12_313:                             @   in Loop: Header=BB12_214 Depth=1
	add	r6, sp, #464
.LBB12_314:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #236]                  @ 4-byte Reload
	mov	r1, r4
	str	r0, [sp]
	mov	r0, r6
	mov	r2, r7
	bl	grain_span
.LBB12_315:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	sub	r0, r7, r0
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	clz	r0, r0
	lsr	r0, r0, #5
	and	r0, r1, r0
	cmp	r0, #1
	bne	.LBB12_213
@ %bb.316:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r5, [sp, #688]
	add	r11, sp, #480
	ldr	r0, [sp, #692]
	cmp	r5, r0
	bge	.LBB12_440
@ %bb.317:                              @   in Loop: Header=BB12_214 Depth=1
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
	b	.LBB12_319
.LBB12_318:                             @   in Loop: Header=BB12_319 Depth=2
	ldr	r5, [sp, #376]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	add	r5, r5, #2
	ldr	r0, [sp, #692]
	cmp	r5, r0
	bge	.LBB12_440
.LBB12_319:                             @   Parent Loop BB12_214 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB12_338 Depth 3
                                        @         Child Loop BB12_395 Depth 4
                                        @         Child Loop BB12_407 Depth 4
                                        @         Child Loop BB12_418 Depth 4
                                        @         Child Loop BB12_429 Depth 4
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
	beq	.LBB12_332
@ %bb.320:                              @   in Loop: Header=BB12_319 Depth=2
	asrs	r2, r10, #8
	bmi	.LBB12_323
@ %bb.321:                              @   in Loop: Header=BB12_319 Depth=2
	mul	r3, r0, r2
	ldr	r1, [sp, #704]
	ldr	r6, [sp, #708]
	cmp	r2, r1
	add	r2, r2, #1
	addlt	r5, r6, r3, lsl #1
.LBB12_322:                             @   in Loop: Header=BB12_319 Depth=2
	cmp	r2, r1
	mov	r6, #0
	mullt	r1, r2, r0
	ldrlt	r2, [sp, #708]
	addlt	r6, r2, r1, lsl #1
	b	.LBB12_324
.LBB12_323:                             @   in Loop: Header=BB12_319 Depth=2
	cmn	r2, #1
	beq	.LBB12_329
.LBB12_324:                             @   in Loop: Header=BB12_319 Depth=2
	asrs	r2, r9, #8
	bmi	.LBB12_327
@ %bb.325:                              @   in Loop: Header=BB12_319 Depth=2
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
	bge	.LBB12_331
.LBB12_326:                             @   in Loop: Header=BB12_319 Depth=2
	mul	r0, r2, r0
	ldr	r1, [sp, #708]
	add	r1, r1, r0, lsl #1
	b	.LBB12_332
.LBB12_327:                             @   in Loop: Header=BB12_319 Depth=2
	cmn	r2, #1
	beq	.LBB12_330
@ %bb.328:                              @   in Loop: Header=BB12_319 Depth=2
	mov	r1, #0
	mov	r3, #0
	b	.LBB12_332
.LBB12_329:                             @   in Loop: Header=BB12_319 Depth=2
	ldr	r1, [sp, #704]
	mov	r2, #0
	b	.LBB12_322
.LBB12_330:                             @   in Loop: Header=BB12_319 Depth=2
	ldr	r1, [sp, #704]
	mov	r2, #0
	mov	r3, #0
	cmp	r2, r1
	blt	.LBB12_326
.LBB12_331:                             @   in Loop: Header=BB12_319 Depth=2
	mov	r1, #0
.LBB12_332:                             @   in Loop: Header=BB12_319 Depth=2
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
	beq	.LBB12_334
@ %bb.333:                              @   in Loop: Header=BB12_319 Depth=2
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
.LBB12_334:                             @   in Loop: Header=BB12_319 Depth=2
	ldr	r5, [sp, #680]
	ldr	r0, [sp, #684]
	str	r7, [sp, #372]                  @ 4-byte Spill
	cmp	r5, r0
	bge	.LBB12_318
@ %bb.335:                              @   in Loop: Header=BB12_319 Depth=2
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
	b	.LBB12_338
.LBB12_336:                             @   in Loop: Header=BB12_338 Depth=3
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
.LBB12_337:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	r2, [sp, #444]                  @ 4-byte Reload
	add	r5, r5, #2
	ldr	r1, [sp, #440]                  @ 4-byte Reload
	ldr	r9, [sp, #452]                  @ 4-byte Reload
	ldr	r8, [sp, #424]                  @ 4-byte Reload
	ldr	r0, [sp, #684]
	cmp	r5, r0
	bge	.LBB12_318
.LBB12_338:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_319 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB12_395 Depth 4
                                        @         Child Loop BB12_407 Depth 4
                                        @         Child Loop BB12_418 Depth 4
                                        @         Child Loop BB12_429 Depth 4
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
	beq	.LBB12_389
@ %bb.339:                              @   in Loop: Header=BB12_338 Depth=3
	sub	r4, r1, #128
	ldr	r3, [sp, #300]                  @ 4-byte Reload
	ldr	r6, [sp, #296]                  @ 4-byte Reload
	mov	r1, #0
	asr	r7, r4, #8
	cmp	r3, #0
	beq	.LBB12_342
@ %bb.340:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, #0
	bmi	.LBB12_342
@ %bb.341:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, r2
	addlt	r1, r3, r7, lsl #1
	ldrhlt	r1, [r1]
.LBB12_342:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	lr, [sp, #288]                  @ 4-byte Reload
	add	r12, r7, #1
	cmp	r3, #0
	str	r1, [sp, #400]                  @ 4-byte Spill
	str	r4, [sp, #388]                  @ 4-byte Spill
	beq	.LBB12_345
@ %bb.343:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r7, #1
	blt	.LBB12_345
@ %bb.344:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r12, r2
	addlt	r1, r3, r12, lsl #1
	ldrhlt	r10, [r1]
.LBB12_345:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r4, #0
	mov	r5, #0
	cmp	r6, #0
	beq	.LBB12_348
@ %bb.346:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, #0
	bmi	.LBB12_348
@ %bb.347:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, r2
	addlt	r1, r6, r7, lsl #1
	ldrhlt	r5, [r1]
.LBB12_348:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r6, #0
	str	r10, [sp, #424]                 @ 4-byte Spill
	beq	.LBB12_351
@ %bb.349:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r7, #1
	blt	.LBB12_351
@ %bb.350:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r12, r2
	addlt	r1, r6, r12, lsl #1
	ldrhlt	r4, [r1]
.LBB12_351:                             @   in Loop: Header=BB12_338 Depth=3
	sub	r11, r0, #128
	mov	r1, #0
	str	r5, [sp, #420]                  @ 4-byte Spill
	cmp	r3, #0
	asr	r0, r11, #8
	str	r4, [sp, #448]                  @ 4-byte Spill
	str	r1, [sp, #436]                  @ 4-byte Spill
	beq	.LBB12_354
@ %bb.352:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, #0
	bmi	.LBB12_354
@ %bb.353:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, r2
	addlt	r1, r3, r0, lsl #1
	ldrhlt	r1, [r1]
.LBB12_354:                             @   in Loop: Header=BB12_338 Depth=3
	add	r10, r0, #1
	mov	r4, lr
	cmp	r3, #0
	str	r1, [sp, #416]                  @ 4-byte Spill
	beq	.LBB12_357
@ %bb.355:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r0, #1
	blt	.LBB12_357
@ %bb.356:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r10, r2
	addlt	r1, r3, r10, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #436]                  @ 4-byte Spill
.LBB12_357:                             @   in Loop: Header=BB12_338 Depth=3
	mov	lr, #0
	mov	r5, #0
	cmp	r6, #0
	beq	.LBB12_360
@ %bb.358:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, #0
	bmi	.LBB12_360
@ %bb.359:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, r2
	addlt	r1, r6, r0, lsl #1
	ldrhlt	r5, [r1]
.LBB12_360:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	r3, [sp, #292]                  @ 4-byte Reload
	cmp	r6, #0
	beq	.LBB12_363
@ %bb.361:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r0, #1
	blt	.LBB12_363
@ %bb.362:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r10, r2
	addlt	r1, r6, r10, lsl #1
	ldrhlt	lr, [r1]
.LBB12_363:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r1, #0
	cmp	r3, #0
	str	r1, [sp, #432]                  @ 4-byte Spill
	beq	.LBB12_366
@ %bb.364:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, #0
	bmi	.LBB12_366
@ %bb.365:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, r2
	addlt	r1, r3, r7, lsl #1
	ldrhlt	r1, [r1]
.LBB12_366:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r3, #0
	str	lr, [sp, #404]                  @ 4-byte Spill
	str	r5, [sp, #392]                  @ 4-byte Spill
	str	r1, [sp, #384]                  @ 4-byte Spill
	beq	.LBB12_369
@ %bb.367:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r7, #1
	blt	.LBB12_369
@ %bb.368:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r12, r2
	addlt	r1, r3, r12, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #432]                  @ 4-byte Spill
.LBB12_369:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r1, #0
	mov	lr, #0
	mov	r5, r11
	cmp	r4, #0
	str	r1, [sp, #428]                  @ 4-byte Spill
	beq	.LBB12_372
@ %bb.370:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, #0
	bmi	.LBB12_372
@ %bb.371:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r7, r2
	addlt	r1, r4, r7, lsl #1
	ldrhlt	lr, [r1]
.LBB12_372:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r4, #0
	beq	.LBB12_375
@ %bb.373:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r7, #1
	blt	.LBB12_375
@ %bb.374:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r12, r2
	addlt	r1, r4, r12, lsl #1
	ldrhlt	r1, [r1]
	strlt	r1, [sp, #428]                  @ 4-byte Spill
.LBB12_375:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r6, #0
	mov	r9, #0
	cmp	r3, #0
	beq	.LBB12_378
@ %bb.376:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, #0
	bmi	.LBB12_378
@ %bb.377:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, r2
	addlt	r1, r3, r0, lsl #1
	ldrhlt	r9, [r1]
.LBB12_378:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r3, #0
	beq	.LBB12_381
@ %bb.379:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r0, #1
	blt	.LBB12_381
@ %bb.380:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r10, r2
	ldr	r7, [sp, #400]                  @ 4-byte Reload
	addlt	r1, r3, r10, lsl #1
	ldrhlt	r6, [r1]
	b	.LBB12_382
.LBB12_381:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	r7, [sp, #400]                  @ 4-byte Reload
.LBB12_382:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r12, #0
	mov	r11, #0
	cmp	r4, #0
	str	r6, [sp, #380]                  @ 4-byte Spill
	beq	.LBB12_385
@ %bb.383:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, #0
	bmi	.LBB12_385
@ %bb.384:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r0, r2
	addlt	r1, r4, r0, lsl #1
	ldrhlt	r11, [r1]
.LBB12_385:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r4, #0
	beq	.LBB12_388
@ %bb.386:                              @   in Loop: Header=BB12_338 Depth=3
	cmn	r0, #1
	blt	.LBB12_388
@ %bb.387:                              @   in Loop: Header=BB12_338 Depth=3
	cmp	r10, r2
	addlt	r0, r4, r10, lsl #1
	ldrhlt	r12, [r0]
.LBB12_388:                             @   in Loop: Header=BB12_338 Depth=3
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
.LBB12_389:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r0, #2
	mov	r1, r11
	orr	r11, r0, r5, lsl #2
	ldr	r0, [sp, #372]                  @ 4-byte Reload
	str	r10, [sp, #428]                 @ 4-byte Spill
	cmp	r0, #0
	str	r3, [sp, #436]                  @ 4-byte Spill
	str	lr, [sp, #432]                  @ 4-byte Spill
	beq	.LBB12_400
@ %bb.390:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r0, [sp, #672]
	sub	r12, r11, r0
	ldr	r0, [sp, #456]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB12_401
@ %bb.391:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r2, [sp, #500]
	mvn	lr, #-1073741824
	mov	r11, r1
	cmp	r8, r0
	bhs	.LBB12_402
@ %bb.392:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	mvn	r10, #-1073741824
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	add	r3, r12, r0
	add	r0, r8, r8, lsl #2
	add	r7, r1, r0, lsl #2
	mov	r0, r8
	b	.LBB12_395
.LBB12_393:                             @   in Loop: Header=BB12_395 Depth=4
	cmp	r8, r0
	addeq	r0, r0, #1
.LBB12_394:                             @   in Loop: Header=BB12_395 Depth=4
	add	r7, r7, #20
	add	r8, r8, #1
	ldr	r1, [sp, #456]                  @ 4-byte Reload
	cmp	r1, r8
	beq	.LBB12_403
.LBB12_395:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_319 Depth=2
                                        @       Parent Loop BB12_338 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r7, #-8]
	sub	r1, r6, r2
	cmp	r1, r3
	bge	.LBB12_403
@ %bb.396:                              @   in Loop: Header=BB12_395 Depth=4
	ldr	r5, [r7, #-4]
	add	r1, r5, r2
	cmp	r3, r1
	bge	.LBB12_393
@ %bb.397:                              @   in Loop: Header=BB12_395 Depth=4
	ldr	r1, [r7, #4]
	cmp	r3, r1
	blt	.LBB12_394
@ %bb.398:                              @   in Loop: Header=BB12_395 Depth=4
	ldr	r1, [r7, #8]
	cmp	r3, r1
	bgt	.LBB12_394
@ %bb.399:                              @   in Loop: Header=BB12_395 Depth=4
	subs	r1, r3, r5
	mov	r4, #0
	movle	r1, r4
	subs	r6, r6, r3
	movle	r6, r1
	ldr	r1, [r7]
	add	r1, r1, r6
	cmp	r10, r1
	movge	r10, r1
	b	.LBB12_394
.LBB12_400:                             @   in Loop: Header=BB12_338 Depth=3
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
	b	.LBB12_435
.LBB12_401:                             @   in Loop: Header=BB12_338 Depth=3
	mvn	r10, #-1073741824
	mov	r0, r8
	mvn	lr, #-1073741824
	mov	r11, r1
	b	.LBB12_413
.LBB12_402:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r0, r8
	mvn	r10, #-1073741824
.LBB12_403:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	r8, [sp, #456]                  @ 4-byte Reload
	cmp	r0, r8
	bhs	.LBB12_413
@ %bb.404:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r1, [sp, #240]                  @ 4-byte Reload
	mvn	lr, #-1073741824
	ldr	r4, [sp, #260]                  @ 4-byte Reload
	mov	r6, r0
	add	r3, r1, r12
	add	r1, r0, r0, lsl #2
	add	r7, r4, r1, lsl #2
	b	.LBB12_407
.LBB12_405:                             @   in Loop: Header=BB12_407 Depth=4
	cmp	r0, r6
	addeq	r6, r6, #1
.LBB12_406:                             @   in Loop: Header=BB12_407 Depth=4
	add	r0, r0, #1
	add	r7, r7, #20
	cmp	r8, r0
	beq	.LBB12_412
.LBB12_407:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_319 Depth=2
                                        @       Parent Loop BB12_338 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r5, [r7, #-8]
	sub	r1, r5, r2
	cmp	r1, r3
	bge	.LBB12_412
@ %bb.408:                              @   in Loop: Header=BB12_407 Depth=4
	ldr	r1, [r7, #-4]
	add	r4, r1, r2
	cmp	r3, r4
	bge	.LBB12_405
@ %bb.409:                              @   in Loop: Header=BB12_407 Depth=4
	ldr	r4, [r7, #4]
	cmp	r3, r4
	blt	.LBB12_406
@ %bb.410:                              @   in Loop: Header=BB12_407 Depth=4
	ldr	r4, [r7, #8]
	cmp	r3, r4
	bgt	.LBB12_406
@ %bb.411:                              @   in Loop: Header=BB12_407 Depth=4
	subs	r1, r3, r1
	mov	r4, #0
	movle	r1, r4
	subs	r5, r5, r3
	movle	r5, r1
	ldr	r1, [r7]
	add	r1, r1, r5
	cmp	lr, r1
	movge	lr, r1
	b	.LBB12_406
.LBB12_412:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r0, r6
.LBB12_413:                             @   in Loop: Header=BB12_338 Depth=3
	ldr	r8, [sp, #304]                  @ 4-byte Reload
	cmp	r8, #0
	beq	.LBB12_423
@ %bb.414:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r2, [sp, #500]
	cmp	r9, r8
	str	lr, [sp, #404]                  @ 4-byte Spill
	bhs	.LBB12_424
@ %bb.415:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r1, [sp, #248]                  @ 4-byte Reload
	mvn	lr, #-1073741824
	ldr	r3, [sp, #264]                  @ 4-byte Reload
	add	r7, r12, r1
	add	r1, r9, r9, lsl #2
	add	r5, r3, r1, lsl #2
	mov	r3, r9
	b	.LBB12_418
.LBB12_416:                             @   in Loop: Header=BB12_418 Depth=4
	cmp	r9, r3
	addeq	r3, r3, #1
.LBB12_417:                             @   in Loop: Header=BB12_418 Depth=4
	add	r9, r9, #1
	add	r5, r5, #20
	cmp	r8, r9
	beq	.LBB12_425
.LBB12_418:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_319 Depth=2
                                        @       Parent Loop BB12_338 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r5, #-8]
	sub	r1, r6, r2
	cmp	r1, r7
	bge	.LBB12_425
@ %bb.419:                              @   in Loop: Header=BB12_418 Depth=4
	ldr	r1, [r5, #-4]
	add	r4, r1, r2
	cmp	r7, r4
	bge	.LBB12_416
@ %bb.420:                              @   in Loop: Header=BB12_418 Depth=4
	ldr	r4, [r5, #4]
	cmp	r7, r4
	blt	.LBB12_417
@ %bb.421:                              @   in Loop: Header=BB12_418 Depth=4
	ldr	r4, [r5, #8]
	cmp	r7, r4
	bgt	.LBB12_417
@ %bb.422:                              @   in Loop: Header=BB12_418 Depth=4
	subs	r1, r7, r1
	mov	r4, #0
	movle	r1, r4
	subs	r6, r6, r7
	movle	r6, r1
	ldr	r1, [r5]
	add	r1, r1, r6
	cmp	lr, r1
	movge	lr, r1
	b	.LBB12_417
.LBB12_423:                             @   in Loop: Header=BB12_338 Depth=3
	str	r0, [sp, #424]                  @ 4-byte Spill
	mvn	r0, #-1073741824
	str	r0, [sp, #420]                  @ 4-byte Spill
	mov	r9, lr
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	str	r0, [sp, #416]                  @ 4-byte Spill
	b	.LBB12_437
.LBB12_424:                             @   in Loop: Header=BB12_338 Depth=3
	mov	r3, r9
	mvn	lr, #-1073741824
.LBB12_425:                             @   in Loop: Header=BB12_338 Depth=3
	cmp	r3, r8
	str	lr, [sp, #416]                  @ 4-byte Spill
	bhs	.LBB12_434
@ %bb.426:                              @   in Loop: Header=BB12_338 Depth=3
	ldr	r1, [sp, #244]                  @ 4-byte Reload
	add	r7, r3, r3, lsl #2
	ldr	r6, [sp, #264]                  @ 4-byte Reload
	mvn	r11, #-1073741824
	add	r1, r1, r12
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	add	r7, r6, r7, lsl #2
	mov	r9, r3
	b	.LBB12_429
.LBB12_427:                             @   in Loop: Header=BB12_429 Depth=4
	cmp	r3, r9
	addeq	r9, r9, #1
.LBB12_428:                             @   in Loop: Header=BB12_429 Depth=4
	add	r3, r3, #1
	add	r7, r7, #20
	cmp	r8, r3
	beq	.LBB12_436
.LBB12_429:                             @   Parent Loop BB12_214 Depth=1
                                        @     Parent Loop BB12_319 Depth=2
                                        @       Parent Loop BB12_338 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r6, [r7, #-8]
	sub	r5, r6, r2
	cmp	r5, r1
	bge	.LBB12_436
@ %bb.430:                              @   in Loop: Header=BB12_429 Depth=4
	ldr	r5, [r7, #-4]
	add	r4, r5, r2
	cmp	r1, r4
	bge	.LBB12_427
@ %bb.431:                              @   in Loop: Header=BB12_429 Depth=4
	ldr	r4, [r7, #4]
	cmp	r1, r4
	blt	.LBB12_428
@ %bb.432:                              @   in Loop: Header=BB12_429 Depth=4
	ldr	r4, [r7, #8]
	cmp	r1, r4
	bgt	.LBB12_428
@ %bb.433:                              @   in Loop: Header=BB12_429 Depth=4
	subs	r5, r1, r5
	mov	r4, #0
	movle	r5, r4
	subs	r6, r6, r1
	movle	r6, r5
	ldr	r5, [r7]
	add	r6, r5, r6
	cmp	r11, r6
	movge	r11, r6
	b	.LBB12_428
.LBB12_434:                             @   in Loop: Header=BB12_338 Depth=3
	str	r0, [sp, #424]                  @ 4-byte Spill
	mvn	r0, #-1073741824
	str	r3, [sp, #452]                  @ 4-byte Spill
	ldr	r12, [sp, #460]                 @ 4-byte Reload
	ldr	r9, [sp, #404]                  @ 4-byte Reload
.LBB12_435:                             @   in Loop: Header=BB12_338 Depth=3
	str	r0, [sp, #420]                  @ 4-byte Spill
	b	.LBB12_437
.LBB12_436:                             @   in Loop: Header=BB12_338 Depth=3
	str	r9, [sp, #452]                  @ 4-byte Spill
	str	r11, [sp, #420]                 @ 4-byte Spill
	add	r11, sp, #480
	str	r0, [sp, #424]                  @ 4-byte Spill
	ldr	r9, [sp, #404]                  @ 4-byte Reload
.LBB12_437:                             @   in Loop: Header=BB12_338 Depth=3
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
	beq	.LBB12_337
@ %bb.438:                              @   in Loop: Header=BB12_338 Depth=3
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
	bne	.LBB12_336
@ %bb.439:                              @   in Loop: Header=BB12_338 Depth=3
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
	b	.LBB12_337
.LBB12_440:                             @   in Loop: Header=BB12_214 Depth=1
	ldr	r8, [sp, #208]                  @ 4-byte Reload
	add	r10, sp, #464
	ldr	r11, [sp, #188]                 @ 4-byte Reload
	ldr	r5, [sp, #184]                  @ 4-byte Reload
	ldr	r9, [sp, #180]                  @ 4-byte Reload
	ldr	r7, [sp, #156]                  @ 4-byte Reload
	ldr	r0, [sp, #112]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.LBB12_213
@ %bb.441:                              @   in Loop: Header=BB12_214 Depth=1
	ldr	r4, [sp, #140]                  @ 4-byte Reload
.LBB12_442:                             @   Parent Loop BB12_214 Depth=1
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
	bne	.LBB12_442
	b	.LBB12_213
.LBB12_443:
	add	sp, sp, #788
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.LBB12_444:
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
	blt	.LBB12_206
@ %bb.445:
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
	bhi	.LBB12_447
@ %bb.446:
	movw	r1, #0
	mov	r4, #1
	movt	r1, #32772
	and	r4, r4, r1, lsr r3
	b	.LBB12_449
.LBB12_447:
	mov	r4, #0
	cmp	r3, #63
	bhi	.LBB12_449
@ %bb.448:
	sub	r1, r3, #32
	movw	r3, #15367
	movt	r3, #28
	mov	r4, #1
	and	r4, r4, r3, lsr r1
.LBB12_449:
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
	blo	.LBB12_451
@ %bb.450:
	mov	r1, #205
	mul	r1, r12, r1
	ubfx	r1, r1, #11, #5
	strb	r1, [r2, r3]
	add	r3, r7, #3
.LBB12_451:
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
	bne	.LBB12_455
@ %bb.452:
	mov	r6, #12
	ldr	r0, [sp, #456]                  @ 4-byte Reload
	strb	r6, [r2, r7]
	add	r7, r3, #3
	cmp	r0, #10
	strb	r6, [r1, #2]
	blo	.LBB12_454
@ %bb.453:
	mov	r1, #205
	mul	r1, r0, r1
	ubfx	r1, r1, #11, #5
	strb	r1, [r2, r7]
	add	r7, r3, #4
.LBB12_454:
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
.LBB12_455:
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
	b	.LBB12_457
.LBB12_456:                             @   in Loop: Header=BB12_457 Depth=1
	add	r12, r12, #1
	add	r5, r1, r5
	cmp	r7, r12
	str	r4, [lr, #128]
	beq	.LBB12_460
.LBB12_457:                             @ =>This Inner Loop Header: Depth=1
	add	lr, r8, r12, lsl #2
	add	r1, r8, r12
	mov	r4, r9
	str	r5, [lr, #64]
	ldrb	r11, [r1, #48]
	mov	r1, r10
	cmp	r11, #10
	blo	.LBB12_456
@ %bb.458:                              @   in Loop: Header=BB12_457 Depth=1
	mov	r4, r0
	mov	r1, r3
	beq	.LBB12_456
@ %bb.459:                              @   in Loop: Header=BB12_457 Depth=1
	cmp	r11, #11
	ldr	r4, [sp, #460]                  @ 4-byte Reload
	mov	r1, r2
	movne	r4, #0
	movne	r1, r6
	b	.LBB12_456
.LBB12_460:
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
	bge	.LBB12_462
@ %bb.461:
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	b	.LBB12_490
.LBB12_462:
	lsr	r4, r4, #5
	sub	r0, r0, r4
	cmp	r0, r5, lsl #2
	ldr	r5, [sp, #116]                  @ 4-byte Reload
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r10, [sp, #372]                 @ 4-byte Reload
	blt	.LBB12_206
@ %bb.463:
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
	beq	.LBB12_471
@ %bb.464:
	mul	r2, r10, r11
	cmp	r2, #4096
	bhi	.LBB12_471
@ %bb.465:
	ldr	r3, [r5, #52]
	cmp	r10, #1
	add	r0, r3, #119808
	str	r0, [sp, #356]                  @ 4-byte Spill
	add	r0, r3, #111616
	str	r0, [sp, #368]                  @ 4-byte Spill
	blt	.LBB12_488
@ %bb.466:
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
	b	.LBB12_468
.LBB12_467:                             @   in Loop: Header=BB12_468 Depth=1
	ldr	r3, [sp, #388]                  @ 4-byte Reload
	ldr	r10, [sp, #376]                 @ 4-byte Reload
	ldr	r0, [sp, #384]                  @ 4-byte Reload
	add	r3, r3, #1
	cmp	r3, r10
	str	r3, [sp, #388]                  @ 4-byte Spill
	add	r0, r0, r8
	str	r0, [sp, #384]                  @ 4-byte Spill
	beq	.LBB12_472
.LBB12_468:                             @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_470 Depth 2
	cmp	r11, #1
	blt	.LBB12_467
@ %bb.469:                              @   in Loop: Header=BB12_468 Depth=1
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
.LBB12_470:                             @   Parent Loop BB12_468 Depth=1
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
	bne	.LBB12_470
	b	.LBB12_467
.LBB12_471:
	mov	r0, #0
	str	r0, [sp, #700]
	mov	r0, #1
	str	r0, [sp, #168]                  @ 4-byte Spill
	b	.LBB12_489
.LBB12_472:
	ldr	r0, [sp, #344]                  @ 4-byte Reload
	movw	r1, #14880
	movt	r1, #1
	mov	r12, #0
	add	r9, r0, r1
	b	.LBB12_474
.LBB12_473:                             @   in Loop: Header=BB12_474 Depth=1
	ldr	r0, [sp, #392]                  @ 4-byte Reload
	add	r12, r12, #1
	cmp	r12, r10
	add	r0, r0, r8
	str	r0, [sp, #392]                  @ 4-byte Spill
	beq	.LBB12_479
.LBB12_474:                             @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_476 Depth 2
                                        @       Child Loop BB12_477 Depth 3
	cmp	r11, #1
	blt	.LBB12_473
@ %bb.475:                              @   in Loop: Header=BB12_474 Depth=1
	mul	r0, r12, r11
	ldr	r1, [sp, #356]                  @ 4-byte Reload
	mov	r6, #0
	add	r3, r1, r0, lsl #1
	ldr	r1, [sp, #392]                  @ 4-byte Reload
.LBB12_476:                             @   Parent Loop BB12_474 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB12_477 Depth 3
	mvn	r5, #22
	mov	r4, r1
	mov	r0, r9
	mov	r2, #0
.LBB12_477:                             @   Parent Loop BB12_474 Depth=1
                                        @     Parent Loop BB12_476 Depth=2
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
	blo	.LBB12_477
@ %bb.478:                              @   in Loop: Header=BB12_476 Depth=2
	add	r2, r2, #2048
	add	r0, r3, r6, lsl #1
	add	r6, r6, #1
	add	r1, r1, #2
	lsr	r2, r2, #12
	cmp	r6, r11
	strh	r2, [r0]
	bne	.LBB12_476
	b	.LBB12_473
.LBB12_479:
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
	b	.LBB12_481
.LBB12_480:                             @   in Loop: Header=BB12_481 Depth=1
	ldr	r0, [sp, #460]                  @ 4-byte Reload
	add	r2, r2, #1
	cmp	r2, r10
	add	r0, r0, r8
	str	r0, [sp, #460]                  @ 4-byte Spill
	beq	.LBB12_488
.LBB12_481:                             @ =>This Loop Header: Depth=1
                                        @     Child Loop BB12_484 Depth 2
                                        @       Child Loop BB12_486 Depth 3
	cmp	r11, #1
	blt	.LBB12_480
@ %bb.482:                              @   in Loop: Header=BB12_481 Depth=1
	mul	r0, r2, r11
	ldr	r1, [sp, #368]                  @ 4-byte Reload
	mov	r6, #0
	add	r9, r1, r0, lsl #1
	ldr	r1, [sp, #460]                  @ 4-byte Reload
	b	.LBB12_484
.LBB12_483:                             @   in Loop: Header=BB12_484 Depth=2
	add	r3, r3, #32768
	add	r0, r9, r6, lsl #1
	add	r6, r6, #1
	add	r1, r1, #2
	lsr	r3, r3, #16
	cmp	r6, r11
	strh	r3, [r0]
	beq	.LBB12_480
.LBB12_484:                             @   Parent Loop BB12_481 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB12_486 Depth 3
	mvn	r4, #22
	mov	r0, r1
	mov	r5, lr
	mov	r3, #0
	b	.LBB12_486
.LBB12_485:                             @   in Loop: Header=BB12_486 Depth=3
	add	r0, r0, r8
	add	r5, r5, #4
	adds	r4, r4, #1
	bhs	.LBB12_483
.LBB12_486:                             @   Parent Loop BB12_481 Depth=1
                                        @     Parent Loop BB12_484 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r7, r2, r4
	adds	r7, r7, #12
	bmi	.LBB12_485
@ %bb.487:                              @   in Loop: Header=BB12_486 Depth=3
	cmp	r7, r10
	ldrhlt	r7, [r0]
	ldrlt	r12, [r5]
	mlalt	r3, r12, r7, r3
	b	.LBB12_485
.LBB12_488:
	ldr	r0, [sp, #356]                  @ 4-byte Reload
	str	r0, [sp, #716]
	ldr	r0, [sp, #368]                  @ 4-byte Reload
	str	r0, [sp, #708]
	mov	r0, #1
	str	r0, [sp, #168]                  @ 4-byte Spill
	ldr	r5, [sp, #116]                  @ 4-byte Reload
.LBB12_489:
	ldr	r6, [sp, #308]                  @ 4-byte Reload
	ldr	r9, [sp, #236]                  @ 4-byte Reload
.LBB12_490:
	ldr	r10, [sp, #372]                 @ 4-byte Reload
	b	.LBB12_206
.Lfunc_end12:
	.size	process, .Lfunc_end12-process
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
	bhs	.LBB13_32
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
	b	.LBB13_3
.LBB13_2:                               @   in Loop: Header=BB13_3 Depth=1
	ldr	r5, [sp, #44]                   @ 4-byte Reload
	ldr	r6, [sp, #28]                   @ 4-byte Reload
	add	r5, r5, #128
	cmp	r6, r4
	bhs	.LBB13_32
.LBB13_3:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB13_6 Depth 2
                                        @     Child Loop BB13_10 Depth 2
                                        @     Child Loop BB13_13 Depth 2
                                        @     Child Loop BB13_17 Depth 2
                                        @     Child Loop BB13_20 Depth 2
                                        @     Child Loop BB13_24 Depth 2
                                        @     Child Loop BB13_27 Depth 2
                                        @     Child Loop BB13_31 Depth 2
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
	beq	.LBB13_18
@ %bb.4:                                @   in Loop: Header=BB13_3 Depth=1
	mov	r7, r12
	cmp	r0, lr
	bhi	.LBB13_8
@ %bb.5:                                @   in Loop: Header=BB13_3 Depth=1
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	uxtab	r0, r2, r0
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	add	r11, r2, r0
	mov	r2, #0
.LBB13_6:                               @   Parent Loop BB13_3 Depth=1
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
	bls	.LBB13_6
@ %bb.7:                                @   in Loop: Header=BB13_3 Depth=1
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	ldr	r11, [sp]                       @ 4-byte Reload
.LBB13_8:                               @   in Loop: Header=BB13_3 Depth=1
	cmp	r7, lr
	bhs	.LBB13_11
@ %bb.9:                                @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_10:                              @   Parent Loop BB13_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r0], #1
	adds	r2, r2, #1
	ldrb	r6, [r5]
	add	r4, r1, r4, lsl #8
	ldrb	r4, [r4, r6]
	strb	r4, [r5], #1
	blo	.LBB13_10
.LBB13_11:                              @   in Loop: Header=BB13_3 Depth=1
	ldr	r8, [r11, #12]
	add	r0, lr, #4
	mov	r4, r3
	cmp	r0, r3
	bhi	.LBB13_15
@ %bb.12:                               @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_13:                              @   Parent Loop BB13_3 Depth=1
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
	bls	.LBB13_13
@ %bb.14:                               @   in Loop: Header=BB13_3 Depth=1
	sub	lr, r0, #2
	mov	r4, r3
.LBB13_15:                              @   in Loop: Header=BB13_3 Depth=1
	cmp	lr, r4
	ldr	r4, [sp, #84]
	bhs	.LBB13_2
@ %bb.16:                               @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_17:                              @   Parent Loop BB13_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r0], #1
	adds	r2, r2, #1
	ldrb	r6, [r7]
	add	r1, r8, r1, lsl #8
	ldrb	r1, [r1, r6]
	strb	r1, [r7], #1
	blo	.LBB13_17
	b	.LBB13_2
.LBB13_18:                              @   in Loop: Header=BB13_3 Depth=1
	mov	r2, r12
	cmp	r0, lr
	bhi	.LBB13_22
@ %bb.19:                               @   in Loop: Header=BB13_3 Depth=1
	ldr	r0, [sp, #36]                   @ 4-byte Reload
	mov	r11, #0
	ldr	r1, [sp, #32]                   @ 4-byte Reload
	uxtab	r0, r1, r0
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r10, r1, r0
.LBB13_20:                              @   Parent Loop BB13_3 Depth=1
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
	bls	.LBB13_20
@ %bb.21:                               @   in Loop: Header=BB13_3 Depth=1
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	mov	r7, r3
	ldr	r11, [sp]                       @ 4-byte Reload
.LBB13_22:                              @   in Loop: Header=BB13_3 Depth=1
	cmp	r2, lr
	bhs	.LBB13_25
@ %bb.23:                               @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_24:                              @   Parent Loop BB13_3 Depth=1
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
	blo	.LBB13_24
.LBB13_25:                              @   in Loop: Header=BB13_3 Depth=1
	add	r0, lr, #4
	cmp	r0, r7
	bhi	.LBB13_29
@ %bb.26:                               @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_27:                              @   Parent Loop BB13_3 Depth=1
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
	bls	.LBB13_27
@ %bb.28:                               @   in Loop: Header=BB13_3 Depth=1
	sub	lr, r0, #2
	mov	r7, r3
.LBB13_29:                              @   in Loop: Header=BB13_3 Depth=1
	ldr	r4, [sp, #84]
	cmp	lr, r7
	bhs	.LBB13_2
@ %bb.30:                               @   in Loop: Header=BB13_3 Depth=1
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
.LBB13_31:                              @   Parent Loop BB13_3 Depth=1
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
	blo	.LBB13_31
	b	.LBB13_2
.LBB13_32:
	add	sp, sp, #48
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end13:
	.size	grain_span, .Lfunc_end13-grain_span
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
	beq	.LBB14_45
@ %bb.1:
	ldr	r8, [sp, #96]
	mov	r3, #0
	ldr	lr, [sp, #76]
	mov	r11, r2
	ldr	r4, [sp, #68]
	mov	r7, #0
	b	.LBB14_3
.LBB14_2:                               @   in Loop: Header=BB14_3 Depth=1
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
	beq	.LBB14_17
.LBB14_3:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_4 Depth 2
                                        @     Child Loop BB14_8 Depth 2
                                        @       Child Loop BB14_11 Depth 3
                                        @         Child Loop BB14_13 Depth 4
                                        @     Child Loop BB14_16 Depth 2
	mla	r2, r7, lr, lr
	ldr	r0, [sp, #72]
	str	r11, [sp, #12]                  @ 4-byte Spill
	cmp	r2, r0
	movhs	r2, r0
	mov	r0, r8
	str	r2, [sp, #28]                   @ 4-byte Spill
	mov	r2, r10
	cmp	r10, #0
	beq	.LBB14_5
.LBB14_4:                               @   Parent Loop BB14_3 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	strh	r3, [r0], #2
	subs	r2, r2, #1
	bne	.LBB14_4
.LBB14_5:                               @   in Loop: Header=BB14_3 Depth=1
	mul	r2, r7, lr
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	str	r7, [sp, #8]                    @ 4-byte Spill
	str	r2, [sp, #16]                   @ 4-byte Spill
	cmp	r0, r2
	bls	.LBB14_14
@ %bb.6:                                @   in Loop: Header=BB14_3 Depth=1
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
	b	.LBB14_8
.LBB14_7:                               @   in Loop: Header=BB14_8 Depth=2
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	add	r3, r3, #2
	add	r0, r0, r2
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	cmp	r3, r2
	bhs	.LBB14_14
.LBB14_8:                               @   Parent Loop BB14_3 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB14_11 Depth 3
                                        @         Child Loop BB14_13 Depth 4
	cmp	r10, #0
	beq	.LBB14_7
@ %bb.9:                                @   in Loop: Header=BB14_8 Depth=2
	mov	r2, #0
	mov	r11, r0
	b	.LBB14_11
.LBB14_10:                              @   in Loop: Header=BB14_11 Depth=3
	add	r6, r8, r2, lsl #1
	add	r2, r2, #1
	add	r11, r11, lr
	cmp	r2, r10
	ldrh	r5, [r6]
	add	r7, r5, r7
	strh	r7, [r6]
	beq	.LBB14_7
.LBB14_11:                              @   Parent Loop BB14_3 Depth=1
                                        @     Parent Loop BB14_8 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB14_13 Depth 4
	mla	r12, r2, lr, lr
	mov	r7, #0
	mul	r6, r2, lr
	cmp	r12, r4
	movhs	r12, r4
	cmp	r6, r12
	bhs	.LBB14_10
@ %bb.12:                               @   in Loop: Header=BB14_11 Depth=3
	mov	r9, r11
.LBB14_13:                              @   Parent Loop BB14_3 Depth=1
                                        @     Parent Loop BB14_8 Depth=2
                                        @       Parent Loop BB14_11 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r5, [r9], #2
	add	r6, r6, #2
	cmp	r6, r12
	ldrb	r5, [r1, r5]
	add	r7, r7, r5
	blo	.LBB14_13
	b	.LBB14_10
.LBB14_14:                              @   in Loop: Header=BB14_3 Depth=1
	ldr	r11, [sp, #12]                  @ 4-byte Reload
	cmp	r10, #0
	beq	.LBB14_2
@ %bb.15:                               @   in Loop: Header=BB14_3 Depth=1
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
.LBB14_16:                              @   Parent Loop BB14_3 Depth=1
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
	bne	.LBB14_16
	b	.LBB14_2
.LBB14_17:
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
	b	.LBB14_19
.LBB14_18:                              @   in Loop: Header=BB14_19 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB14_26
.LBB14_19:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_21 Depth 2
                                        @     Child Loop BB14_23 Depth 2
                                        @     Child Loop BB14_25 Depth 2
	cmp	r10, #0
	beq	.LBB14_18
@ %bb.20:                               @   in Loop: Header=BB14_19 Depth=1
	mov	r6, #0
.LBB14_21:                              @   Parent Loop BB14_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r7, r6]
	strb	r2, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB14_21
@ %bb.22:                               @   in Loop: Header=BB14_19 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB14_23:                              @   Parent Loop BB14_19 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB14_23
@ %bb.24:                               @   in Loop: Header=BB14_19 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB14_25:                              @   Parent Loop BB14_19 Depth=1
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
	bne	.LBB14_25
	b	.LBB14_18
.LBB14_26:
	ldr	r7, [sp, #92]
	add	r9, lr, #1
	mov	r11, #0
	b	.LBB14_28
.LBB14_27:                              @   in Loop: Header=BB14_28 Depth=1
	add	r7, r7, r10
	add	r11, r11, #1
	ldr	r2, [sp, #84]
	cmp	r11, r2
	beq	.LBB14_35
.LBB14_28:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_30 Depth 2
                                        @     Child Loop BB14_32 Depth 2
                                        @     Child Loop BB14_34 Depth 2
	cmp	r10, #0
	beq	.LBB14_27
@ %bb.29:                               @   in Loop: Header=BB14_28 Depth=1
	mov	r6, #0
.LBB14_30:                              @   Parent Loop BB14_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7, r6]
	strb	r5, [r3, r6]
	add	r6, r6, #1
	cmp	r10, r6
	bne	.LBB14_30
@ %bb.31:                               @   in Loop: Header=BB14_28 Depth=1
	mov	r5, #0
	mov	r6, r3
	mov	r4, r9
.LBB14_32:                              @   Parent Loop BB14_28 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r4, r4, #1
	add	r5, r5, r2
	bne	.LBB14_32
@ %bb.33:                               @   in Loop: Header=BB14_28 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
.LBB14_34:                              @   Parent Loop BB14_28 Depth=1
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
	bne	.LBB14_34
	b	.LBB14_27
.LBB14_35:
	ldr	r4, [sp, #92]
	add	lr, lr, #1
	ldr	r11, [sp, #84]
	mov	r9, #0
	b	.LBB14_37
.LBB14_36:                              @   in Loop: Header=BB14_37 Depth=1
	add	r9, r9, #1
	add	r4, r4, r10
	cmp	r9, r11
	beq	.LBB14_44
.LBB14_37:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_39 Depth 2
                                        @     Child Loop BB14_41 Depth 2
                                        @     Child Loop BB14_43 Depth 2
	cmp	r10, #0
	beq	.LBB14_36
@ %bb.38:                               @   in Loop: Header=BB14_37 Depth=1
	mov	r7, #0
.LBB14_39:                              @   Parent Loop BB14_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r4, r7]
	strb	r2, [r3, r7]
	add	r7, r7, #1
	cmp	r10, r7
	bne	.LBB14_39
@ %bb.40:                               @   in Loop: Header=BB14_37 Depth=1
	mov	r7, #0
	mov	r6, r3
	mov	r5, lr
.LBB14_41:                              @   Parent Loop BB14_37 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r2, [r6], #1
	subs	r5, r5, #1
	add	r7, r7, r2
	bne	.LBB14_41
@ %bb.42:                               @   in Loop: Header=BB14_37 Depth=1
	ldr	r6, [sp, #88]
	mov	r5, #0
.LBB14_43:                              @   Parent Loop BB14_37 Depth=1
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
	bne	.LBB14_43
	b	.LBB14_36
.LBB14_44:
	sub	r7, r11, #1
	ldr	r2, [sp, #92]
	cmp	r6, r7
	movlo	r7, r6
	cmp	r10, #0
	bne	.LBB14_47
	b	.LBB14_74
.LBB14_45:
	cmp	r10, #0
	beq	.LBB14_74
@ %bb.46:
	mov	r0, #1
	add	r1, r6, #1
	orr	r0, r0, r6, lsl #1
	mov	r7, r6
.LBB14_47:
	add	r12, r3, r1
	sub	r8, r3, r6
	add	r9, r7, #1
	mov	lr, r2
	mov	r11, #0
	str	r7, [sp, #28]                   @ 4-byte Spill
	b	.LBB14_49
.LBB14_48:                              @   in Loop: Header=BB14_49 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB14_56
.LBB14_49:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_51 Depth 2
                                        @     Child Loop BB14_53 Depth 2
                                        @     Child Loop BB14_55 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB14_48
@ %bb.50:                               @   in Loop: Header=BB14_49 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB14_51:                              @   Parent Loop BB14_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB14_51
@ %bb.52:                               @   in Loop: Header=BB14_49 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB14_53:                              @   Parent Loop BB14_49 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB14_53
@ %bb.54:                               @   in Loop: Header=BB14_49 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB14_55:                              @   Parent Loop BB14_49 Depth=1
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
	bne	.LBB14_55
	b	.LBB14_48
.LBB14_56:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r11, #0
	ldr	lr, [sp, #92]
	add	r9, r2, #1
	b	.LBB14_58
.LBB14_57:                              @   in Loop: Header=BB14_58 Depth=1
	add	r11, r11, #1
	add	lr, lr, #1
	cmp	r11, r10
	beq	.LBB14_65
.LBB14_58:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_60 Depth 2
                                        @     Child Loop BB14_62 Depth 2
                                        @     Child Loop BB14_64 Depth 2
	ldr	r2, [sp, #84]
	cmp	r2, #0
	beq	.LBB14_57
@ %bb.59:                               @   in Loop: Header=BB14_58 Depth=1
	mov	r7, #0
	mov	r6, lr
.LBB14_60:                              @   Parent Loop BB14_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB14_60
@ %bb.61:                               @   in Loop: Header=BB14_58 Depth=1
	mov	r5, #0
	mov	r7, r3
	mov	r6, r9
.LBB14_62:                              @   Parent Loop BB14_58 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r4, [r7], #1
	subs	r6, r6, #1
	add	r5, r5, r4
	bne	.LBB14_62
@ %bb.63:                               @   in Loop: Header=BB14_58 Depth=1
	ldr	r6, [sp, #88]
	mov	r4, #0
	ldr	r2, [sp, #84]
	mov	r7, lr
.LBB14_64:                              @   Parent Loop BB14_58 Depth=1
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
	bne	.LBB14_64
	b	.LBB14_57
.LBB14_65:
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	mov	r9, #0
	ldr	r11, [sp, #92]
	add	lr, r2, #1
	ldr	r2, [sp, #84]
	b	.LBB14_67
.LBB14_66:                              @   in Loop: Header=BB14_67 Depth=1
	add	r9, r9, #1
	add	r11, r11, #1
	cmp	r9, r10
	beq	.LBB14_74
.LBB14_67:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB14_69 Depth 2
                                        @     Child Loop BB14_71 Depth 2
                                        @     Child Loop BB14_73 Depth 2
	cmp	r2, #0
	beq	.LBB14_66
@ %bb.68:                               @   in Loop: Header=BB14_67 Depth=1
	mov	r7, #0
	mov	r6, r11
.LBB14_69:                              @   Parent Loop BB14_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r6], r10
	strb	r5, [r3, r7]
	add	r7, r7, #1
	cmp	r2, r7
	bne	.LBB14_69
@ %bb.70:                               @   in Loop: Header=BB14_67 Depth=1
	mov	r4, #0
	mov	r7, r3
	mov	r6, lr
.LBB14_71:                              @   Parent Loop BB14_67 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r7], #1
	subs	r6, r6, #1
	add	r4, r4, r5
	bne	.LBB14_71
@ %bb.72:                               @   in Loop: Header=BB14_67 Depth=1
	ldr	r6, [sp, #88]
	mov	r7, #0
	mov	r5, r11
.LBB14_73:                              @   Parent Loop BB14_67 Depth=1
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
	bne	.LBB14_73
	b	.LBB14_66
.LBB14_74:
	add	sp, sp, #32
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end14:
	.size	hl_map, .Lfunc_end14-hl_map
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
	ble	.LBB15_33
@ %bb.1:
	ldr	r7, [r0]
	str	r7, [sp, #40]                   @ 4-byte Spill
	add	r7, r7, lr
	cmp	r12, r7
	bge	.LBB15_33
@ %bb.2:
	ldr	r3, [r0, #44]
	cmp	r3, #0
	beq	.LBB15_33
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
	b	.LBB15_6
.LBB15_4:                               @   in Loop: Header=BB15_6 Depth=1
	mov	r2, r9
.LBB15_5:                               @   in Loop: Header=BB15_6 Depth=1
	add	r1, r1, #1
	cmp	r3, r1
	beq	.LBB15_33
.LBB15_6:                               @ =>This Inner Loop Header: Depth=1
	mov	r9, r2
	add	r2, r0, r1, lsl #2
	ldr	r5, [r2, #64]
	sub	r6, r5, lr
	cmp	r7, r6
	blt	.LBB15_32
@ %bb.7:                                @   in Loop: Header=BB15_6 Depth=1
	add	r6, r0, r1
	ldrb	r4, [r6, #48]
	cmp	r4, #12
	beq	.LBB15_4
@ %bb.8:                                @   in Loop: Header=BB15_6 Depth=1
	ldr	r2, [r2, #128]
	add	r6, r5, lr
	add	r2, r6, r2
	cmp	r7, r2
	bgt	.LBB15_4
@ %bb.9:                                @   in Loop: Header=BB15_6 Depth=1
	cmp	r4, #9
	bhi	.LBB15_14
@ %bb.10:                               @   in Loop: Header=BB15_6 Depth=1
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
	movw	r2, :lower16:(SEG7-(.LPC15_0+8))
	movt	r2, :upper16:(SEG7-(.LPC15_0+8))
.LPC15_0:
	add	r2, pc, r2
	ldrb	r8, [r2, r4]
	mvn	r2, #-1073741824
	tst	r8, #1
	beq	.LBB15_12
@ %bb.11:                               @   in Loop: Header=BB15_6 Depth=1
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
.LBB15_12:                              @   in Loop: Header=BB15_6 Depth=1
	tst	r8, #2
	bne	.LBB15_17
@ %bb.13:                               @   in Loop: Header=BB15_6 Depth=1
	mov	r3, #0
	mov	r11, r2
	b	.LBB15_18
.LBB15_14:                              @   in Loop: Header=BB15_6 Depth=1
	cmp	r4, #11
	beq	.LBB15_30
@ %bb.15:                               @   in Loop: Header=BB15_6 Depth=1
	mvn	r2, #-1073741824
	cmp	r4, #10
	bne	.LBB15_31
@ %bb.16:                               @   in Loop: Header=BB15_6 Depth=1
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
	b	.LBB15_31
.LBB15_17:                              @   in Loop: Header=BB15_6 Depth=1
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
.LBB15_18:                              @   in Loop: Header=BB15_6 Depth=1
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	tst	r8, #4
	sub	r2, r2, r10
	str	r2, [sp, #12]                   @ 4-byte Spill
	bne	.LBB15_20
@ %bb.19:                               @   in Loop: Header=BB15_6 Depth=1
	mov	r5, r11
	b	.LBB15_21
.LBB15_20:                              @   in Loop: Header=BB15_6 Depth=1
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
.LBB15_21:                              @   in Loop: Header=BB15_6 Depth=1
	mov	r11, #0
	tst	r8, #8
	bne	.LBB15_26
@ %bb.22:                               @   in Loop: Header=BB15_6 Depth=1
	mov	r2, r5
	tst	r8, #16
	beq	.LBB15_27
.LBB15_23:                              @   in Loop: Header=BB15_6 Depth=1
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
	beq	.LBB15_28
.LBB15_24:                              @   in Loop: Header=BB15_6 Depth=1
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
	beq	.LBB15_29
.LBB15_25:                              @   in Loop: Header=BB15_6 Depth=1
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
	b	.LBB15_31
.LBB15_26:                              @   in Loop: Header=BB15_6 Depth=1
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
	bne	.LBB15_23
.LBB15_27:                              @   in Loop: Header=BB15_6 Depth=1
	mov	r4, r2
	tst	r8, #32
	bne	.LBB15_24
.LBB15_28:                              @   in Loop: Header=BB15_6 Depth=1
	mov	r5, r4
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	tst	r8, #64
	bne	.LBB15_25
.LBB15_29:                              @   in Loop: Header=BB15_6 Depth=1
	mov	r2, r5
	b	.LBB15_31
.LBB15_30:                              @   in Loop: Header=BB15_6 Depth=1
	ldr	r6, [r0, #40]
	sub	r2, r7, r5
	ldr	r4, [sp]                        @ 4-byte Reload
	add	r6, r6, r6, lsr #31
	asr	r6, r6, #1
	subs	r2, r2, r6
	rsbmi	r2, r2, #0
	add	r2, r2, r4
.LBB15_31:                              @   in Loop: Header=BB15_6 Depth=1
	cmp	r9, r2
	movlt	r2, r9
	b	.LBB15_5
.LBB15_32:
	mov	r2, r9
.LBB15_33:
	mov	r0, r2
	add	sp, sp, #44
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end15:
	.size	run_e, .Lfunc_end15-run_e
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
	ble	.LBB16_107
@ %bb.1:
	ldr	r1, [r0]
	add	r1, r1, r5
	cmp	r7, r1
	bge	.LBB16_107
@ %bb.2:
	ldr	r1, [r0, #44]
	str	r2, [sp, #36]                   @ 4-byte Spill
	cmp	r1, #0
	beq	.LBB16_107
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
	b	.LBB16_6
.LBB16_4:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r0, [sp, #12]                   @ 4-byte Reload
.LBB16_5:                               @   in Loop: Header=BB16_6 Depth=1
	add	lr, lr, #1
	ldr	r1, [r0, #44]
	cmp	lr, r1
	bhs	.LBB16_107
.LBB16_6:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB16_19 Depth 2
                                        @     Child Loop BB16_24 Depth 2
                                        @     Child Loop BB16_101 Depth 2
                                        @     Child Loop BB16_11 Depth 2
                                        @     Child Loop BB16_36 Depth 2
                                        @     Child Loop BB16_52 Depth 2
                                        @     Child Loop BB16_47 Depth 2
                                        @     Child Loop BB16_64 Depth 2
                                        @     Child Loop BB16_80 Depth 2
                                        @     Child Loop BB16_90 Depth 2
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
	bhi	.LBB16_14
@ %bb.7:                                @   in Loop: Header=BB16_6 Depth=1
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
	movw	r0, :lower16:(SEG7-(.LPC16_0+8))
	sub	r2, r10, r2
	movt	r0, :upper16:(SEG7-(.LPC16_0+8))
	str	r4, [sp, #40]                   @ 4-byte Spill
.LPC16_0:
	add	r0, pc, r0
	str	r11, [sp, #52]                  @ 4-byte Spill
	str	r2, [sp, #16]                   @ 4-byte Spill
	ldrb	r3, [r0, r3]
	str	r3, [sp, #56]                   @ 4-byte Spill
	tst	r3, #1
	beq	.LBB16_32
@ %bb.8:                                @   in Loop: Header=BB16_6 Depth=1
	subs	r11, r7, r4
	rsbmi	r11, r11, #0
	cmp	r11, r5
	bge	.LBB16_27
@ %bb.9:                                @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	mov	r0, #0
	cmp	r1, #0
	beq	.LBB16_31
@ %bb.10:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r1, r1, lsl #2
	ldr	r2, [sp, #4]                    @ 4-byte Reload
	str	r9, [sp]                        @ 4-byte Spill
	add	r9, r2, r0, lsl #2
	mov	r0, r1
.LBB16_11:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r3, r9
	ldr	r12, [r3], #20
	cmp	r12, r8
	ble	.LBB16_29
@ %bb.12:                               @   in Loop: Header=BB16_11 Depth=2
	mov	r1, r9
	sub	r9, r9, #20
	subs	r0, r0, #1
	ldm	r1, {r2, r4, r5, r6, r7}
	stm	r3, {r2, r4, r5, r6, r7}
	bne	.LBB16_11
@ %bb.13:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB16_30
.LBB16_14:                              @   in Loop: Header=BB16_6 Depth=1
	cmp	r3, #11
	beq	.LBB16_21
@ %bb.15:                               @   in Loop: Header=BB16_6 Depth=1
	cmp	r3, #10
	bne	.LBB16_5
@ %bb.16:                               @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_5
@ %bb.17:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r2, [r0, #36]
	sub	r3, r7, r12
	ldr	r1, [r0, #32]
	mov	r12, #0
	cmp	r4, #0
	mul	r0, r3, r2
	add	r1, r1, r6
	sub	r8, r1, r0, asr #16
	beq	.LBB16_105
@ %bb.18:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	str	r11, [sp, #52]                  @ 4-byte Spill
	mov	r11, r4
	add	r3, r1, r0, lsl #2
	mov	r10, r4
.LBB16_19:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB16_103
@ %bb.20:                               @   in Loop: Header=BB16_19 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r10, r10, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB16_19
	b	.LBB16_104
.LBB16_21:                              @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_28
@ %bb.22:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r0, #0
	cmp	r12, #0
	str	r11, [sp, #52]                  @ 4-byte Spill
	beq	.LBB16_96
@ %bb.23:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r12, r12, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r12
	add	r4, r1, r0, lsl #2
.LBB16_24:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r4
	ldr	r7, [r1], #20
	cmp	r7, r8
	ble	.LBB16_95
@ %bb.25:                               @   in Loop: Header=BB16_24 Depth=2
	mov	r3, r4
	sub	r4, r4, #20
	subs	r11, r11, #1
	ldm	r3, {r0, r2, r5, r6, r7}
	stm	r1, {r0, r2, r5, r6, r7}
	bne	.LBB16_24
@ %bb.26:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB16_97
.LBB16_27:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	b	.LBB16_32
.LBB16_28:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r4, r12
	b	.LBB16_98
.LBB16_29:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
.LBB16_30:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	ldr	r9, [sp]                        @ 4-byte Reload
.LBB16_31:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_32:                              @   in Loop: Header=BB16_6 Depth=1
	add	r0, r9, r9, lsr #31
	str	r0, [sp, #8]                    @ 4-byte Spill
	tst	r3, #2
	asr	r6, r0, #1
	str	r6, [sp, #44]                   @ 4-byte Spill
	beq	.LBB16_42
@ %bb.33:                               @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_39
@ %bb.34:                               @   in Loop: Header=BB16_6 Depth=1
	str	r9, [sp]                        @ 4-byte Spill
	mov	r0, #0
	ldr	r9, [sp, #72]                   @ 4-byte Reload
	cmp	r9, #0
	beq	.LBB16_41
@ %bb.35:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r9, r9, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	add	r3, r1, r0, lsl #2
.LBB16_36:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r10
	ble	.LBB16_40
@ %bb.37:                               @   in Loop: Header=BB16_36 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r9, r9, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB16_36
@ %bb.38:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r0, #0
	b	.LBB16_41
.LBB16_39:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	b	.LBB16_42
.LBB16_40:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r0, r9
.LBB16_41:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_42:                              @   in Loop: Header=BB16_6 Depth=1
	sub	r12, r9, r4
	tst	r3, #4
	bne	.LBB16_49
@ %bb.43:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	tst	r3, #8
	beq	.LBB16_70
.LBB16_44:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	subs	r9, r0, r12
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	rsbmi	r9, r9, #0
	cmp	r9, r0
	bge	.LBB16_60
@ %bb.45:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r10, #0
	cmp	r4, #0
	str	r4, [sp, #72]                   @ 4-byte Spill
	beq	.LBB16_56
@ %bb.46:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	add	r3, r1, r0, lsl #2
.LBB16_47:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB16_57
@ %bb.48:                               @   in Loop: Header=BB16_47 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r11, r11, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB16_47
	b	.LBB16_58
.LBB16_49:                              @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_55
@ %bb.50:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r11, [sp, #72]                  @ 4-byte Reload
	mov	r0, #0
	cmp	r11, #0
	beq	.LBB16_67
@ %bb.51:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r11, r11, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	add	r5, r1, r0, lsl #2
.LBB16_52:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r7, [r1], #20
	cmp	r7, r10
	ble	.LBB16_66
@ %bb.53:                               @   in Loop: Header=BB16_52 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r11, r11, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB16_52
@ %bb.54:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	mov	r0, #0
	b	.LBB16_68
.LBB16_55:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	b	.LBB16_69
.LBB16_56:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	b	.LBB16_59
.LBB16_57:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r10, r11
.LBB16_58:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB16_59:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_60:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
	tst	r3, #16
	beq	.LBB16_71
.LBB16_61:                              @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_75
@ %bb.62:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB16_74
@ %bb.63:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB16_64:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	r7, [r1], #20
	cmp	r7, r0
	ble	.LBB16_72
@ %bb.65:                               @   in Loop: Header=BB16_64 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB16_64
	b	.LBB16_73
.LBB16_66:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r0, r11
.LBB16_67:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
.LBB16_68:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_69:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
	tst	r3, #8
	bne	.LBB16_44
.LBB16_70:                              @   in Loop: Header=BB16_6 Depth=1
	tst	r3, #16
	bne	.LBB16_61
.LBB16_71:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r7, [sp, #60]                   @ 4-byte Reload
	ldr	r5, [sp, #64]                   @ 4-byte Reload
	b	.LBB16_76
.LBB16_72:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r12, r10
.LBB16_73:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB16_74:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_75:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	ldr	r6, [sp, #44]                   @ 4-byte Reload
.LBB16_76:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	tst	r3, #32
	beq	.LBB16_86
@ %bb.77:                               @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_85
@ %bb.78:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB16_84
@ %bb.79:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB16_80:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	ldr	r7, [r1], #20
	cmp	r7, r0
	ble	.LBB16_82
@ %bb.81:                               @   in Loop: Header=BB16_80 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB16_80
	b	.LBB16_83
.LBB16_82:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r12, r10
.LBB16_83:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB16_84:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_85:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r3, [sp, #56]                   @ 4-byte Reload
.LBB16_86:                              @   in Loop: Header=BB16_6 Depth=1
	tst	r3, #64
	beq	.LBB16_4
@ %bb.87:                               @   in Loop: Header=BB16_6 Depth=1
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	sub	r9, r7, r0, asr #1
	cmp	r9, #0
	rsbmi	r9, r9, #0
	cmp	r9, r5
	bge	.LBB16_4
@ %bb.88:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB16_92
@ %bb.89:                               @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	mov	r11, r4
	mov	r10, r4
	add	r5, r1, r0, lsl #2
.LBB16_90:                              @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r5
	ldr	r7, [r1], #20
	cmp	r7, r8
	ble	.LBB16_93
@ %bb.91:                               @   in Loop: Header=BB16_90 Depth=2
	mov	r3, r5
	sub	r5, r5, #20
	subs	r10, r10, #1
	ldm	r3, {r0, r2, r4, r6, r7}
	stm	r1, {r0, r2, r4, r6, r7}
	bne	.LBB16_90
	b	.LBB16_94
.LBB16_92:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	b	.LBB16_106
.LBB16_93:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r12, r10
.LBB16_94:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	b	.LBB16_106
.LBB16_95:                              @   in Loop: Header=BB16_6 Depth=1
	mov	r0, r11
.LBB16_96:                              @   in Loop: Header=BB16_6 Depth=1
	ldr	r1, [sp, #36]                   @ 4-byte Reload
.LBB16_97:                              @   in Loop: Header=BB16_6 Depth=1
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
.LBB16_98:                              @   in Loop: Header=BB16_6 Depth=1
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
	bge	.LBB16_4
@ %bb.99:                               @   in Loop: Header=BB16_6 Depth=1
	mov	r12, #0
	cmp	r4, #0
	beq	.LBB16_105
@ %bb.100:                              @   in Loop: Header=BB16_6 Depth=1
	add	r0, r4, r4, lsl #2
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	str	r11, [sp, #52]                  @ 4-byte Spill
	mov	r11, r4
	add	r3, r1, r0, lsl #2
	mov	r10, r4
.LBB16_101:                             @   Parent Loop BB16_6 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r1, r3
	ldr	r2, [r1], #20
	cmp	r2, r8
	ble	.LBB16_103
@ %bb.102:                              @   in Loop: Header=BB16_101 Depth=2
	mov	r2, r3
	sub	r3, r3, #20
	subs	r10, r10, #1
	ldm	r2, {r0, r4, r5, r6, r7}
	stm	r1, {r0, r4, r5, r6, r7}
	bne	.LBB16_101
	b	.LBB16_104
.LBB16_103:                             @   in Loop: Header=BB16_6 Depth=1
	mov	r12, r10
.LBB16_104:                             @   in Loop: Header=BB16_6 Depth=1
	mov	r4, r11
	ldr	r11, [sp, #52]                  @ 4-byte Reload
.LBB16_105:                             @   in Loop: Header=BB16_6 Depth=1
	mov	r2, r8
.LBB16_106:                             @   in Loop: Header=BB16_6 Depth=1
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
	b	.LBB16_5
.LBB16_107:
	mov	r0, r4
	add	sp, sp, #80
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end16:
	.size	seg_row, .Lfunc_end16-seg_row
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
	bge	.LBB17_2
@ %bb.1:
	ldr	r5, [r12]
	lsl	r6, r6, #10
	sdiv	r6, r6, r5
	movw	r5, #9760
	add	r6, r1, r6, lsl #1
	movt	r5, #1
	ldrh	r4, [r6, r5]
.LBB17_2:
	orrs	r6, r4, r7
	beq	.LBB17_7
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
	movw	r9, :lower16:(GAIN_H-(.LPC17_0+8))
	movt	r9, :upper16:(GAIN_H-(.LPC17_0+8))
	smulbb	r2, r3, r2
.LPC17_0:
	add	r9, pc, r9
	add	r2, lr, r2, asr #5
	mul	r8, r2, r7
	beq	.LBB17_5
@ %bb.4:
	ldr	r7, [r12, #232]
	b	.LBB17_6
.LBB17_5:
	ldr	r7, [r12, #232]
	add	r6, r7, r7, lsl #1
	ldr	r6, [r9, r6, lsl #2]
	mul	r6, r8, r6
	cmp	r6, #1048576
	blo	.LBB17_7
.LBB17_6:
	mov	r0, #22
	ldr	r6, [sp, #52]
	smulbb	r0, r3, r0
	add	r3, r7, r7, lsl #1
	ldr	r11, [sp, #44]
	add	r0, lr, r0, asr #5
	mul	lr, r0, r4
	movw	r0, :lower16:(GAIN_C-(.LPC17_1+8))
	movt	r0, :upper16:(GAIN_C-(.LPC17_1+8))
.LPC17_1:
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
.LBB17_7:
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lfunc_end17:
	.size	px_light, .Lfunc_end17-px_light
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

