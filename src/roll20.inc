@ 由 tools/build_c13.py 从 src/roll20.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	roll_clear                      @ -- Begin function roll_clear
	.p2align	2
	.type	roll_clear,%function
roll_clear:                             @ @roll_clear
@ %bb.0:
	push	{r4, r5, r11, lr}
	add	lr, r0, #28
	lsl	r12, r1, #2
	mov	r2, #0
	mov	r3, #0
.Lr20BB0_1:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_2 Depth 2
	mvn	r4, #7
	mov	r5, lr
.Lr20BB0_2:                                @   Parent Loop BB0_1 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r4, r4, #8
	str	r2, [r5]
	str	r2, [r5, #-4]
	cmp	r4, #712
	str	r2, [r5, #-8]
	str	r2, [r5, #-12]
	str	r2, [r5, #-16]
	str	r2, [r5, #-20]
	str	r2, [r5, #-24]
	str	r2, [r5, #-28]
	add	r5, r5, #32
	blo	.Lr20BB0_2
@ %bb.3:                                @   in Loop: Header=BB0_1 Depth=1
	add	r3, r3, #1
	add	lr, lr, r12
	cmp	r3, #106
	bne	.Lr20BB0_1
@ %bb.4:
	mov	r2, #1504
	mov	r3, #0
	mla	r0, r1, r2, r0
	mov	r1, #376
	add	r5, r0, #28
.Lr20BB0_5:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_6 Depth 2
	mvn	r2, #7
	mov	r0, r5
.Lr20BB0_6:                                @   Parent Loop BB0_5 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r2, r2, #8
	str	r3, [r0]
	str	r3, [r0, #-4]
	cmp	r2, #712
	str	r3, [r0, #-8]
	str	r3, [r0, #-12]
	str	r3, [r0, #-16]
	str	r3, [r0, #-20]
	str	r3, [r0, #-24]
	str	r3, [r0, #-28]
	add	r0, r0, #32
	blo	.Lr20BB0_6
@ %bb.7:                                @   in Loop: Header=BB0_5 Depth=1
	add	r1, r1, #1
	add	r5, r5, r12
	cmp	r1, #480
	popeq	{r4, r5, r11, pc}
	b	.Lr20BB0_5
.Lr20func_end0:
	.size	roll_clear, .Lr20func_end0-roll_clear
                                        @ -- End function
	.globl	roll_paint                      @ -- Begin function roll_paint
	.p2align	2
	.type	roll_paint,%function
roll_paint:                             @ @roll_paint
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #52
	mov	r10, r0
	mov	r0, #256
	cmp	r10, #0
	beq	.Lr20BB1_9
@ %bb.1:
	mov	r8, r1
	cmp	r1, #720
	blo	.Lr20BB1_9
@ %bb.2:
	cmp	r2, #0
	beq	.Lr20BB1_9
@ %bb.3:
	cmp	r3, #1040
	blo	.Lr20BB1_9
@ %bb.4:
	ldrb	r5, [r2, #1]
	ldrb	r1, [r2]
	ldrb	r7, [r2, #2]
	ldrb	r6, [r2, #3]
	orr	r1, r1, r5, lsl #8
	orr	r1, r1, r7, lsl #16
	movw	r7, #19538
	orr	r1, r1, r6, lsl #24
	movt	r7, #12849
	cmp	r1, r7
	bne	.Lr20BB1_9
@ %bb.5:
	ldrb	r5, [r2, #5]
	ldrb	r1, [r2, #4]
	ldrb	r7, [r2, #6]
	ldrb	r6, [r2, #7]
	orr	r1, r1, r5, lsl #8
	orr	r1, r1, r7, lsl #16
	movw	r7, #258
	orr	r1, r1, r6, lsl #24
	cmp	r1, r7
	bne	.Lr20BB1_9
@ %bb.6:
	ldr	r1, [sp, #88]
	sub	r1, r1, #53
	cmn	r1, #52
	blo	.Lr20BB1_9
@ %bb.7:
	ldr	r1, [sp, #92]
	cmp	r1, #36
	bhi	.Lr20BB1_9
@ %bb.8:
	ldr	r1, [sp, #96]
	cmp	r1, #2
	ldrls	r1, [sp, #104]
	cmpls	r1, #92
	bls	.Lr20BB1_10
.Lr20BB1_9:
	add	sp, sp, #52
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lr20BB1_10:
	str	r3, [sp, #32]                   @ 4-byte Spill
	lsl	r0, r8, #2
	mov	r1, #0
	mov	r4, #0
	mov	r3, #0
.Lr20BB1_11:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_12 Depth 2
	mvn	r6, #7
	mov	r5, r4
.Lr20BB1_12:                               @   Parent Loop BB1_11 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r7, r10
	add	r6, r6, #8
	str	r1, [r7, r5]!
	add	r5, r5, #32
	cmp	r6, #712
	str	r1, [r7, #28]
	str	r1, [r7, #24]
	str	r1, [r7, #20]
	str	r1, [r7, #16]
	str	r1, [r7, #12]
	str	r1, [r7, #8]
	str	r1, [r7, #4]
	blo	.Lr20BB1_12
@ %bb.13:                               @   in Loop: Header=BB1_11 Depth=1
	add	r3, r3, #1
	add	r4, r4, r0
	cmp	r3, #106
	bne	.Lr20BB1_11
@ %bb.14:
	mov	r1, #1504
	ldr	r9, [sp, #32]                   @ 4-byte Reload
	mul	r5, r8, r1
	str	r2, [sp, #36]                   @ 4-byte Spill
	mov	r2, #376
	mov	r3, #0
.Lr20BB1_15:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_16 Depth 2
	mvn	r6, #7
	mov	r1, r5
.Lr20BB1_16:                               @   Parent Loop BB1_15 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r4, r10
	add	r6, r6, #8
	str	r3, [r4, r1]!
	add	r1, r1, #32
	cmp	r6, #712
	str	r3, [r4, #28]
	str	r3, [r4, #24]
	str	r3, [r4, #20]
	str	r3, [r4, #16]
	str	r3, [r4, #12]
	str	r3, [r4, #8]
	str	r3, [r4, #4]
	blo	.Lr20BB1_16
@ %bb.17:                               @   in Loop: Header=BB1_15 Depth=1
	add	r2, r2, #1
	add	r5, r5, r0
	cmp	r2, #480
	bne	.Lr20BB1_15
@ %bb.18:
	ldr	r7, [sp, #36]                   @ 4-byte Reload
	mov	r11, #0
	mov	r5, #720
	mov	r6, #1
	mov	r0, r10
	mov	r1, r8
	mov	r2, r7
	mov	r3, r9
	str	r5, [sp, #12]
	str	r11, [sp, #8]
	str	r11, [sp, #4]
	str	r6, [sp]
	bl	rl_putc
	str	r0, [sp, #40]                   @ 4-byte Spill
	mov	r0, r10
	mov	r1, r8
	mov	r2, r7
	mov	r3, r9
	str	r5, [sp, #12]
	str	r11, [sp, #8]
	str	r11, [sp, #4]
	str	r11, [sp]
	bl	rl_putc
	ldr	r4, [sp, #88]
	mov	r1, r8
	str	r0, [sp, #28]                   @ 4-byte Spill
	mov	r2, r7
	add	r0, r4, #1
	str	r0, [sp]
	mov	r0, r10
	mov	r3, r9
	str	r5, [sp, #12]
	str	r11, [sp, #8]
	str	r11, [sp, #4]
	bl	rl_putc
	ldr	r1, [sp, #96]
	mov	r3, r9
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	add	r4, r4, #53
	cmp	r1, #0
	ldr	r1, [sp, #92]
	str	r5, [sp, #12]
	addeq	r1, r1, #1
	str	r1, [sp, #24]                   @ 4-byte Spill
	cmp	r1, #1
	str	r11, [sp, #8]
	movhi	r6, r1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	cmp	r6, #36
	str	r11, [sp, #4]
	add	r1, r2, r1
	mov	r2, r7
	add	r5, r1, r0
	mov	r0, r10
	mov	r1, r8
	str	r4, [sp]
	movhs	r6, #36
	bl	rl_putc
	add	r5, r5, r0
	ldr	r0, [sp, #96]
	str	r8, [sp, #40]                   @ 4-byte Spill
	cmp	r0, #2
	bne	.Lr20BB1_20
@ %bb.19:
	mov	r0, #179
	mov	r4, #720
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r8
	mov	r2, r7
	mov	r3, r9
	str	r4, [sp, #12]
	str	r11, [sp, #8]
	str	r11, [sp, #4]
	bl	rl_putc
	mov	r1, #180
	str	r4, [sp, #12]
	str	r1, [sp]
	add	r4, r0, r5
	mov	r0, r10
	mov	r1, r8
	mov	r2, r7
	mov	r3, r9
	str	r11, [sp, #8]
	str	r11, [sp, #4]
	bl	rl_putc
	add	r6, r4, r0
	ldr	r5, [sp, #108]
	mov	r4, r9
	b	.Lr20BB1_48
.Lr20BB1_20:
	ldr	r0, [sp, #100]
	tst	r0, #1
	bne	.Lr20BB1_23
@ %bb.21:
	str	r5, [sp, #20]                   @ 4-byte Spill
	ldr	r5, [sp, #108]
	ldr	r0, [sp, #104]
	cmp	r0, #1
	blt	.Lr20BB1_35
@ %bb.22:
	ldr	r11, [sp, #36]                  @ 4-byte Reload
	add	r3, sp, #48
	mov	r1, r9
	mov	r2, r4
	mov	r0, r11
	bl	rl_sprite_x
	ldr	r1, [sp, #48]
	add	r3, sp, #44
	mov	r2, #178
	add	r4, r1, r0
	mov	r0, r11
	mov	r1, r9
	bl	rl_sprite_x
	mov	r2, r0
	b	.Lr20BB1_36
.Lr20BB1_23:
	mov	r0, #720
	ldr	r4, [sp, #36]                   @ 4-byte Reload
	str	r0, [sp, #12]
	mov	r0, #0
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	mov	r3, r9
	str	r0, [sp, #8]
	mov	r2, r4
	str	r0, [sp, #4]
	mov	r0, #184
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	ldr	r8, [sp, #24]                   @ 4-byte Reload
	cmp	r8, #10
	bhs	.Lr20BB1_25
@ %bb.24:
	add	r1, sp, #48
	b	.Lr20BB1_26
.Lr20BB1_25:
	mov	r1, #205
	mul	r1, r6, r1
	ubfx	r1, r1, #11, #5
	str	r1, [sp, #48]
	add	r1, sp, #44
.Lr20BB1_26:
	add	r9, r0, r5
	mov	r0, #205
	mul	r0, r6, r0
	movw	r11, #474
	mvn	r5, #472
	lsr	r2, r0, #11
	ubfx	r0, r0, #11, #5
	add	r0, r0, r2, lsl #2
	sub	r0, r6, r0, lsl #1
	add	r6, r4, #8
	uxtb	r0, r0
	str	r0, [r1]
	mov	r1, r6
	ldr	r0, [sp, #48]
	add	r0, r0, #185
	ldrb	r2, [r1, r0, lsl #2]!
	ldrb	r3, [r1, #1]
	ldrb	r7, [r1, #2]
	ldrb	r1, [r1, #3]
	orr	r2, r2, r3, lsl #8
	orr	r2, r2, r7, lsl #16
	orr	r7, r2, r1, lsl #24
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	cmp	r7, #1040
	blo	.Lr20BB1_31
@ %bb.27:
	add	r2, r7, #12
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	cmp	r2, r3
	bhi	.Lr20BB1_31
@ %bb.28:
	add	r4, r4, r7
	ldrb	r7, [r4, #9]
	ldrb	r3, [r4, #8]
	orr	r3, r3, r7, lsl #8
	movw	r7, #257
	sub	r7, r3, r7
	cmn	r7, #256
	blo	.Lr20BB1_31
@ %bb.29:
	add	r2, r2, r3, lsl #2
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	cmp	r2, r3
	bhi	.Lr20BB1_31
@ %bb.30:
	ldrb	r5, [r4, #5]
	ldrb	r7, [r4, #4]
	ldrb	r3, [r4, #1]
	ldrb	r2, [r4]
	orr	r5, r7, r5, lsl #8
	movw	r7, #473
	sub	r5, r5, r7
	orr	r11, r2, r3, lsl #8
.Lr20BB1_31:
	mov	r2, #720
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	str	r2, [sp, #12]
	mov	r4, #0
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	stm	sp, {r0, r4}
	mov	r0, r10
	str	r4, [sp, #8]
	bl	rl_putc
	add	r9, r0, r9
	add	r11, r5, r11
	cmp	r8, #10
	bhs	.Lr20BB1_33
@ %bb.32:
	ldr	r7, [sp, #32]                   @ 4-byte Reload
	ldr	r6, [sp, #36]                   @ 4-byte Reload
	ldr	r8, [sp, #40]                   @ 4-byte Reload
	b	.Lr20BB1_47
.Lr20BB1_33:
	ldr	r0, [sp, #44]
	movw	r5, #474
	add	r0, r0, #185
	ldrb	r1, [r6, r0, lsl #2]!
	ldrb	r2, [r6, #1]
	ldrb	r3, [r6, #2]
	ldrb	r6, [r6, #3]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r7, r1, r6, lsl #24
	cmp	r7, #1040
	bhs	.Lr20BB1_42
@ %bb.34:
	ldr	r8, [sp, #40]                   @ 4-byte Reload
	b	.Lr20BB1_46
.Lr20BB1_35:
	mov	r2, #720
	mov	r4, #0
	ldr	r11, [sp, #36]                  @ 4-byte Reload
.Lr20BB1_36:
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	ldr	r8, [sp, #104]
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	str	r4, [sp, #28]                   @ 4-byte Spill
	cmp	r0, #2
	blo	.Lr20BB1_38
@ %bb.37:
	sub	r0, r8, #92
	str	r0, [sp, #4]
	add	r0, r6, #140
	str	r0, [sp]
	str	r2, [sp, #12]
	mov	r7, r2
	mov	r0, r10
	mov	r2, r11
	mov	r3, r9
	str	r4, [sp, #8]
	mov	r4, r9
	bl	rl_putc
	mov	r2, r7
	ldr	r7, [sp, #20]                   @ 4-byte Reload
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r7, r0, r7
	b	.Lr20BB1_39
.Lr20BB1_38:
	mov	r4, r9
	ldr	r7, [sp, #20]                   @ 4-byte Reload
.Lr20BB1_39:
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	add	r0, r6, #105
	str	r3, [sp, #8]
	mov	r3, r4
	str	r0, [sp]
	mov	r0, r10
	str	r2, [sp, #16]                   @ 4-byte Spill
	mov	r9, r1
	str	r2, [sp, #12]
	mov	r2, r11
	str	r8, [sp, #4]
	bl	rl_putc
	add	r7, r0, r7
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	cmp	r0, #35
	bhi	.Lr20BB1_41
@ %bb.40:
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r1, r9
	str	r0, [sp, #12]
	mov	r2, r11
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	mov	r3, r4
	str	r0, [sp, #8]
	add	r0, r8, #92
	str	r0, [sp, #4]
	add	r0, r6, #142
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	add	r7, r0, r7
.Lr20BB1_41:
	mov	r0, #720
	mov	r1, r9
	str	r0, [sp, #12]
	mov	r0, #0
	str	r0, [sp, #8]
	mov	r2, r11
	str	r0, [sp, #4]
	mov	r0, #178
	str	r0, [sp]
	mov	r0, r10
	mov	r3, r4
	bl	rl_putc
	add	r6, r0, r7
	b	.Lr20BB1_48
.Lr20BB1_42:
	ldr	r8, [sp, #40]                   @ 4-byte Reload
	add	r2, r7, #12
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	cmp	r2, r3
	bhi	.Lr20BB1_46
@ %bb.43:
	ldr	r3, [sp, #36]                   @ 4-byte Reload
	add	r6, r3, r7
	ldrb	r5, [r6, #9]
	ldrb	r3, [r6, #8]
	orr	r3, r3, r5, lsl #8
	movw	r5, #257
	sub	r5, r3, r5
	cmn	r5, #256
	blo	.Lr20BB1_45
@ %bb.44:
	add	r2, r2, r3, lsl #2
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	movw	r5, #474
	cmp	r2, r3
	ldrbls	r2, [r6]
	ldrbls	r3, [r6, #1]
	ldrbls	r7, [r6, #4]
	ldrbls	r6, [r6, #5]
	orrls	r5, r2, r3, lsl #8
	orrls	r4, r7, r6, lsl #8
	b	.Lr20BB1_46
.Lr20BB1_45:
	movw	r5, #474
.Lr20BB1_46:
	ldr	r7, [sp, #32]                   @ 4-byte Reload
	mov	r2, #720
	ldr	r6, [sp, #36]                   @ 4-byte Reload
	mov	r1, r8
	str	r2, [sp, #12]
	mov	r2, #0
	str	r2, [sp, #8]
	mov	r3, r7
	stm	sp, {r0, r11}
	mov	r0, r10
	mov	r2, r6
	bl	rl_putc
	add	r9, r0, r9
	add	r0, r11, r4
	add	r0, r0, r5
	movw	r1, #473
	sub	r11, r0, r1
.Lr20BB1_47:
	mov	r0, #195
	mov	r4, #720
	mov	r5, #0
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r8
	mov	r2, r6
	mov	r3, r7
	str	r4, [sp, #12]
	str	r5, [sp, #8]
	str	r11, [sp, #4]
	bl	rl_putc
	mov	r1, #178
	str	r4, [sp, #12]
	str	r1, [sp]
	add	r4, r0, r9
	mov	r0, r10
	mov	r1, r8
	mov	r2, r6
	mov	r3, r7
	str	r5, [sp, #8]
	str	r5, [sp, #4]
	bl	rl_putc
	add	r6, r4, r0
	mov	r4, r7
	ldr	r5, [sp, #108]
.Lr20BB1_48:
	cmp	r5, #0
	beq	.Lr20BB1_95
@ %bb.49:
	str	r6, [sp, #16]                   @ 4-byte Spill
	mov	r0, #720
	ldr	r6, [sp, #36]                   @ 4-byte Reload
	mov	r3, r4
	str	r0, [sp, #12]
	mov	r0, #0
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	mov	r8, #720
	str	r0, [sp, #8]
	mov	r2, r6
	str	r0, [sp, #4]
	mov	r0, #196
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	mov	r7, r0
	ldrb	r0, [r5, #24]
	cmp	r0, #3
	bhi	.Lr20BB1_51
@ %bb.50:
	mov	r1, #0
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	str	r1, [sp, #8]
	add	r0, r0, #198
	str	r1, [sp, #4]
	mov	r2, r6
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	str	r0, [sp]
	mov	r0, r10
	str	r8, [sp, #12]
	bl	rl_putc
	add	r7, r0, r7
.Lr20BB1_51:
	ldrb	r0, [r5, #25]
	mov	r1, #204
	mov	r11, r5
	mov	r4, #0
	cmp	r0, #0
	mov	r0, #23
	movweq	r1, #197
	movweq	r0, #18
	str	r1, [sp, #28]                   @ 4-byte Spill
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	str	r0, [sp, #24]                   @ 4-byte Spill
	add	r0, r0, #504
	str	r0, [sp, #20]                   @ 4-byte Spill
	b	.Lr20BB1_54
.Lr20BB1_52:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r5, r11
.Lr20BB1_53:                               @   in Loop: Header=BB1_54 Depth=1
	add	r11, r5, #8
	ldr	r5, [sp, #108]
	add	r4, r4, #1
	cmp	r4, #3
	beq	.Lr20BB1_97
.Lr20BB1_54:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_91 Depth 2
	mov	r0, r5
	ldrb	r2, [r0, r4, lsl #3]!
	cmp	r2, #0
	beq	.Lr20BB1_52
@ %bb.55:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r3, r2, #32
	mov	r8, #0
	cmp	r3, #95
	bhi	.Lr20BB1_57
@ %bb.56:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r6, :lower16:(GL_ADV-(.Lr20PC1_0+8))
	movt	r6, :upper16:(GL_ADV-(.Lr20PC1_0+8))
.Lr20PC1_0:
	add	r6, pc, r6
	ldrb	r8, [r6, r3]
.Lr20BB1_57:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	lr, [r0, #1]
	cmp	lr, #0
	beq	.Lr20BB1_75
@ %bb.58:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r6, lr, #32
	cmp	r6, #95
	bhi	.Lr20BB1_60
@ %bb.59:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r3, :lower16:(GL_ADV-(.Lr20PC1_1+8))
	movt	r3, :upper16:(GL_ADV-(.Lr20PC1_1+8))
.Lr20PC1_1:
	add	r3, pc, r3
	ldrb	r6, [r3, r6]
	add	r8, r8, r6
.Lr20BB1_60:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r6, [r0, #2]
	cmp	r6, #0
	beq	.Lr20BB1_76
@ %bb.61:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r6, r6, #32
	cmp	r6, #95
	bhi	.Lr20BB1_63
@ %bb.62:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r3, :lower16:(GL_ADV-(.Lr20PC1_2+8))
	movt	r3, :upper16:(GL_ADV-(.Lr20PC1_2+8))
.Lr20PC1_2:
	add	r3, pc, r3
	ldrb	r6, [r3, r6]
	add	r8, r8, r6
.Lr20BB1_63:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r6, [r0, #3]
	cmp	r6, #0
	beq	.Lr20BB1_77
@ %bb.64:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r6, r6, #32
	cmp	r6, #95
	bhi	.Lr20BB1_66
@ %bb.65:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r3, :lower16:(GL_ADV-(.Lr20PC1_3+8))
	movt	r3, :upper16:(GL_ADV-(.Lr20PC1_3+8))
.Lr20PC1_3:
	add	r3, pc, r3
	ldrb	r6, [r3, r6]
	add	r8, r8, r6
.Lr20BB1_66:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r6, [r0, #4]
	cmp	r6, #0
	beq	.Lr20BB1_78
@ %bb.67:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r6, r6, #32
	cmp	r6, #95
	bhi	.Lr20BB1_69
@ %bb.68:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r3, :lower16:(GL_ADV-(.Lr20PC1_4+8))
	movt	r3, :upper16:(GL_ADV-(.Lr20PC1_4+8))
.Lr20PC1_4:
	add	r3, pc, r3
	ldrb	r6, [r3, r6]
	add	r8, r8, r6
.Lr20BB1_69:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r6, [r0, #5]
	cmp	r6, #0
	beq	.Lr20BB1_79
@ %bb.70:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r6, r6, #32
	cmp	r6, #95
	bhi	.Lr20BB1_72
@ %bb.71:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r1, :lower16:(GL_ADV-(.Lr20PC1_5+8))
	movt	r1, :upper16:(GL_ADV-(.Lr20PC1_5+8))
.Lr20PC1_5:
	add	r1, pc, r1
	ldrb	r6, [r1, r6]
	add	r8, r8, r6
.Lr20BB1_72:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r6, [r0, #6]
	cmp	r6, #0
	beq	.Lr20BB1_80
@ %bb.73:                               @   in Loop: Header=BB1_54 Depth=1
	sub	r12, r6, #32
	mov	r6, #7
	cmp	r12, #95
	bhi	.Lr20BB1_81
@ %bb.74:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r1, :lower16:(GL_ADV-(.Lr20PC1_6+8))
	movt	r1, :upper16:(GL_ADV-(.Lr20PC1_6+8))
.Lr20PC1_6:
	add	r1, pc, r1
	ldrb	r3, [r1, r12]
	add	r8, r8, r3
	b	.Lr20BB1_81
.Lr20BB1_75:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #1
	b	.Lr20BB1_82
.Lr20BB1_76:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #2
	b	.Lr20BB1_82
.Lr20BB1_77:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #3
	b	.Lr20BB1_82
.Lr20BB1_78:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #4
	b	.Lr20BB1_82
.Lr20BB1_79:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #5
	b	.Lr20BB1_82
.Lr20BB1_80:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r6, #6
.Lr20BB1_81:                               @   in Loop: Header=BB1_54 Depth=1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
.Lr20BB1_82:                               @   in Loop: Header=BB1_54 Depth=1
	cmp	r8, #0
	beq	.Lr20BB1_52
@ %bb.83:                               @   in Loop: Header=BB1_54 Depth=1
	cmp	r4, #2
	bne	.Lr20BB1_88
@ %bb.84:                               @   in Loop: Header=BB1_54 Depth=1
	cmp	r2, #65
	mov	r5, r11
	mov	r11, #0
	cmpeq	lr, #85
	bne	.Lr20BB1_86
@ %bb.85:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r2, [r0, #2]
	cmp	r2, #84
	ldrbeq	r2, [r0, #3]
	cmpeq	r2, #79
	beq	.Lr20BB1_94
.Lr20BB1_86:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r0, #720
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	str	r0, [sp, #12]
	mov	r0, #0
	str	r0, [sp, #8]
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	str	r0, [sp]
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	add	r8, r8, r0
	mov	r0, #144
	sub	r0, r0, r8, lsr #1
	str	r0, [sp, #4]
	mov	r0, r10
	bl	rl_putc
	add	r7, r0, r7
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	cmp	r11, #0
	sub	r8, r0, r8, lsr #1
	bne	.Lr20BB1_96
@ %bb.87:                               @   in Loop: Header=BB1_54 Depth=1
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	mov	r11, r5
	b	.Lr20BB1_89
.Lr20BB1_88:                               @   in Loop: Header=BB1_54 Depth=1
	movw	r0, :lower16:(COL_X-(.Lr20PC1_7+8))
	movt	r0, :upper16:(COL_X-(.Lr20PC1_7+8))
.Lr20PC1_7:
	add	r0, pc, r0
	ldr	r0, [r0, r4, lsl #2]
	sub	r8, r0, r8, lsr #1
.Lr20BB1_89:                               @   in Loop: Header=BB1_54 Depth=1
	mov	r5, r11
	b	.Lr20BB1_91
.Lr20BB1_90:                               @   in Loop: Header=BB1_91 Depth=2
	subs	r6, r6, #1
	beq	.Lr20BB1_53
.Lr20BB1_91:                               @   Parent Loop BB1_54 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r0, [r11], #1
	sub	r0, r0, #32
	cmp	r0, #95
	bhi	.Lr20BB1_90
@ %bb.92:                               @   in Loop: Header=BB1_91 Depth=2
	movw	r2, :lower16:(GL_ADV-(.Lr20PC1_8+8))
	movt	r2, :upper16:(GL_ADV-(.Lr20PC1_8+8))
.Lr20PC1_8:
	add	r2, pc, r2
	ldrb	r9, [r2, r0]
	cmp	r9, #0
	beq	.Lr20BB1_90
@ %bb.93:                               @   in Loop: Header=BB1_91 Depth=2
	mov	r2, #720
	str	r2, [sp, #12]
	mov	r2, #0
	str	r2, [sp, #8]
	sub	r2, r8, #360
	str	r2, [sp, #4]
	movw	r2, :lower16:(GL_IDX-(.Lr20PC1_9+8))
	movt	r2, :upper16:(GL_IDX-(.Lr20PC1_9+8))
	ldr	r3, [sp, #32]                   @ 4-byte Reload
.Lr20PC1_9:
	add	r2, pc, r2
	ldrb	r0, [r2, r0]
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	add	r0, r0, #205
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	add	r7, r0, r7
	add	r8, r8, r9
	b	.Lr20BB1_90
.Lr20BB1_94:                               @   in Loop: Header=BB1_54 Depth=1
	ldrb	r0, [r0, #4]
	uxtb	r0, r0
	cmp	r0, #0
	clz	r0, r0
	movweq	r8, #37
	lsr	r11, r0, #5
	b	.Lr20BB1_86
.Lr20BB1_95:
	ldr	r11, [sp, #36]                  @ 4-byte Reload
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	b	.Lr20BB1_98
.Lr20BB1_96:
	mov	r0, #720
	ldr	r4, [sp, #40]                   @ 4-byte Reload
	str	r0, [sp, #12]
	mov	r0, #0
	str	r0, [sp, #8]
	sub	r0, r8, #360
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	mov	r1, r4
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	str	r0, [sp, #4]
	mov	r0, #202
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	mov	r1, r4
	add	r7, r0, r7
.Lr20BB1_97:
	ldr	r6, [sp, #16]                   @ 4-byte Reload
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	ldr	r11, [sp, #36]                  @ 4-byte Reload
	add	r6, r7, r6
.Lr20BB1_98:
	ldr	r7, [sp, #96]
	mov	r5, #0
	mov	r8, #720
	mov	r2, r11
	add	r0, r7, #181
	str	r0, [sp]
	mov	r0, r10
	mov	r3, r4
	str	r8, [sp, #12]
	str	r5, [sp, #8]
	str	r5, [sp, #4]
	bl	rl_putc
	add	r0, r0, r6
	mov	r1, #203
	cmp	r7, #1
	beq	.Lr20BB1_100
@ %bb.99:
	ldr	r2, [sp, #100]
	mov	r1, #228
	tst	r2, #2
	moveq	r1, #229
	tsteq	r2, #4
	beq	.Lr20BB1_101
.Lr20BB1_100:
	stm	sp, {r1, r5}
	mov	r2, r11
	mov	r3, r4
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	str	r5, [sp, #8]
	mov	r5, r0
	mov	r0, r10
	str	r8, [sp, #12]
	bl	rl_putc
	add	r0, r0, r5
.Lr20BB1_101:
	ldr	r5, [sp, #112]
	cmp	r5, #0
	beq	.Lr20BB1_9
@ %bb.102:
	ldrb	r1, [r5]
	mov	r7, #0
	str	r0, [sp, #28]                   @ 4-byte Spill
	cmp	r1, #4
	bhi	.Lr20BB1_104
@ %bb.103:
	mov	r0, #720
	mov	r2, r11
	str	r0, [sp, #12]
	mov	r0, #0
	str	r0, [sp, #8]
	mov	r3, r4
	str	r0, [sp, #4]
	add	r0, r1, #230
	ldr	r1, [sp, #40]                   @ 4-byte Reload
	str	r0, [sp]
	mov	r0, r10
	bl	rl_putc
	mov	r7, r0
.Lr20BB1_104:
	ldrb	r0, [r5, #1]
	movw	r1, :lower16:(WB_MAP-(.Lr20PC1_10+8))
	movt	r1, :upper16:(WB_MAP-(.Lr20PC1_10+8))
	ldr	r12, [sp, #40]                  @ 4-byte Reload
.Lr20PC1_10:
	add	r1, pc, r1
	ldrb	r0, [r1, r0]
	cmp	r0, #15
	bhi	.Lr20BB1_106
@ %bb.105:
	mov	r1, #720
	add	r0, r0, #235
	str	r1, [sp, #12]
	mov	r1, #0
	str	r0, [sp]
	mov	r0, r10
	str	r1, [sp, #8]
	mov	r2, r11
	str	r1, [sp, #4]
	mov	r1, r12
	mov	r3, r4
	bl	rl_putc
	ldr	r12, [sp, #40]                  @ 4-byte Reload
	add	r7, r0, r7
.Lr20BB1_106:
	ldrb	r0, [r5, #2]
	mov	r9, #0
	str	r7, [sp, #24]                   @ 4-byte Spill
	sub	r1, r0, #3
	cmn	r1, #2
	movwlo	r9, #1
	cmn	r1, #3
	bhi	.Lr20BB1_109
@ %bb.107:
	ldrb	r7, [r5, #3]!
	tst	r7, #1
	bne	.Lr20BB1_111
@ %bb.108:
	ldr	r6, [sp, #24]                   @ 4-byte Reload
	b	.Lr20BB1_122
.Lr20BB1_109:
	add	r0, r0, #250
	str	r0, [sp, #48]
	ldrb	r0, [r5, #3]!
	tst	r0, #1
	bne	.Lr20BB1_112
@ %bb.110:
	mov	r9, #1
	b	.Lr20BB1_114
.Lr20BB1_111:
	add	r0, sp, #48
	b	.Lr20BB1_113
.Lr20BB1_112:
	add	r0, sp, #44
.Lr20BB1_113:
	mov	r1, #253
	str	r1, [r0]
.Lr20BB1_114:
	ldr	r0, [sp, #48]
	add	r1, r11, #8
	movw	r4, #458
	mov	r11, #16
	str	r5, [sp, #20]                   @ 4-byte Spill
	ldrb	r2, [r1, r0, lsl #2]!
	ldrb	r3, [r1, #1]
	ldrb	r7, [r1, #2]
	ldrb	r1, [r1, #3]
	orr	r2, r2, r3, lsl #8
	orr	r2, r2, r7, lsl #16
	orr	r1, r2, r1, lsl #24
	cmp	r1, #1040
	blo	.Lr20BB1_119
@ %bb.115:
	add	r2, r1, #12
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	cmp	r2, r3
	bhi	.Lr20BB1_119
@ %bb.116:
	ldr	r3, [sp, #36]                   @ 4-byte Reload
	add	r1, r3, r1
	ldrb	r7, [r1, #9]
	ldrb	r3, [r1, #8]
	orr	r3, r3, r7, lsl #8
	movw	r7, #257
	sub	r7, r3, r7
	cmn	r7, #256
	blo	.Lr20BB1_119
@ %bb.117:
	add	r2, r2, r3, lsl #2
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	cmp	r2, r3
	bhi	.Lr20BB1_119
@ %bb.118:
	ldrb	r2, [r1]
	ldrb	r3, [r1, #1]
	ldrb	r7, [r1, #4]
	ldrb	r1, [r1, #5]
	orr	r1, r7, r1, lsl #8
	add	r11, r1, #16
	orr	r1, r2, r3, lsl #8
	sub	r4, r1, #16
.Lr20BB1_119:
	str	r4, [sp, #16]                   @ 4-byte Spill
	mov	r1, #720
	ldr	r4, [sp, #36]                   @ 4-byte Reload
	mov	r7, #0
	ldr	r8, [sp, #32]                   @ 4-byte Reload
	mov	r5, r12
	str	r1, [sp, #12]
	mov	r1, r12
	stm	sp, {r0, r7}
	mov	r0, r10
	mov	r2, r4
	mov	r3, r8
	str	r7, [sp, #8]
	bl	rl_putc
	ldr	r6, [sp, #24]                   @ 4-byte Reload
	cmp	r9, #0
	add	r6, r0, r6
	bne	.Lr20BB1_121
@ %bb.120:
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r2, #720
	ldr	r1, [sp, #44]
	mov	r3, r8
	add	r0, r11, r0
	str	r2, [sp, #12]
	sub	r0, r0, #16
	str	r0, [sp, #4]
	str	r1, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r4
	str	r7, [sp, #8]
	bl	rl_putc
	add	r6, r0, r6
.Lr20BB1_121:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mov	r11, r4
	ldr	r12, [sp, #40]                  @ 4-byte Reload
	ldrb	r7, [r0]
.Lr20BB1_122:
	lsrs	r5, r7, #1
	beq	.Lr20BB1_125
@ %bb.123:
	ldr	r4, [sp, #32]                   @ 4-byte Reload
	mov	r0, #720
	str	r0, [sp, #12]
	mov	r0, #254
	mov	r8, #0
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r12
	mov	r2, r11
	mov	r3, r4
	str	r8, [sp, #8]
	mov	r9, r12
	str	r8, [sp, #4]
	bl	rl_putc
	mov	r1, #720
	mvn	r2, #191
	str	r1, [sp, #12]
	add	r1, r5, r5, lsl #1
	cmp	r7, #51
	add	r5, r0, r6
	add	r1, r2, r1, lsl #2
	mov	r0, r10
	movwhi	r1, #108
	cmp	r7, #14
	mvnlo	r1, #107
	mov	r2, r11
	str	r1, [sp, #4]
	mov	r1, #255
	str	r1, [sp]
	mov	r1, r9
	mov	r3, r4
	str	r8, [sp, #8]
	bl	rl_putc
	add	r6, r5, r0
	sub	r0, r7, #52
	cmn	r0, #39
	bhi	.Lr20BB1_125
@ %bb.124:
	mov	r0, #720
	cmp	r7, #14
	str	r0, [sp, #12]
	movw	r0, #257
	movwlo	r0, #256
	mov	r1, r9
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r11
	mov	r3, r4
	str	r8, [sp, #8]
	str	r8, [sp, #4]
	bl	rl_putc
	add	r6, r0, r6
.Lr20BB1_125:
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	add	r0, r6, r0
	add	sp, sp, #52
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lr20func_end1:
	.size	roll_paint, .Lr20func_end1-roll_paint
                                        @ -- End function
	.p2align	2                               @ -- Begin function rl_sprite_x
	.type	rl_sprite_x,%function
rl_sprite_x:                            @ @rl_sprite_x
@ %bb.0:
	push	{r4, r5, r11, lr}
	add	r2, r0, r2, lsl #2
	ldrb	lr, [r2, #9]
	ldrb	r12, [r2, #8]
	ldrb	r4, [r2, #10]
	ldrb	r5, [r2, #11]
	orr	r2, r12, lr, lsl #8
	orr	r2, r2, r4, lsl #16
	orr	r2, r2, r5, lsl #24
	cmp	r2, #1040
	blo	.Lr20BB2_2
@ %bb.1:
	add	r12, r2, #12
	cmp	r12, r1
	bls	.Lr20BB2_3
.Lr20BB2_2:
	mov	r0, #0
	str	r0, [r3]
	movw	r0, #474
	pop	{r4, r5, r11, pc}
.Lr20BB2_3:
	add	r0, r0, r2
	ldrb	r5, [r0, #9]
	ldrb	r2, [r0, #8]
	orr	r2, r2, r5, lsl #8
	movw	r5, #257
	sub	r5, r2, r5
	cmn	r5, #256
	blo	.Lr20BB2_2
@ %bb.4:
	add	r2, r12, r2, lsl #2
	cmp	r2, r1
	bhi	.Lr20BB2_2
@ %bb.5:
	ldrb	r2, [r0, #5]
	ldrb	r1, [r0, #4]
	orr	r1, r1, r2, lsl #8
	str	r1, [r3]
	ldrb	r1, [r0]
	ldrb	r0, [r0, #1]
	orr	r0, r1, r0, lsl #8
	pop	{r4, r5, r11, pc}
.Lr20func_end2:
	.size	rl_sprite_x, .Lr20func_end2-rl_sprite_x
                                        @ -- End function
	.p2align	2                               @ -- Begin function rl_putc
	.type	rl_putc,%function
rl_putc:                                @ @rl_putc
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #76
	ldr	r7, [sp, #112]
	add	r4, r2, r7, lsl #2
	ldrb	r7, [r4, #9]
	ldrb	r5, [r4, #8]
	ldrb	r6, [r4, #10]
	ldrb	r4, [r4, #11]
	orr	r7, r5, r7, lsl #8
	orr	r7, r7, r6, lsl #16
	orr	r7, r7, r4, lsl #24
	cmp	r7, #1040
	blo	.Lr20BB3_2
@ %bb.1:
	add	r5, r7, #12
	cmp	r5, r3
	bls	.Lr20BB3_4
.Lr20BB3_2:
	mov	r2, #1
.Lr20BB3_3:
	mov	r0, r2
	add	sp, sp, #76
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lr20BB3_4:
	add	lr, r2, r7
	ldrb	r6, [lr, #9]
	ldrb	r7, [lr, #8]
	orr	r6, r7, r6, lsl #8
	movw	r7, #257
	sub	r7, r6, r7
	cmn	r7, #256
	blo	.Lr20BB3_2
@ %bb.5:
	add	r7, r5, r6, lsl #2
	cmp	r7, r3
	bhi	.Lr20BB3_2
@ %bb.6:
	ldrb	r5, [lr, #7]
	ldrb	r7, [lr, #6]
	orrs	r7, r7, r5, lsl #8
	str	r7, [sp, #16]                   @ 4-byte Spill
	beq	.Lr20BB3_31
@ %bb.7:
	add	r2, r2, r3
	str	r2, [sp, #44]                   @ 4-byte Spill
	ldrb	r2, [lr, #5]
	lsl	r8, r6, #2
	ldrb	r3, [lr, #4]
	ldr	r12, [sp, #116]
	orr	r5, r3, r2, lsl #8
	ldrb	r3, [lr, #1]
	ldrb	r2, [lr]
	ldrb	r7, [lr, #3]
	orr	r4, r2, r3, lsl #8
	ldrb	r9, [lr, #2]
	add	r4, r4, r12
	lsl	r3, r3, #8
	str	r4, [sp, #28]                   @ 4-byte Spill
	add	r4, lr, #12
	orr	r7, r9, r7, lsl #8
	str	r4, [sp, #32]                   @ 4-byte Spill
	add	r3, r12, r3
	add	r4, r4, r8
	add	r2, r3, r2
	mov	r3, #0
	mov	lr, #255
	str	r2, [sp, #24]                   @ 4-byte Spill
	stmib	sp, {r0, r1}                    @ 8-byte Folded Spill
	str	r6, [sp, #40]                   @ 4-byte Spill
	str	r5, [sp, #36]                   @ 4-byte Spill
	str	r7, [sp]                        @ 4-byte Spill
.Lr20BB3_8:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_11 Depth 2
                                        @       Child Loop BB3_27 Depth 3
                                        @       Child Loop BB3_19 Depth 3
                                        @       Child Loop BB3_22 Depth 3
	add	r2, r3, r7
	mov	r12, #0
	cmp	r2, #480
	str	r3, [sp, #20]                   @ 4-byte Spill
	mul	r1, r2, r1
	addlo	r12, r0, r1, lsl #2
	cmp	r5, #0
	beq	.Lr20BB3_30
@ %bb.9:                                @   in Loop: Header=BB3_8 Depth=1
	mov	r7, #0
	add	r0, r12, #8
	str	r0, [sp, #12]                   @ 4-byte Spill
	b	.Lr20BB3_11
.Lr20BB3_10:                               @   in Loop: Header=BB3_11 Depth=2
	ldr	r5, [sp, #36]                   @ 4-byte Reload
	ldr	r7, [sp, #68]                   @ 4-byte Reload
	ldr	r6, [sp, #40]                   @ 4-byte Reload
	ldr	r4, [sp, #72]                   @ 4-byte Reload
	cmp	r7, r5
	bhs	.Lr20BB3_30
.Lr20BB3_11:                               @   Parent Loop BB3_8 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB3_27 Depth 3
                                        @       Child Loop BB3_19 Depth 3
                                        @       Child Loop BB3_22 Depth 3
	add	r2, r4, #2
	ldr	r1, [sp, #44]                   @ 4-byte Reload
	cmp	r2, r1
	bhi	.Lr20BB3_2
@ %bb.12:                               @   in Loop: Header=BB3_11 Depth=2
	ldrb	r3, [r4]
	mov	r0, r4
	cmp	r3, #0
	beq	.Lr20BB3_2
@ %bb.13:                               @   in Loop: Header=BB3_11 Depth=2
	add	r1, r7, r3
	cmp	r1, r5
	bhi	.Lr20BB3_2
@ %bb.14:                               @   in Loop: Header=BB3_11 Depth=2
	ldrb	r0, [r0, #1]
	cmp	r6, r0
	bls	.Lr20BB3_2
@ %bb.15:                               @   in Loop: Header=BB3_11 Depth=2
	cmp	r12, #0
	str	r2, [sp, #72]                   @ 4-byte Spill
	ldrne	r2, [sp, #32]                   @ 4-byte Reload
	str	r1, [sp, #68]                   @ 4-byte Spill
	ldrbne	r0, [r2, r0, lsl #2]!
	ldrbne	r4, [r2, #3]
	cmpne	r4, #0
	beq	.Lr20BB3_10
@ %bb.16:                               @   in Loop: Header=BB3_11 Depth=2
	ldrb	r1, [r2, #1]
	ldrb	r2, [r2, #2]
	ldr	r5, [sp, #124]
	lsl	r6, r1, #8
	orr	r6, r6, r2, lsl #16
	orr	r6, r6, r4, lsl #24
	orr	r9, r6, r0
	ldr	r6, [sp, #28]                   @ 4-byte Reload
	add	r6, r6, r7
	sub	r8, r5, r6
	ldr	r5, [sp, #120]
	cmp	r8, r3
	sub	r6, r5, r6
	movge	r8, r3
	cmp	r4, #255
	bic	r10, r6, r6, asr #31
	bne	.Lr20BB3_23
@ %bb.17:                               @   in Loop: Header=BB3_11 Depth=2
	add	r0, r10, #4
	cmp	r0, r8
	bgt	.Lr20BB3_20
@ %bb.18:                               @   in Loop: Header=BB3_11 Depth=2
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	ldr	r1, [sp, #120]
	add	r0, r0, r7
	sub	r1, r1, r0
	bic	r1, r1, r1, asr #31
	lsl	r2, r1, #2
	add	r0, r2, r0, lsl #2
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	add	r0, r2, r0
.Lr20BB3_19:                               @   Parent Loop BB3_8 Depth=1
                                        @     Parent Loop BB3_11 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r10, r1, #4
	add	r1, r1, #8
	str	r9, [r0, #4]
	cmp	r1, r8
	str	r9, [r0]
	mov	r1, r10
	str	r9, [r0, #-4]
	str	r9, [r0, #-8]
	add	r0, r0, #16
	ble	.Lr20BB3_19
.Lr20BB3_20:                               @   in Loop: Header=BB3_11 Depth=2
	cmp	r10, r8
	bge	.Lr20BB3_10
@ %bb.21:                               @   in Loop: Header=BB3_11 Depth=2
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	lsl	r2, r10, #2
	add	r1, r0, r7
	ldr	r0, [sp, #124]
	sub	r0, r0, r1
	add	r1, r2, r1, lsl #2
	cmp	r0, r3
	add	r1, r12, r1
	movlt	r3, r0
	sub	r0, r10, r3
.Lr20BB3_22:                               @   Parent Loop BB3_8 Depth=1
                                        @     Parent Loop BB3_11 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	str	r9, [r1], #4
	adds	r0, r0, #1
	blo	.Lr20BB3_22
	b	.Lr20BB3_10
.Lr20BB3_23:                               @   in Loop: Header=BB3_11 Depth=2
	cmp	r10, r8
	bge	.Lr20BB3_10
@ %bb.24:                               @   in Loop: Header=BB3_11 Depth=2
	rsb	r6, r4, r4, lsl #8
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	str	r12, [sp, #64]                  @ 4-byte Spill
	mul	r0, r6, r0
	add	r3, r3, r7
	add	r3, r12, r3, lsl #2
	str	r0, [sp, #60]                   @ 4-byte Spill
	mul	r0, r6, r1
	str	r0, [sp, #56]                   @ 4-byte Spill
	mul	r0, r6, r2
	mov	r6, #0
	mov	r2, r9
	str	r0, [sp, #52]                   @ 4-byte Spill
	eor	r0, r4, #255
	str	r0, [sp, #48]                   @ 4-byte Spill
	b	.Lr20BB3_27
.Lr20BB3_25:                               @   in Loop: Header=BB3_27 Depth=3
	ldr	r1, [sp, #48]                   @ 4-byte Reload
	mov	r0, #127
	smlabb	r6, r2, r1, r0
	movw	r0, #32897
	smulbb	r2, r2, r1
	uxth	r6, r6
	mul	r6, r6, r0
	movw	r0, :lower16:(RC-(.Lr20PC3_0+8))
	movt	r0, :upper16:(RC-(.Lr20PC3_0+8))
.Lr20PC3_0:
	add	r0, pc, r0
	add	r6, r4, r6, lsr #23
	ldr	r7, [r0, r6, lsl #2]
	ubfx	r1, r11, #8, #8
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	mla	r1, r2, r1, r0
	rsb	r12, r6, r6, lsl #8
	add	r1, r1, r12, lsr #1
	umull	r1, r5, r7, r1
	ubfx	r1, r11, #16, #8
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	mla	r1, r2, r1, r0
	cmp	r5, #255
	movhs	r5, lr
	add	r1, r1, r12, lsr #1
	umull	r1, r0, r7, r1
	uxtb	r1, r11
	cmp	r0, #255
	movhs	r0, lr
	lsl	r0, r0, #16
	orr	r0, r0, r6, lsl #24
	mov	r6, r11
	orr	r0, r0, r5, lsl #8
	ldr	r5, [sp, #60]                   @ 4-byte Reload
	mla	r1, r2, r1, r5
	add	r1, r1, r12, lsr #1
	ldr	r12, [sp, #64]                  @ 4-byte Reload
	umull	r1, r2, r7, r1
	cmp	r2, #255
	movhs	r2, lr
	orr	r2, r0, r2
.Lr20BB3_26:                               @   in Loop: Header=BB3_27 Depth=3
	str	r2, [r3, r10, lsl #2]
	add	r10, r10, #1
	cmp	r10, r8
	bge	.Lr20BB3_10
.Lr20BB3_27:                               @   Parent Loop BB3_8 Depth=1
                                        @     Parent Loop BB3_11 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldr	r11, [r3, r10, lsl #2]
	cmp	r11, r6
	beq	.Lr20BB3_26
@ %bb.28:                               @   in Loop: Header=BB3_27 Depth=3
	lsrs	r2, r11, #24
	bne	.Lr20BB3_25
@ %bb.29:                               @   in Loop: Header=BB3_27 Depth=3
	mov	r6, r11
	mov	r2, r9
	b	.Lr20BB3_26
.Lr20BB3_30:                               @   in Loop: Header=BB3_8 Depth=1
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	mov	r2, #0
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	ldr	r7, [sp]                        @ 4-byte Reload
	add	r3, r3, #1
	cmp	r3, r0
	ldmib	sp, {r0, r1}                    @ 8-byte Folded Reload
	bne	.Lr20BB3_8
	b	.Lr20BB3_3
.Lr20BB3_31:
	mov	r2, #0
	b	.Lr20BB3_3
.Lr20func_end3:
	.size	rl_putc, .Lr20func_end3-rl_putc
                                        @ -- End function
	.globl	roll_shot                       @ -- Begin function roll_shot
	.p2align	2
	.type	roll_shot,%function
roll_shot:                              @ @roll_shot
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, lr}
	sub	sp, sp, #24
	movw	r8, #15
	mov	r12, r0
	add	r0, r0, #91
	movt	r8, #54528
	add	r7, r0, #-2147483648
	add	r6, r8, #76
	mov	r0, #0
	cmp	r7, r6
	blo	.Lr20BB4_14
@ %bb.1:
	ands	r7, r12, #3
	bne	.Lr20BB4_14
@ %bb.2:
	add	r7, r12, #91
	lsr	r6, r12, #20
	cmp	r6, r7, lsr #20
	bhi	.Lr20BB4_7
@ %bb.3:
	lsr	r5, r7, #20
	movw	r7, #16384
	movt	r7, #21248
	movw	lr, #32771
	orr	r7, r7, r6, lsl #2
	sub	r6, r5, r6
	add	r6, r6, #1
.Lr20BB4_4:                                @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r7]
	and	r5, r4, lr
	cmp	r5, #2
	bne	.Lr20BB4_14
@ %bb.5:                                @   in Loop: Header=BB4_4 Depth=1
	ands	r4, r4, #3072
	beq	.Lr20BB4_14
@ %bb.6:                                @   in Loop: Header=BB4_4 Depth=1
	add	r7, r7, #4
	subs	r6, r6, #1
	bne	.Lr20BB4_4
.Lr20BB4_7:
	movw	r6, #2887
	ldr	r9, [r12, #52]
	movt	r6, #32768
	movw	r5, #2887
	add	r6, r9, r6
	movt	r5, #54528
	cmp	r6, r5
	blo	.Lr20BB4_14
@ %bb.8:
	movw	r6, #2887
	lsr	r5, r9, #20
	add	r6, r9, r6
	cmp	r5, r6, lsr #20
	bhi	.Lr20BB4_13
@ %bb.9:
	lsr	r4, r6, #20
	movw	r6, #16384
	movt	r6, #21248
	movw	lr, #32771
	orr	r6, r6, r5, lsl #2
	sub	r5, r4, r5
	add	r5, r5, #1
.Lr20BB4_10:                               @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r6]
	and	r7, r4, lr
	cmp	r7, #2
	bne	.Lr20BB4_14
@ %bb.11:                               @   in Loop: Header=BB4_10 Depth=1
	ands	r4, r4, #3072
	beq	.Lr20BB4_14
@ %bb.12:                               @   in Loop: Header=BB4_10 Depth=1
	add	r6, r6, #4
	subs	r5, r5, #1
	bne	.Lr20BB4_10
.Lr20BB4_13:
	ldrb	r7, [r9, #2777]
	ldrb	r4, [r9, #2880]
	ldrb	r6, [r9, #2788]
	orr	r4, r4, r7
	ldrb	r5, [r9, #2789]
	orr	r4, r4, r6
	ldrb	lr, [r9, #2790]
	orr	r4, r4, r5
	ldrb	r6, [r9, #2791]
	orr	r7, r4, lr
	orr	r7, r7, r6
	ldrb	r6, [r9, #2792]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2793]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2794]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2795]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2796]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2797]
	orr	r7, r7, r6
	ldrb	r6, [r9, #2798]
	orrs	r7, r7, r6
	beq	.Lr20BB4_15
.Lr20BB4_14:
	add	sp, sp, #24
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lr20BB4_15:
	ldr	r10, [r12, #56]
	add	r6, r10, #-2147483633
	cmp	r6, r8
	blo	.Lr20BB4_14
@ %bb.16:
	ldr	lr, [r12, #76]
	add	r5, r10, #15
	lsr	r4, r10, #20
	cmp	r4, r5, lsr #20
	bhi	.Lr20BB4_21
@ %bb.17:
	lsr	r6, r5, #20
	movw	r5, #16384
	movt	r5, #21248
	movw	r9, #32771
	orr	r5, r5, r4, lsl #2
	sub	r4, r6, r4
	add	r6, r4, #1
.Lr20BB4_18:                               @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r5]
	and	r7, r4, r9
	cmp	r7, #2
	bne	.Lr20BB4_14
@ %bb.19:                               @   in Loop: Header=BB4_18 Depth=1
	ands	r4, r4, #3072
	beq	.Lr20BB4_14
@ %bb.20:                               @   in Loop: Header=BB4_18 Depth=1
	add	r5, r5, #4
	subs	r6, r6, #1
	bne	.Lr20BB4_18
.Lr20BB4_21:
	ldrb	r4, [r10, #12]
	cmp	r4, #0
	beq	.Lr20BB4_14
@ %bb.22:
	add	r4, r8, #4
	add	r5, lr, #-2147483629
	cmp	r5, r4
	blo	.Lr20BB4_14
@ %bb.23:
	add	r5, lr, #19
	lsr	r4, lr, #20
	cmp	r4, r5, lsr #20
	bhi	.Lr20BB4_28
@ %bb.24:
	movw	r6, #16384
	lsr	r5, r5, #20
	movt	r6, #21248
	orr	r7, r6, r4, lsl #2
	sub	r4, r5, r4
	movw	r8, #32771
	add	r4, r4, #1
.Lr20BB4_25:                               @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r7]
	and	r5, r6, r8
	cmp	r5, #2
	bne	.Lr20BB4_14
@ %bb.26:                               @   in Loop: Header=BB4_25 Depth=1
	ands	r5, r6, #3072
	beq	.Lr20BB4_14
@ %bb.27:                               @   in Loop: Header=BB4_25 Depth=1
	add	r7, r7, #4
	subs	r4, r4, #1
	bne	.Lr20BB4_25
.Lr20BB4_28:
	ldrb	r7, [lr, #16]
	cmp	r7, #1
	bne	.Lr20BB4_14
@ %bb.29:
	ldr	r0, [r12, #60]
	mov	r5, r1
	mov	r1, sp
	mov	r7, r2
	mov	r6, r3
	bl	rdesc
	mov	r1, r0
	mov	r0, #0
	cmp	r1, #0
	beq	.Lr20BB4_14
@ %bb.30:
	ldr	r1, [sp, #8]
	movw	r4, #33920
	ldr	r2, [sp, #12]
	movt	r4, #30
	mul	r3, r2, r1
	cmp	r3, r4
	blo	.Lr20BB4_14
@ %bb.31:
	mov	r0, sp
	orr	r8, r1, r2, lsl #16
	bl	rfp
	mov	r4, r0
	cmp	r7, #0
	beq	.Lr20BB4_35
@ %bb.32:
	mov	r0, r7
	tst	r7, #3
	bne	.Lr20BB4_35
@ %bb.33:
	mov	r1, #16
	bl	rl_ram_ok
	cmp	r0, #0
	beq	.Lr20BB4_35
@ %bb.34:
	ldr	r0, [r7, #4]
	mov	r1, r7
	cmp	r0, r8
	ldreq	r0, [r1, #8]
	cmpeq	r0, r4
	beq	.Lr20BB4_41
.Lr20BB4_35:
	mov	r1, r5
	mov	r0, #0
	cmp	r5, #0
	beq	.Lr20BB4_14
.Lr20BB4_36:
	tst	r1, #3
	bne	.Lr20BB4_14
@ %bb.37:
	mov	r0, r1
	mov	r1, #4
	bl	rl_ram_ok
	cmp	r0, #0
	beq	.Lr20BB4_44
@ %bb.38:
	eor	r0, r4, r8
	movw	r1, #15469
	movt	r1, #11291
	ubfx	r2, r6, #5, #16
	eor	r0, r0, r0, lsr #15
	ldr	r3, [r5]
	mul	r0, r0, r1
	movw	r1, #11577
	movt	r1, #10618
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r1
	eor	r1, r0, r0, lsr #15
	mov	r0, r3
	bfc	r0, #0, #16
	bfc	r1, #0, #16
	cmp	r0, r1
	mov	r0, #0
	bne	.Lr20BB4_40
@ %bb.39:
	lsr	r7, r6, #5
	sub	r3, r7, r3
	movw	r7, #65534
	and	r3, r3, r7
	cmp	r3, #62
	blo	.Lr20BB4_14
.Lr20BB4_40:
	orr	r0, r1, r2
	str	r0, [r5]
	mov	r0, #1
	add	sp, sp, #24
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lr20BB4_41:
	ldr	r0, [r1, #12]
	sub	r1, r6, r0
	lsr	r1, r1, #4
	cmp	r1, #124
	bhi	.Lr20BB4_35
@ %bb.42:
	cmp	r5, #0
	beq	.Lr20BB4_44
@ %bb.43:
	ldr	r1, [r7]
	eor	r1, r8, r1
	eor	r1, r1, r4
	eor	r0, r1, r0
	movw	r1, #58889
	movt	r1, #16727
	cmp	r0, r1
	mov	r0, #0
	mov	r1, r5
	bne	.Lr20BB4_36
	b	.Lr20BB4_14
.Lr20BB4_44:
	mov	r0, #0
	add	sp, sp, #24
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lr20func_end4:
	.size	roll_shot, .Lr20func_end4-roll_shot
                                        @ -- End function
	.p2align	2                               @ -- Begin function rl_ram_ok
	.type	rl_ram_ok,%function
rl_ram_ok:                              @ @rl_ram_ok
@ %bb.0:
	mov	r2, r0
	mov	r0, #0
	cmp	r2, #1426063360
	blo	.Lr20BB5_5
@ %bb.1:
	adds	r1, r1, r2
	bhs	.Lr20BB5_5
@ %bb.2:
	cmp	r1, #-2147483648
	bxhi	lr
.Lr20BB5_3:
	sub	r1, r1, #1
	lsr	r2, r2, #20
	cmp	r2, r1, lsr #20
	bls	.Lr20BB5_6
@ %bb.4:
	mov	r0, #1
.Lr20BB5_5:
	bx	lr
.Lr20BB5_6:
	push	{r11, lr}
	lsr	r3, r1, #20
	movw	r1, #16384
	movt	r1, #21248
	movw	r12, #32771
	orr	r1, r1, r2, lsl #2
	sub	r2, r3, r2
	add	lr, r2, #1
.Lr20BB5_7:                                @ =>This Inner Loop Header: Depth=1
	ldr	r3, [r1]
	and	r2, r3, r12
	cmp	r2, #2
	popne	{r11, pc}
.Lr20BB5_8:                                @   in Loop: Header=BB5_7 Depth=1
	ands	r2, r3, #3072
	beq	.Lr20BB5_11
@ %bb.9:                                @   in Loop: Header=BB5_7 Depth=1
	add	r1, r1, #4
	subs	lr, lr, #1
	bne	.Lr20BB5_7
@ %bb.10:
	mov	r0, #1
.Lr20BB5_11:
	pop	{r11, pc}
.Lr20func_end5:
	.size	rl_ram_ok, .Lr20func_end5-rl_ram_ok
                                        @ -- End function
	.p2align	2                               @ -- Begin function rdesc
	.type	rdesc,%function
rdesc:                                  @ @rdesc
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, lr}
	movw	r7, #23
	mov	r2, r0
	add	r3, r0, #-2147483625
	mov	r0, #0
	movt	r7, #54528
	cmp	r3, r7
	blo	.Lr20BB6_9
@ %bb.1:
	ands	r3, r2, #3
	bne	.Lr20BB6_9
@ %bb.2:
	add	r3, r2, #23
	lsr	r7, r2, #20
	cmp	r7, r3, lsr #20
	bhi	.Lr20BB6_7
@ %bb.3:
	lsr	r6, r3, #20
	movw	r3, #16384
	movt	r3, #21248
	orr	r3, r3, r7, lsl #2
	sub	r7, r6, r7
	add	r7, r7, #1
	movw	r6, #32771
.Lr20BB6_4:                                @ =>This Inner Loop Header: Depth=1
	ldr	r5, [r3]
	and	r4, r5, r6
	cmp	r4, #2
	bne	.Lr20BB6_9
@ %bb.5:                                @   in Loop: Header=BB6_4 Depth=1
	ands	r5, r5, #3072
	beq	.Lr20BB6_9
@ %bb.6:                                @   in Loop: Header=BB6_4 Depth=1
	add	r3, r3, #4
	subs	r7, r7, #1
	bne	.Lr20BB6_4
.Lr20BB6_7:
	ldrb	r5, [r2]
	sub	r3, r5, #3
	cmn	r3, #2
	blo	.Lr20BB6_9
@ %bb.8:
	ldrh	r6, [r2, #16]
	movw	r3, #8193
	movw	r4, #57983
	sub	r7, r6, r3
	uxth	r7, r7
	cmp	r7, r4
	ldrhhs	r7, [r2, #18]
	movwhs	r4, #57823
	subhs	r3, r7, r3
	uxthhs	r3, r3
	cmphs	r3, r4
	bhs	.Lr20BB6_10
.Lr20BB6_9:
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lr20BB6_10:
	orr	r3, r7, r6
	tst	r3, #1
	bne	.Lr20BB6_9
@ %bb.11:
	ldrh	r4, [r2, #20]
	cmp	r4, r6
	blo	.Lr20BB6_9
@ %bb.12:
	cmp	r4, #8192
	bhi	.Lr20BB6_9
@ %bb.13:
	ands	r3, r4, #1
	bne	.Lr20BB6_9
@ %bb.14:
	ldr	r9, [r2, #8]
	ldr	r8, [r2, #4]
	orr	r2, r9, r8
	tst	r2, #1
	bne	.Lr20BB6_9
@ %bb.15:
	sub	r0, r7, #1
	mov	r10, r1
	mla	r1, r0, r4, r6
	mov	r0, r8
	bl	rl_ram_ok
	mov	r1, r0
	mov	r0, #0
	cmp	r1, #0
	beq	.Lr20BB6_9
@ %bb.16:
	mov	r0, #1
	str	r5, [r10, #20]
	str	r4, [r10, #16]
	str	r7, [r10, #12]
	str	r6, [r10, #8]
	str	r9, [r10, #4]
	str	r8, [r10]
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lr20func_end6:
	.size	rdesc, .Lr20func_end6-rdesc
                                        @ -- End function
	.p2align	2                               @ -- Begin function rfp
	.type	rfp,%function
rfp:                                    @ @rfp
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
.Lr20BB7_1:                                @ =>This Inner Loop Header: Depth=1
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
	bne	.Lr20BB7_1
@ %bb.2:
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lr20func_end7:
	.size	rfp, .Lr20func_end7-rfp
                                        @ -- End function
	.type	RC,%object                      @ @RC
    .p2align 4                          @ 原来的只读常量段，并进 .text
	.p2align	2, 0x0
RC:
	.long	0                               @ 0x0
	.long	16843010                        @ 0x1010102
	.long	8421505                         @ 0x808081
	.long	5614337                         @ 0x55ab01
	.long	4210753                         @ 0x404041
	.long	3368602                         @ 0x33669a
	.long	2807169                         @ 0x2ad581
	.long	2406145                         @ 0x24b701
	.long	2105377                         @ 0x202021
	.long	1871446                         @ 0x1c8e56
	.long	1684301                         @ 0x19b34d
	.long	1531183                         @ 0x175d2f
	.long	1403585                         @ 0x156ac1
	.long	1295617                         @ 0x13c501
	.long	1203073                         @ 0x125b81
	.long	1122868                         @ 0x112234
	.long	1052689                         @ 0x101011
	.long	990766                          @ 0xf1e2e
	.long	935723                          @ 0xe472b
	.long	886475                          @ 0xd86cb
	.long	842151                          @ 0xcd9a7
	.long	802049                          @ 0xc3d01
	.long	765592                          @ 0xbae98
	.long	732305                          @ 0xb2c91
	.long	701793                          @ 0xab561
	.long	673721                          @ 0xa47b9
	.long	647809                          @ 0x9e281
	.long	623816                          @ 0x984c8
	.long	601537                          @ 0x92dc1
	.long	580794                          @ 0x8dcba
	.long	561434                          @ 0x8911a
	.long	543323                          @ 0x84a5b
	.long	526345                          @ 0x80809
	.long	510395                          @ 0x7c9bb
	.long	495383                          @ 0x78f17
	.long	481229                          @ 0x757cd
	.long	467862                          @ 0x72396
	.long	455217                          @ 0x6f231
	.long	443238                          @ 0x6c366
	.long	431873                          @ 0x69701
	.long	421076                          @ 0x66cd4
	.long	410806                          @ 0x644b6
	.long	401025                          @ 0x61e81
	.long	391698                          @ 0x5fa12
	.long	382796                          @ 0x5d74c
	.long	374290                          @ 0x5b612
	.long	366153                          @ 0x59649
	.long	358362                          @ 0x577da
	.long	350897                          @ 0x55ab1
	.long	343735                          @ 0x53eb7
	.long	336861                          @ 0x523dd
	.long	330256                          @ 0x50a10
	.long	323905                          @ 0x4f141
	.long	317793                          @ 0x4d961
	.long	311908                          @ 0x4c264
	.long	306237                          @ 0x4ac3d
	.long	300769                          @ 0x496e1
	.long	295492                          @ 0x48244
	.long	290397                          @ 0x46e5d
	.long	285475                          @ 0x45b23
	.long	280717                          @ 0x4488d
	.long	276115                          @ 0x43693
	.long	271662                          @ 0x4252e
	.long	267350                          @ 0x41456
	.long	263173                          @ 0x40405
	.long	259124                          @ 0x3f434
	.long	255198                          @ 0x3e4de
	.long	251389                          @ 0x3d5fd
	.long	247692                          @ 0x3c78c
	.long	244102                          @ 0x3b986
	.long	240615                          @ 0x3abe7
	.long	237226                          @ 0x39eaa
	.long	233931                          @ 0x391cb
	.long	230727                          @ 0x38547
	.long	227609                          @ 0x37919
	.long	224574                          @ 0x36d3e
	.long	221619                          @ 0x361b3
	.long	218741                          @ 0x35675
	.long	215937                          @ 0x34b81
	.long	213203                          @ 0x340d3
	.long	210538                          @ 0x3366a
	.long	207939                          @ 0x32c43
	.long	205403                          @ 0x3225b
	.long	202928                          @ 0x318b0
	.long	200513                          @ 0x30f41
	.long	198154                          @ 0x3060a
	.long	195849                          @ 0x2fd09
	.long	193598                          @ 0x2f43e
	.long	191398                          @ 0x2eba6
	.long	189248                          @ 0x2e340
	.long	187145                          @ 0x2db09
	.long	185089                          @ 0x2d301
	.long	183077                          @ 0x2cb25
	.long	181108                          @ 0x2c374
	.long	179181                          @ 0x2bbed
	.long	177295                          @ 0x2b48f
	.long	175449                          @ 0x2ad59
	.long	173640                          @ 0x2a648
	.long	171868                          @ 0x29f5c
	.long	170132                          @ 0x29894
	.long	168431                          @ 0x291ef
	.long	166763                          @ 0x28b6b
	.long	165128                          @ 0x28508
	.long	163525                          @ 0x27ec5
	.long	161953                          @ 0x278a1
	.long	160410                          @ 0x2729a
	.long	158897                          @ 0x26cb1
	.long	157412                          @ 0x266e4
	.long	155954                          @ 0x26132
	.long	154524                          @ 0x25b9c
	.long	153119                          @ 0x2561f
	.long	151739                          @ 0x250bb
	.long	150385                          @ 0x24b71
	.long	149054                          @ 0x2463e
	.long	147746                          @ 0x24122
	.long	146461                          @ 0x23c1d
	.long	145199                          @ 0x2372f
	.long	143958                          @ 0x23256
	.long	142738                          @ 0x22d92
	.long	141538                          @ 0x228e2
	.long	140359                          @ 0x22447
	.long	139199                          @ 0x21fbf
	.long	138058                          @ 0x21b4a
	.long	136936                          @ 0x216e8
	.long	135831                          @ 0x21297
	.long	134745                          @ 0x20e59
	.long	133675                          @ 0x20a2b
	.long	132623                          @ 0x2060f
	.long	131587                          @ 0x20203
	.long	130566                          @ 0x1fe06
	.long	129562                          @ 0x1fa1a
	.long	128573                          @ 0x1f63d
	.long	127599                          @ 0x1f26f
	.long	126640                          @ 0x1eeb0
	.long	125695                          @ 0x1eaff
	.long	124764                          @ 0x1e75c
	.long	123846                          @ 0x1e3c6
	.long	122942                          @ 0x1e03e
	.long	122051                          @ 0x1dcc3
	.long	121173                          @ 0x1d955
	.long	120308                          @ 0x1d5f4
	.long	119454                          @ 0x1d29e
	.long	118613                          @ 0x1cf55
	.long	117784                          @ 0x1cc18
	.long	116966                          @ 0x1c8e6
	.long	116159                          @ 0x1c5bf
	.long	115364                          @ 0x1c2a4
	.long	114579                          @ 0x1bf93
	.long	113805                          @ 0x1bc8d
	.long	113041                          @ 0x1b991
	.long	112287                          @ 0x1b69f
	.long	111544                          @ 0x1b3b8
	.long	110810                          @ 0x1b0da
	.long	110086                          @ 0x1ae06
	.long	109371                          @ 0x1ab3b
	.long	108665                          @ 0x1a879
	.long	107969                          @ 0x1a5c1
	.long	107281                          @ 0x1a311
	.long	106602                          @ 0x1a06a
	.long	105931                          @ 0x19dcb
	.long	105269                          @ 0x19b35
	.long	104615                          @ 0x198a7
	.long	103970                          @ 0x19622
	.long	103332                          @ 0x193a4
	.long	102702                          @ 0x1912e
	.long	102079                          @ 0x18ebf
	.long	101464                          @ 0x18c58
	.long	100857                          @ 0x189f9
	.long	100257                          @ 0x187a1
	.long	99663                           @ 0x1854f
	.long	99077                           @ 0x18305
	.long	98498                           @ 0x180c2
	.long	97925                           @ 0x17e85
	.long	97359                           @ 0x17c4f
	.long	96799                           @ 0x17a1f
	.long	96246                           @ 0x177f6
	.long	95699                           @ 0x175d3
	.long	95159                           @ 0x173b7
	.long	94624                           @ 0x171a0
	.long	94096                           @ 0x16f90
	.long	93573                           @ 0x16d85
	.long	93056                           @ 0x16b80
	.long	92545                           @ 0x16981
	.long	92039                           @ 0x16787
	.long	91539                           @ 0x16593
	.long	91044                           @ 0x163a4
	.long	90554                           @ 0x161ba
	.long	90070                           @ 0x15fd6
	.long	89591                           @ 0x15df7
	.long	89117                           @ 0x15c1d
	.long	88648                           @ 0x15a48
	.long	88184                           @ 0x15878
	.long	87725                           @ 0x156ad
	.long	87270                           @ 0x154e6
	.long	86820                           @ 0x15324
	.long	86375                           @ 0x15167
	.long	85934                           @ 0x14fae
	.long	85498                           @ 0x14dfa
	.long	85066                           @ 0x14c4a
	.long	84639                           @ 0x14a9f
	.long	84216                           @ 0x148f8
	.long	83797                           @ 0x14755
	.long	83382                           @ 0x145b6
	.long	82971                           @ 0x1441b
	.long	82564                           @ 0x14284
	.long	82162                           @ 0x140f2
	.long	81763                           @ 0x13f63
	.long	81368                           @ 0x13dd8
	.long	80977                           @ 0x13c51
	.long	80589                           @ 0x13acd
	.long	80205                           @ 0x1394d
	.long	79825                           @ 0x137d1
	.long	79449                           @ 0x13659
	.long	79076                           @ 0x134e4
	.long	78706                           @ 0x13372
	.long	78340                           @ 0x13204
	.long	77977                           @ 0x13099
	.long	77618                           @ 0x12f32
	.long	77262                           @ 0x12dce
	.long	76909                           @ 0x12c6d
	.long	76560                           @ 0x12b10
	.long	76213                           @ 0x129b5
	.long	75870                           @ 0x1285e
	.long	75530                           @ 0x1270a
	.long	75193                           @ 0x125b9
	.long	74858                           @ 0x1246a
	.long	74527                           @ 0x1231f
	.long	74199                           @ 0x121d7
	.long	73873                           @ 0x12091
	.long	73551                           @ 0x11f4f
	.long	73231                           @ 0x11e0f
	.long	72914                           @ 0x11cd2
	.long	72600                           @ 0x11b98
	.long	72288                           @ 0x11a60
	.long	71979                           @ 0x1192b
	.long	71673                           @ 0x117f9
	.long	71369                           @ 0x116c9
	.long	71068                           @ 0x1159c
	.long	70769                           @ 0x11471
	.long	70473                           @ 0x11349
	.long	70180                           @ 0x11224
	.long	69889                           @ 0x11101
	.long	69600                           @ 0x10fe0
	.long	69313                           @ 0x10ec1
	.long	69029                           @ 0x10da5
	.long	68747                           @ 0x10c8b
	.long	68468                           @ 0x10b74
	.long	68191                           @ 0x10a5f
	.long	67916                           @ 0x1094c
	.long	67643                           @ 0x1083b
	.long	67373                           @ 0x1072d
	.long	67104                           @ 0x10620
	.long	66838                           @ 0x10516
	.long	66574                           @ 0x1040e
	.long	66312                           @ 0x10308
	.long	66052                           @ 0x10204
	.size	RC, 1024

	.type	WB_MAP,%object                  @ @WB_MAP
WB_MAP:
	.ascii	"\000\001\002\003\004\005\006\007\b\t\377\013\013\013\f\f\f\n\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\017\016\r"
	.size	WB_MAP, 256

	.type	COL_X,%object                   @ @COL_X
	.p2align	2, 0x0
COL_X:
	.long	216                             @ 0xd8
	.long	360                             @ 0x168
	.long	504                             @ 0x1f8
	.size	COL_X, 12

	.type	GL_IDX,%object                  @ @GL_IDX
GL_IDX:
	.ascii	"\377\377\f\377\377\377\377\r\377\377\377\020\377\017\013\n\000\001\002\003\004\005\006\007\b\t\016\377\377\377\377\377\377\022\026\377\377\377\021\377\377\377\377\377\377\377\377\025\377\377\377\377\024\023\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377\377"
	.size	GL_IDX, 96

	.type	GL_ADV,%object                  @ @GL_ADV
GL_ADV:
	.ascii	"\000\000\007\000\000\000\000\005\000\000\000\020\000\n\005\006\n\n\n\n\n\n\n\n\n\n\005\000\000\000\000\000\000\013\013\000\000\000\n\000\000\000\000\000\000\000\000\013\000\000\000\000\t\013"
	.zero	42
	.size	GL_ADV, 96

