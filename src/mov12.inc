@ 由 tools/build_c13.py 从 src/mov12.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	mov_avcc_crop                   @ -- Begin function mov_avcc_crop
	.p2align	2
	.type	mov_avcc_crop,%function
mov_avcc_crop:                          @ @mov_avcc_crop
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #412
	mov	r4, #0
	cmp	r1, #8
	blo	.Lm12BB0_8
@ %bb.1:
	ldrb	r7, [r0]
	cmp	r7, #1
	bne	.Lm12BB0_8
@ %bb.2:
	ldrb	r7, [r0, #5]
	and	r7, r7, #31
	cmp	r7, #1
	bne	.Lm12BB0_8
@ %bb.3:
	ldr	r7, [sp, #452]
	cmp	r7, #8
	blo	.Lm12BB0_8
@ %bb.4:
	ldrb	r7, [r0, #6]
	ldrb	r6, [r0, #7]
	orr	r6, r6, r7, lsl #8
	add	r7, r6, #8
	cmp	r7, r1
	bhi	.Lm12BB0_8
@ %bb.5:
	ldr	r5, [sp, #448]
	cmp	r6, #4
	str	r7, [sp, #36]                   @ 4-byte Spill
	mov	r7, #1
	str	r3, [sp, #40]                   @ 4-byte Spill
	strb	r7, [r5]
	ldrb	r7, [r0, #1]
	strb	r7, [r5, #1]
	ldrb	r7, [r0, #2]
	strb	r7, [r5, #2]
	ldrb	r7, [r0, #3]
	strb	r7, [r5, #3]
	ldrb	r7, [r0, #4]
	strb	r7, [r5, #4]
	ldrb	r7, [r0, #5]
	strb	r7, [r5, #5]
	str	r6, [sp, #44]                   @ 4-byte Spill
	blo	.Lm12BB0_7
@ %bb.6:
	ldr	r7, [sp, #44]                   @ 4-byte Reload
	sub	r7, r7, #1
	cmp	r7, #160
	bls	.Lm12BB0_9
.Lm12BB0_7:
	mov	r4, #0
.Lm12BB0_8:
	mov	r0, r4
	add	sp, sp, #412
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lm12BB0_9:
	ldr	r6, [sp, #452]
	add	lr, r0, #9
	mov	r5, #0
	mov	r9, #0
	sub	r6, r6, #8
	str	r6, [sp, #24]                   @ 4-byte Spill
	ldr	r6, [sp, #448]
	add	r6, r6, #8
	str	r6, [sp, #20]                   @ 4-byte Spill
	b	.Lm12BB0_11
.Lm12BB0_10:                               @   in Loop: Header=BB0_11 Depth=1
	mov	r5, #0
	subs	r7, r7, #1
	beq	.Lm12BB0_15
.Lm12BB0_11:                               @ =>This Inner Loop Header: Depth=1
	ldrb	r6, [lr], #1
	cmp	r5, #2
	blo	.Lm12BB0_13
@ %bb.12:                               @   in Loop: Header=BB0_11 Depth=1
	cmp	r6, #3
	beq	.Lm12BB0_10
.Lm12BB0_13:                               @   in Loop: Header=BB0_11 Depth=1
	cmp	r9, #159
	bhi	.Lm12BB0_7
@ %bb.14:                               @   in Loop: Header=BB0_11 Depth=1
	add	r4, sp, #252
	cmp	r6, #0
	strb	r6, [r4, r9]
	mov	r4, #0
	addeq	r4, r5, #1
	add	r9, r9, #1
	mov	r5, r4
	subs	r7, r7, #1
	bne	.Lm12BB0_11
.Lm12BB0_15:
	cmp	r9, #0
	beq	.Lm12BB0_7
@ %bb.16:
	lsls	r11, r9, #3
	ldrb	r10, [sp, #252]
	mov	r4, r11
	mov	r6, r11
	movwne	r4, #1
	eor	r8, r4, #7
	mov	r7, #1
	mov	lr, #2
	andne	r6, lr, r10, lsr #6
	and	r7, r7, r10, lsr r8
	cmp	r4, r9, lsl #3
	mov	r8, #2
	movhs	r8, r4
	eor	r5, r8, #7
	orrlo	r6, r6, r7
	cmp	r8, r9, lsl #3
	lsr	r5, r10, r5
	addlo	r8, r8, #1
	and	r5, lr, r5, lsl #1
	lsl	r7, r6, #2
	orrlo	r7, r5, r6, lsl #2
	mov	lr, #0
	cmp	r8, r9, lsl #3
	bhs	.Lm12BB0_18
@ %bb.17:
	eor	r5, r8, #7
	mov	r6, #1
	mov	r12, #0
	cmp	r11, r4
	and	r5, r6, r10, lsr r5
	add	r8, r8, #1
	movwls	r12, #1
	b	.Lm12BB0_19
.Lm12BB0_18:
	mov	r12, #1
	mov	r5, #0
.Lm12BB0_19:
	orr	r4, r5, r7
	cmp	r8, r11
	str	r11, [sp, #48]                  @ 4-byte Spill
	bhs	.Lm12BB0_21
@ %bb.20:
	add	r7, sp, #252
	eor	r5, r8, #7
	ldrb	r6, [r7, r8, lsr #3]
	add	r8, r8, #1
	lsr	r6, r6, r5
	mov	r5, #2
	and	lr, r5, r6, lsl #1
	b	.Lm12BB0_22
.Lm12BB0_21:
	mov	r12, #1
.Lm12BB0_22:
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	orr	r5, lr, r4, lsl #2
	mov	r6, #0
	cmp	r8, r7
	bhs	.Lm12BB0_24
@ %bb.23:
	add	r7, sp, #252
	mov	r4, #1
	ldrb	lr, [r7, r8, lsr #3]
	eor	r7, r8, #7
	add	r8, r8, #1
	and	r4, r4, lr, lsr r7
	b	.Lm12BB0_25
.Lm12BB0_24:
	mov	r12, #1
	mov	r4, #0
.Lm12BB0_25:
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	orr	r5, r4, r5
	cmp	r8, r7
	bhs	.Lm12BB0_27
@ %bb.26:
	add	r7, sp, #252
	eor	r4, r8, #7
	ldrb	r6, [r7, r8, lsr #3]
	add	r8, r8, #1
	lsr	r6, r6, r4
	mov	r4, #2
	and	r6, r4, r6, lsl #1
	b	.Lm12BB0_28
.Lm12BB0_27:
	mov	r12, #1
.Lm12BB0_28:
	orr	lr, r6, r5, lsl #2
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	mov	r6, #0
	mov	r7, #1
	cmp	r8, r4
	bhs	.Lm12BB0_30
@ %bb.29:
	add	r4, sp, #252
	eor	r6, r8, #7
	ldrb	r5, [r4, r8, lsr #3]
	mov	r4, #1
	add	r8, r8, #1
	and	r6, r4, r5, lsr r6
	b	.Lm12BB0_31
.Lm12BB0_30:
	mov	r12, #1
.Lm12BB0_31:
	ldr	r10, [sp, #48]                  @ 4-byte Reload
	orr	r3, r6, lr
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	cmp	r8, r10
	addlo	r8, r8, #1
	movhs	r12, r7
	cmp	r8, r10
	movhi	r10, r8
	bhs	.Lm12BB0_41
@ %bb.32:
	sub	r11, r10, r8
	mov	r6, #0
	mov	r9, #1
.Lm12BB0_33:                               @ =>This Inner Loop Header: Depth=1
	add	r5, r8, r6
	mov	r7, #7
	bic	r4, r7, r5
	add	r7, sp, #252
	ldrb	lr, [r7, r5, lsr #3]
	tst	r9, lr, lsr r4
	bne	.Lm12BB0_37
@ %bb.34:                               @   in Loop: Header=BB0_33 Depth=1
	cmp	r12, #0
	bne	.Lm12BB0_40
@ %bb.35:                               @   in Loop: Header=BB0_33 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_40
@ %bb.36:                               @   in Loop: Header=BB0_33 Depth=1
	add	r6, r6, #1
	cmp	r11, r6
	bne	.Lm12BB0_33
	b	.Lm12BB0_41
.Lm12BB0_37:
	add	r10, r5, #1
	cmp	r6, #0
	beq	.Lm12BB0_42
@ %bb.38:
	ldr	lr, [sp, #48]                   @ 4-byte Reload
	rsb	r5, r6, #0
	mov	r6, r10
.Lm12BB0_39:                               @ =>This Inner Loop Header: Depth=1
	add	r7, r6, #1
	cmp	r6, lr
	movhs	r12, #1
	movlo	r6, r7
	movlo	r10, r7
	adds	r5, r5, #1
	blo	.Lm12BB0_39
	b	.Lm12BB0_42
.Lm12BB0_40:
	add	r10, r5, #1
.Lm12BB0_41:
	mov	r12, #1
.Lm12BB0_42:
	sub	r5, r3, #44
	cmp	r5, #95
	bhi	.Lm12BB0_57
@ %bb.43:
	adr	r7, .Lm12JTI0_0
	ldr	r6, [r7, r5, lsl #2]
	add	pc, r7, r6
@ %bb.44:
	.p2align	2
.Lm12JTI0_0:
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_116-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
	.long	.Lm12BB0_45-.Lm12JTI0_0
.Lm12BB0_45:
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	subs	r9, r7, r10
	mov	r7, #0
	movlo	r9, r7
	bls	.Lm12BB0_7
@ %bb.46:
	mov	lr, #7
	mov	r8, #1
.Lm12BB0_47:                               @ =>This Inner Loop Header: Depth=1
	add	r5, r10, r7
	add	r6, sp, #252
	bic	r4, lr, r5
	ldrb	r6, [r6, r5, lsr #3]
	tst	r8, r6, lsr r4
	bne	.Lm12BB0_51
@ %bb.48:                               @   in Loop: Header=BB0_47 Depth=1
	cmp	r12, #0
	bne	.Lm12BB0_7
@ %bb.49:                               @   in Loop: Header=BB0_47 Depth=1
	cmp	r7, #30
	bhi	.Lm12BB0_7
@ %bb.50:                               @   in Loop: Header=BB0_47 Depth=1
	add	r7, r7, #1
	cmp	r9, r7
	bne	.Lm12BB0_47
	b	.Lm12BB0_7
.Lm12BB0_51:
	mvn	r6, #0
	add	r10, r5, #1
	lsl	lr, r6, r7
	cmp	r7, #0
	beq	.Lm12BB0_58
@ %bb.52:
	ldr	r6, [sp, #48]                   @ 4-byte Reload
	rsb	r7, r7, #0
	mov	r4, #0
	mov	r8, #7
	mov	r9, #1
	b	.Lm12BB0_55
.Lm12BB0_53:                               @   in Loop: Header=BB0_55 Depth=1
	add	r6, sp, #252
	bic	r5, r8, r10
	ldrb	r6, [r6, r10, lsr #3]
	add	r10, r10, #1
	and	r5, r9, r6, lsr r5
	ldr	r6, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_54:                               @   in Loop: Header=BB0_55 Depth=1
	lsl	r4, r4, #1
	adds	r7, r7, #1
	orr	r4, r5, r4
	bhs	.Lm12BB0_59
.Lm12BB0_55:                               @ =>This Inner Loop Header: Depth=1
	cmp	r10, r6
	blo	.Lm12BB0_53
@ %bb.56:                               @   in Loop: Header=BB0_55 Depth=1
	mov	r12, #1
	mov	r5, #0
	b	.Lm12BB0_54
.Lm12BB0_57:
	cmp	r3, #244
	beq	.Lm12BB0_45
	b	.Lm12BB0_116
.Lm12BB0_58:
	mov	r4, #0
.Lm12BB0_59:
	sub	r7, lr, r4
	cmn	r7, #2
	bne	.Lm12BB0_7
@ %bb.60:
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	cmp	r10, r7
	mov	r11, r7
	movhi	r11, r10
	bhs	.Lm12BB0_66
@ %bb.61:
	sub	r9, r11, r10
	mov	r4, #0
	mov	lr, #7
	mov	r8, #1
.Lm12BB0_62:                               @ =>This Inner Loop Header: Depth=1
	add	r7, r10, r4
	add	r5, sp, #252
	bic	r6, lr, r7
	ldrb	r5, [r5, r7, lsr #3]
	tst	r8, r5, lsr r6
	bne	.Lm12BB0_67
@ %bb.63:                               @   in Loop: Header=BB0_62 Depth=1
	cmp	r12, #0
	bne	.Lm12BB0_70
@ %bb.64:                               @   in Loop: Header=BB0_62 Depth=1
	cmp	r4, #30
	bhi	.Lm12BB0_70
@ %bb.65:                               @   in Loop: Header=BB0_62 Depth=1
	add	r4, r4, #1
	cmp	r9, r4
	bne	.Lm12BB0_62
	b	.Lm12BB0_71
.Lm12BB0_66:
	mov	r12, #1
	mov	r10, r7
	b	.Lm12BB0_73
.Lm12BB0_67:
	add	r11, r7, #1
	cmp	r4, #0
	beq	.Lm12BB0_72
@ %bb.68:
	ldr	r10, [sp, #48]                  @ 4-byte Reload
	rsb	r6, r4, #0
	mov	r7, r11
.Lm12BB0_69:                               @ =>This Inner Loop Header: Depth=1
	add	r5, r7, #1
	cmp	r7, r10
	movhs	r12, #1
	movlo	r7, r5
	movlo	r11, r5
	adds	r6, r6, #1
	blo	.Lm12BB0_69
	b	.Lm12BB0_73
.Lm12BB0_70:
	add	r11, r7, #1
.Lm12BB0_71:
	mov	r12, #1
.Lm12BB0_72:
	ldr	r10, [sp, #48]                  @ 4-byte Reload
.Lm12BB0_73:
	cmp	r11, r10
	movhi	r10, r11
	bhs	.Lm12BB0_83
@ %bb.74:
	sub	r9, r10, r11
	mov	r6, #0
	mov	lr, #7
	mov	r8, #1
.Lm12BB0_75:                               @ =>This Inner Loop Header: Depth=1
	add	r7, r11, r6
	add	r5, sp, #252
	bic	r4, lr, r7
	ldrb	r5, [r5, r7, lsr #3]
	tst	r8, r5, lsr r4
	bne	.Lm12BB0_79
@ %bb.76:                               @   in Loop: Header=BB0_75 Depth=1
	cmp	r12, #0
	bne	.Lm12BB0_82
@ %bb.77:                               @   in Loop: Header=BB0_75 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_82
@ %bb.78:                               @   in Loop: Header=BB0_75 Depth=1
	add	r6, r6, #1
	cmp	r9, r6
	bne	.Lm12BB0_75
	b	.Lm12BB0_83
.Lm12BB0_79:
	add	r10, r7, #1
	cmp	r6, #0
	beq	.Lm12BB0_84
@ %bb.80:
	ldr	lr, [sp, #48]                   @ 4-byte Reload
	rsb	r7, r6, #0
	mov	r6, r10
.Lm12BB0_81:                               @ =>This Inner Loop Header: Depth=1
	add	r5, r6, #1
	cmp	r6, lr
	movhs	r12, #1
	movlo	r6, r5
	movlo	r10, r5
	adds	r7, r7, #1
	blo	.Lm12BB0_81
	b	.Lm12BB0_85
.Lm12BB0_82:
	add	r10, r7, #1
.Lm12BB0_83:
	mov	r12, #1
.Lm12BB0_84:
	ldr	lr, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_85:
	cmp	r10, lr
	addlo	r10, r10, #1
	cmp	r10, lr
	bhs	.Lm12BB0_115
@ %bb.86:
	add	r6, sp, #252
	mov	r7, #7
	bic	r7, r7, r10
	mov	r5, #1
	ldrb	r6, [r6, r10, lsr #3]
	add	r10, r10, #1
	tst	r5, r6, lsr r7
	beq	.Lm12BB0_116
@ %bb.87:
	mov	r5, #0
	b	.Lm12BB0_90
.Lm12BB0_88:                               @   in Loop: Header=BB0_90 Depth=1
	mov	r12, #1
.Lm12BB0_89:                               @   in Loop: Header=BB0_90 Depth=1
	ldr	r5, [sp, #16]                   @ 4-byte Reload
	add	r5, r5, #1
	cmp	r5, #8
	beq	.Lm12BB0_116
.Lm12BB0_90:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_95 Depth 2
                                        @       Child Loop BB0_98 Depth 3
                                        @       Child Loop BB0_108 Depth 3
	ldr	r7, [sp, #48]                   @ 4-byte Reload
	str	r5, [sp, #16]                   @ 4-byte Spill
	cmp	r10, r7
	bhs	.Lm12BB0_88
@ %bb.91:                               @   in Loop: Header=BB0_90 Depth=1
	add	r6, sp, #252
	mov	r7, #7
	bic	r7, r7, r10
	mov	r3, #1
	ldrb	r6, [r6, r10, lsr #3]
	add	r10, r10, #1
	tst	r3, r6, lsr r7
	beq	.Lm12BB0_89
@ %bb.92:                               @   in Loop: Header=BB0_90 Depth=1
	ldr	r8, [sp, #48]                   @ 4-byte Reload
	cmp	r5, #6
	mov	r3, #64
	mov	r9, #0
	movwlo	r3, #16
	mov	r4, #8
	mov	r7, #8
	str	r3, [sp, #28]                   @ 4-byte Spill
	b	.Lm12BB0_95
.Lm12BB0_93:                               @   in Loop: Header=BB0_95 Depth=2
	mov	r7, #0
.Lm12BB0_94:                               @   in Loop: Header=BB0_95 Depth=2
	add	r9, r9, #1
	cmp	r9, r3
	beq	.Lm12BB0_89
.Lm12BB0_95:                               @   Parent Loop BB0_90 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB0_98 Depth 3
                                        @       Child Loop BB0_108 Depth 3
	cmp	r7, #0
	beq	.Lm12BB0_93
@ %bb.96:                               @   in Loop: Header=BB0_95 Depth=2
	cmp	r10, r8
	mov	r6, #0
	movhi	r8, r10
	bhs	.Lm12BB0_103
@ %bb.97:                               @   in Loop: Header=BB0_95 Depth=2
	sub	r6, r8, r10
	mov	r11, #0
	mov	lr, #0
	str	r4, [sp, #32]                   @ 4-byte Spill
.Lm12BB0_98:                               @   Parent Loop BB0_90 Depth=1
                                        @     Parent Loop BB0_95 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r5, r10, lr
	add	r7, sp, #252
	mov	r4, #7
	mov	r3, #1
	ldrb	r7, [r7, r5, lsr #3]
	bic	r4, r4, r5
	tst	r3, r7, lsr r4
	bne	.Lm12BB0_104
@ %bb.99:                               @   in Loop: Header=BB0_98 Depth=3
	cmp	r12, #0
	bne	.Lm12BB0_111
@ %bb.100:                              @   in Loop: Header=BB0_98 Depth=3
	cmp	lr, #30
	bhi	.Lm12BB0_111
@ %bb.101:                              @   in Loop: Header=BB0_98 Depth=3
	add	lr, lr, #1
	sub	r11, r11, #1
	cmp	r6, lr
	bne	.Lm12BB0_98
@ %bb.102:                              @   in Loop: Header=BB0_95 Depth=2
	mov	r6, #0
	mov	r10, r8
	b	.Lm12BB0_112
.Lm12BB0_103:                              @   in Loop: Header=BB0_95 Depth=2
	mov	r10, r8
	mov	r12, #1
	b	.Lm12BB0_114
.Lm12BB0_104:                              @   in Loop: Header=BB0_95 Depth=2
	add	r10, r5, #1
	mov	r8, #0
	cmp	lr, #0
	beq	.Lm12BB0_110
@ %bb.105:                              @   in Loop: Header=BB0_95 Depth=2
	ldr	r6, [sp, #48]                   @ 4-byte Reload
	b	.Lm12BB0_108
.Lm12BB0_106:                              @   in Loop: Header=BB0_108 Depth=3
	add	r5, sp, #252
	mov	r4, #7
	bic	r4, r4, r10
	mov	r3, #1
	ldrb	r5, [r5, r10, lsr #3]
	add	r10, r10, #1
	and	r5, r3, r5, lsr r4
.Lm12BB0_107:                              @   in Loop: Header=BB0_108 Depth=3
	lsl	r4, r8, #1
	orr	r8, r5, r4
	adds	r11, r11, #1
	bhs	.Lm12BB0_110
.Lm12BB0_108:                              @   Parent Loop BB0_90 Depth=1
                                        @     Parent Loop BB0_95 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	cmp	r10, r6
	blo	.Lm12BB0_106
@ %bb.109:                              @   in Loop: Header=BB0_108 Depth=3
	mov	r12, #1
	mov	r5, #0
	b	.Lm12BB0_107
.Lm12BB0_110:                              @   in Loop: Header=BB0_95 Depth=2
	mvn	r4, #0
	mvn	r7, r4, lsl lr
	add	r6, r8, r7
	b	.Lm12BB0_113
.Lm12BB0_111:                              @   in Loop: Header=BB0_95 Depth=2
	add	r10, r5, #1
	mov	r6, #0
.Lm12BB0_112:                              @   in Loop: Header=BB0_95 Depth=2
	mov	r12, #1
.Lm12BB0_113:                              @   in Loop: Header=BB0_95 Depth=2
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	ldr	r4, [sp, #32]                   @ 4-byte Reload
.Lm12BB0_114:                              @   in Loop: Header=BB0_95 Depth=2
	add	r5, r6, #1
	tst	r6, #1
	lsr	r7, r6, #1
	ldr	r8, [sp, #48]                   @ 4-byte Reload
	lsr	r5, r5, #1
	rsbeq	r5, r7, #0
	add	r7, r5, r4
	uxtb	r7, r7
	cmp	r7, #0
	movne	r4, r7
	b	.Lm12BB0_94
.Lm12BB0_115:
	mov	r12, #1
.Lm12BB0_116:
	ldr	r11, [sp, #48]                  @ 4-byte Reload
	cmp	r10, r11
	movhi	r11, r10
	bhs	.Lm12BB0_126
@ %bb.117:
	sub	r9, r11, r10
	mov	r6, #0
	mov	lr, #7
	mov	r8, #1
.Lm12BB0_118:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r10, r6
	add	r5, sp, #252
	bic	r4, lr, r7
	ldrb	r5, [r5, r7, lsr #3]
	tst	r8, r5, lsr r4
	bne	.Lm12BB0_122
@ %bb.119:                              @   in Loop: Header=BB0_118 Depth=1
	cmp	r12, #0
	bne	.Lm12BB0_125
@ %bb.120:                              @   in Loop: Header=BB0_118 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_125
@ %bb.121:                              @   in Loop: Header=BB0_118 Depth=1
	add	r6, r6, #1
	cmp	r9, r6
	bne	.Lm12BB0_118
	b	.Lm12BB0_126
.Lm12BB0_122:
	add	r11, r7, #1
	cmp	r6, #0
	beq	.Lm12BB0_181
@ %bb.123:
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	rsb	r6, r6, #0
	mov	r7, r11
	mov	r9, r12
.Lm12BB0_124:                              @ =>This Inner Loop Header: Depth=1
	add	r5, r7, #1
	cmp	r7, r4
	movhs	r9, #1
	movlo	r7, r5
	movlo	r11, r5
	adds	r6, r6, #1
	blo	.Lm12BB0_124
	b	.Lm12BB0_127
.Lm12BB0_125:
	add	r11, r7, #1
.Lm12BB0_126:
	mov	r9, #1
	ldr	r4, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_127:
	cmp	r11, r4
	mov	lr, r4
	movhi	lr, r11
	bhs	.Lm12BB0_133
@ %bb.128:
	sub	r10, lr, r11
	mov	r6, #0
	mov	r8, #7
	mov	r12, #1
.Lm12BB0_129:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r11, r6
	add	r4, sp, #252
	bic	r5, r8, r7
	ldrb	r4, [r4, r7, lsr #3]
	tst	r12, r4, lsr r5
	bne	.Lm12BB0_134
@ %bb.130:                              @   in Loop: Header=BB0_129 Depth=1
	cmp	r9, #0
	bne	.Lm12BB0_140
@ %bb.131:                              @   in Loop: Header=BB0_129 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_140
@ %bb.132:                              @   in Loop: Header=BB0_129 Depth=1
	add	r6, r6, #1
	cmp	r10, r6
	bne	.Lm12BB0_129
	b	.Lm12BB0_141
.Lm12BB0_133:
	mov	r9, #1
	b	.Lm12BB0_143
.Lm12BB0_134:
	mvn	r5, #0
	add	r11, r7, #1
	mvn	lr, r5, lsl r6
	cmp	r6, #0
	beq	.Lm12BB0_182
@ %bb.135:
	rsb	r7, r6, #0
	mov	r6, #0
	mov	r8, #7
	mov	r5, #1
	b	.Lm12BB0_138
.Lm12BB0_136:                              @   in Loop: Header=BB0_138 Depth=1
	add	r4, sp, #252
	bic	r10, r8, r11
	ldrb	r4, [r4, r11, lsr #3]
	add	r11, r11, #1
	and	r4, r5, r4, lsr r10
.Lm12BB0_137:                              @   in Loop: Header=BB0_138 Depth=1
	lsl	r6, r6, #1
	adds	r7, r7, #1
	orr	r6, r4, r6
	bhs	.Lm12BB0_183
.Lm12BB0_138:                              @ =>This Inner Loop Header: Depth=1
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	cmp	r11, r4
	blo	.Lm12BB0_136
@ %bb.139:                              @   in Loop: Header=BB0_138 Depth=1
	mov	r9, #1
	mov	r4, #0
	b	.Lm12BB0_137
.Lm12BB0_140:
	add	lr, r7, #1
.Lm12BB0_141:
	mov	r9, #1
.Lm12BB0_142:
	ldr	r4, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_143:
	cmp	lr, r4
	mov	r11, r4
	movhi	r11, lr
	bhs	.Lm12BB0_153
@ %bb.144:
	sub	r10, r11, lr
	mov	r6, #0
	mov	r8, #7
	mov	r12, #1
.Lm12BB0_145:                              @ =>This Inner Loop Header: Depth=1
	add	r7, lr, r6
	add	r5, sp, #252
	bic	r4, r8, r7
	ldrb	r5, [r5, r7, lsr #3]
	tst	r12, r5, lsr r4
	bne	.Lm12BB0_149
@ %bb.146:                              @   in Loop: Header=BB0_145 Depth=1
	cmp	r9, #0
	bne	.Lm12BB0_152
@ %bb.147:                              @   in Loop: Header=BB0_145 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_152
@ %bb.148:                              @   in Loop: Header=BB0_145 Depth=1
	add	r6, r6, #1
	cmp	r10, r6
	bne	.Lm12BB0_145
	b	.Lm12BB0_153
.Lm12BB0_149:
	add	r11, r7, #1
	cmp	r6, #0
	beq	.Lm12BB0_154
@ %bb.150:
	ldr	r5, [sp, #48]                   @ 4-byte Reload
	rsb	r7, r6, #0
	mov	r4, r11
.Lm12BB0_151:                              @ =>This Inner Loop Header: Depth=1
	add	r6, r4, #1
	cmp	r4, r5
	movhs	r9, #1
	movlo	r4, r6
	movlo	r11, r6
	adds	r7, r7, #1
	blo	.Lm12BB0_151
	b	.Lm12BB0_154
.Lm12BB0_152:
	add	r11, r7, #1
.Lm12BB0_153:
	mov	r9, #1
.Lm12BB0_154:
	ldr	r6, [sp, #48]                   @ 4-byte Reload
	mov	r12, #1
	cmp	r11, r6
	mov	r10, r6
	movhi	r10, r11
	bhs	.Lm12BB0_160
@ %bb.155:
	sub	r8, r10, r11
	mov	r7, #0
	mov	r3, #7
.Lm12BB0_156:                              @ =>This Inner Loop Header: Depth=1
	add	r4, r11, r7
	add	r6, sp, #252
	bic	r5, r3, r4
	ldrb	lr, [r6, r4, lsr #3]
	tst	r12, lr, lsr r5
	bne	.Lm12BB0_161
@ %bb.157:                              @   in Loop: Header=BB0_156 Depth=1
	ldr	r6, [sp, #48]                   @ 4-byte Reload
	cmp	r9, #0
	bne	.Lm12BB0_164
@ %bb.158:                              @   in Loop: Header=BB0_156 Depth=1
	cmp	r7, #30
	bhi	.Lm12BB0_164
@ %bb.159:                              @   in Loop: Header=BB0_156 Depth=1
	add	r7, r7, #1
	cmp	r8, r7
	bne	.Lm12BB0_156
	b	.Lm12BB0_165
.Lm12BB0_160:
	mov	r8, #1
	b	.Lm12BB0_166
.Lm12BB0_161:
	ldr	r6, [sp, #48]                   @ 4-byte Reload
	add	r10, r4, #1
	mov	r12, #1
	cmp	r7, #0
	beq	.Lm12BB0_185
@ %bb.162:
	rsb	r4, r7, #0
	mov	r5, r10
	mov	r8, r9
.Lm12BB0_163:                              @ =>This Inner Loop Header: Depth=1
	add	r7, r5, #1
	cmp	r5, r6
	movhs	r8, #1
	movlo	r5, r7
	movlo	r10, r7
	adds	r4, r4, #1
	blo	.Lm12BB0_163
	b	.Lm12BB0_166
.Lm12BB0_164:
	add	r10, r4, #1
.Lm12BB0_165:
	mov	r8, #1
	mov	r12, #1
.Lm12BB0_166:
	cmp	r10, r6
	addlo	r10, r10, #1
	movhs	r8, r12
	cmp	r6, r10
	mov	r11, r10
	movhi	r11, r6
	cmp	r10, r6
	bhs	.Lm12BB0_172
@ %bb.167:
	sub	r9, r11, r10
	mov	r7, #0
	mov	lr, #7
	mov	r12, #1
.Lm12BB0_168:                              @ =>This Inner Loop Header: Depth=1
	add	r5, r10, r7
	add	r6, sp, #252
	bic	r4, lr, r5
	ldrb	r6, [r6, r5, lsr #3]
	tst	r12, r6, lsr r4
	bne	.Lm12BB0_173
@ %bb.169:                              @   in Loop: Header=BB0_168 Depth=1
	cmp	r8, #0
	bne	.Lm12BB0_179
@ %bb.170:                              @   in Loop: Header=BB0_168 Depth=1
	cmp	r7, #30
	bhi	.Lm12BB0_179
@ %bb.171:                              @   in Loop: Header=BB0_168 Depth=1
	add	r7, r7, #1
	cmp	r9, r7
	bne	.Lm12BB0_168
	b	.Lm12BB0_180
.Lm12BB0_172:
	mov	r7, #1
	mov	r8, #1
	b	.Lm12BB0_189
.Lm12BB0_173:
	mvn	r6, #0
	add	r11, r5, #1
	lsl	lr, r6, r7
	cmp	r7, #0
	beq	.Lm12BB0_186
@ %bb.174:
	rsb	r7, r7, #0
	mov	r6, #0
	mov	r12, #7
	mov	r9, #1
	b	.Lm12BB0_177
.Lm12BB0_175:                              @   in Loop: Header=BB0_177 Depth=1
	add	r5, sp, #252
	bic	r4, r12, r11
	ldrb	r5, [r5, r11, lsr #3]
	add	r11, r11, #1
	and	r5, r9, r5, lsr r4
.Lm12BB0_176:                              @   in Loop: Header=BB0_177 Depth=1
	lsl	r4, r6, #1
	orr	r6, r5, r4
	adds	r7, r7, #1
	bhs	.Lm12BB0_187
.Lm12BB0_177:                              @ =>This Inner Loop Header: Depth=1
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	cmp	r11, r4
	blo	.Lm12BB0_175
@ %bb.178:                              @   in Loop: Header=BB0_177 Depth=1
	mov	r8, #1
	mov	r5, #0
	b	.Lm12BB0_176
.Lm12BB0_179:
	add	r11, r5, #1
.Lm12BB0_180:
	mov	r8, #1
	mov	r7, #1
	b	.Lm12BB0_188
.Lm12BB0_181:
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	mov	r9, r12
	b	.Lm12BB0_127
.Lm12BB0_182:
	mov	r6, #0
.Lm12BB0_183:
	adds	r7, r6, lr
	beq	.Lm12BB0_241
@ %bb.184:
	cmp	r7, #1
	beq	.Lm12BB0_7
	b	.Lm12BB0_154
.Lm12BB0_185:
	mov	r8, r9
	b	.Lm12BB0_166
.Lm12BB0_186:
	mov	r6, #0
.Lm12BB0_187:
	sub	r7, lr, r6
	movw	r6, #65416
	bic	r7, r7, #-268435456
	movt	r6, #4095
	subs	r7, r7, r6
	movwne	r7, #1
.Lm12BB0_188:
	ldr	r6, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_189:
	str	r7, [sp, #32]                   @ 4-byte Spill
	subs	lr, r6, r11
	mov	r6, #0
	movlo	lr, r6
	bls	.Lm12BB0_7
@ %bb.190:
	mov	r12, #7
	mov	r9, #1
.Lm12BB0_191:                              @ =>This Inner Loop Header: Depth=1
	add	r5, r11, r6
	add	r7, sp, #252
	bic	r4, r12, r5
	ldrb	r7, [r7, r5, lsr #3]
	tst	r9, r7, lsr r4
	bne	.Lm12BB0_195
@ %bb.192:                              @   in Loop: Header=BB0_191 Depth=1
	cmp	r8, #0
	bne	.Lm12BB0_201
@ %bb.193:                              @   in Loop: Header=BB0_191 Depth=1
	cmp	r6, #30
	bhi	.Lm12BB0_201
@ %bb.194:                              @   in Loop: Header=BB0_191 Depth=1
	add	r6, r6, #1
	cmp	lr, r6
	bne	.Lm12BB0_191
	b	.Lm12BB0_7
.Lm12BB0_195:
	mvn	r7, #0
	add	lr, r5, #1
	lsl	r12, r7, r6
	cmp	r6, #0
	beq	.Lm12BB0_202
@ %bb.196:
	rsb	r6, r6, #0
	mov	r7, #0
	mov	r9, #7
	mov	r10, #1
	b	.Lm12BB0_199
.Lm12BB0_197:                              @   in Loop: Header=BB0_199 Depth=1
	add	r4, sp, #252
	bic	r5, r9, lr
	ldrb	r4, [r4, lr, lsr #3]
	add	lr, lr, #1
	and	r5, r10, r4, lsr r5
.Lm12BB0_198:                              @   in Loop: Header=BB0_199 Depth=1
	lsl	r4, r7, #1
	orr	r7, r5, r4
	adds	r6, r6, #1
	bhs	.Lm12BB0_203
.Lm12BB0_199:                              @ =>This Inner Loop Header: Depth=1
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	cmp	lr, r4
	blo	.Lm12BB0_197
@ %bb.200:                              @   in Loop: Header=BB0_199 Depth=1
	mov	r8, #1
	mov	r5, #0
	b	.Lm12BB0_198
.Lm12BB0_201:
	add	lr, r5, #1
	mov	r8, #1
	mov	r12, #1
	b	.Lm12BB0_204
.Lm12BB0_202:
	mov	r7, #0
.Lm12BB0_203:
	movw	r5, #65416
	sub	r4, r12, r7
	movt	r5, #4095
	bic	r4, r4, #-268435456
	orr	r5, r5, #52
	subs	r12, r4, r5
	movwne	r12, #1
.Lm12BB0_204:
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	cmp	lr, r4
	bhs	.Lm12BB0_7
@ %bb.205:
	add	r5, sp, #252
	mov	r4, #7
	bic	r4, r4, lr
	mov	r9, #1
	ldrb	r5, [r5, lr, lsr #3]
	tst	r9, r5, lsr r4
	beq	.Lm12BB0_7
@ %bb.206:
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	add	r6, lr, #1
	cmp	r6, r4
	addlo	r6, lr, #2
	movlo	r9, r8
	cmp	r6, r4
	bhs	.Lm12BB0_7
@ %bb.207:
	add	r7, sp, #252
	mov	r3, #7
	bic	r4, r3, r6
	mov	r11, #1
	ldrb	r5, [r7, r6, lsr #3]
	tst	r11, r5, lsr r4
	beq	.Lm12BB0_7
@ %bb.208:
	ldr	r5, [sp, #48]                   @ 4-byte Reload
	add	r10, r6, #1
	str	r1, [sp, #8]                    @ 4-byte Spill
	add	r1, sp, #68
	str	r12, [sp, #16]                  @ 4-byte Spill
	mov	r12, #0
	mov	lr, #0
	str	r0, [sp, #12]                   @ 4-byte Spill
	str	r6, [sp, #28]                   @ 4-byte Spill
	b	.Lm12BB0_211
.Lm12BB0_209:                              @   in Loop: Header=BB0_211 Depth=1
	mov	r10, r4
.Lm12BB0_210:                              @   in Loop: Header=BB0_211 Depth=1
	str	r12, [r1, lr, lsl #2]
	add	lr, lr, #1
	mov	r9, #1
	cmp	lr, #4
	beq	.Lm12BB0_7
.Lm12BB0_211:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_213 Depth 2
                                        @     Child Loop BB0_222 Depth 2
	cmp	r10, r5
	mov	r4, r5
	movhi	r4, r10
	bhs	.Lm12BB0_209
@ %bb.212:                              @   in Loop: Header=BB0_211 Depth=1
	sub	r5, r4, r10
	mov	r1, #0
	mov	r8, #0
.Lm12BB0_213:                              @   Parent Loop BB0_211 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r6, r10, r8
	add	r7, sp, #252
	bic	r0, r3, r6
	ldrb	r7, [r7, r6, lsr #3]
	tst	r11, r7, lsr r0
	bne	.Lm12BB0_218
@ %bb.214:                              @   in Loop: Header=BB0_213 Depth=2
	cmp	r9, #0
	bne	.Lm12BB0_224
@ %bb.215:                              @   in Loop: Header=BB0_213 Depth=2
	cmp	r8, #30
	bhi	.Lm12BB0_224
@ %bb.216:                              @   in Loop: Header=BB0_213 Depth=2
	add	r8, r8, #1
	sub	r1, r1, #1
	cmp	r5, r8
	bne	.Lm12BB0_213
@ %bb.217:                              @   in Loop: Header=BB0_211 Depth=1
	mov	r10, r4
	b	.Lm12BB0_225
.Lm12BB0_218:                              @   in Loop: Header=BB0_211 Depth=1
	add	r10, r6, #1
	mov	r3, #7
	mov	r12, #0
	cmp	r8, #0
	beq	.Lm12BB0_226
@ %bb.219:                              @   in Loop: Header=BB0_211 Depth=1
	ldr	r5, [sp, #48]                   @ 4-byte Reload
	b	.Lm12BB0_222
.Lm12BB0_220:                              @   in Loop: Header=BB0_222 Depth=2
	add	r4, sp, #252
	bic	r0, r3, r10
	ldrb	r4, [r4, r10, lsr #3]
	add	r10, r10, #1
	and	r4, r11, r4, lsr r0
.Lm12BB0_221:                              @   in Loop: Header=BB0_222 Depth=2
	lsl	r0, r12, #1
	orr	r12, r4, r0
	adds	r1, r1, #1
	bhs	.Lm12BB0_227
.Lm12BB0_222:                              @   Parent Loop BB0_211 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	cmp	r10, r5
	blo	.Lm12BB0_220
@ %bb.223:                              @   in Loop: Header=BB0_222 Depth=2
	mov	r9, #1
	mov	r4, #0
	b	.Lm12BB0_221
.Lm12BB0_224:                              @   in Loop: Header=BB0_211 Depth=1
	add	r10, r6, #1
.Lm12BB0_225:                              @   in Loop: Header=BB0_211 Depth=1
	ldr	r5, [sp, #48]                   @ 4-byte Reload
	add	r1, sp, #68
	b	.Lm12BB0_210
.Lm12BB0_226:                              @   in Loop: Header=BB0_211 Depth=1
	ldr	r5, [sp, #48]                   @ 4-byte Reload
.Lm12BB0_227:                              @   in Loop: Header=BB0_211 Depth=1
	mvn	r0, #0
	add	r1, sp, #68
	mvn	r0, r0, lsl r8
	mov	r3, #7
	add	r0, r12, r0
	str	r0, [r1, lr, lsl #2]
	add	lr, lr, #1
	mov	r12, #0
	cmp	lr, #4
	bne	.Lm12BB0_211
@ %bb.228:
	cmp	r9, #0
	bne	.Lm12BB0_7
@ %bb.229:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	orr	r0, r0, r1
	tst	r0, #1
	ldreq	r0, [sp, #68]
	cmpeq	r0, #0
	bne	.Lm12BB0_7
@ %bb.230:
	ldr	r0, [sp, #72]
	cmp	r0, #0
	ldreq	r0, [sp, #76]
	cmpeq	r0, #0
	bne	.Lm12BB0_7
@ %bb.231:
	ldr	r0, [sp, #80]
	cmp	r0, #4
	tsteq	r2, #3
	bne	.Lm12BB0_7
@ %bb.232:
	cmp	r2, #1920
	ldrls	r1, [sp, #40]                   @ 4-byte Reload
	movwls	r0, #1080
	cmpls	r1, r0
	bhi	.Lm12BB0_7
@ %bb.233:
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	cmp	r0, #64
	cmphs	r2, #64
	blo	.Lm12BB0_7
@ %bb.234:
	ldr	r0, [sp, #40]                   @ 4-byte Reload
	ands	r0, r0, #3
	bne	.Lm12BB0_7
@ %bb.235:
	cmp	r10, r5
	mov	r0, r5
	movlo	r0, r10
	cmp	r5, r10
	bls	.Lm12BB0_239
@ %bb.236:
	ldr	r8, [sp, #48]                   @ 4-byte Reload
	mov	r1, #7
	mov	r7, #1
.Lm12BB0_237:                              @ =>This Inner Loop Header: Depth=1
	sub	r6, r8, #1
	add	r4, sp, #252
	bic	r5, r1, r6
	ldrb	r4, [r4, r6, lsr #3]
	tst	r7, r4, lsr r5
	bne	.Lm12BB0_240
@ %bb.238:                              @   in Loop: Header=BB0_237 Depth=1
	mov	r8, r6
	cmp	r6, r10
	bhi	.Lm12BB0_237
.Lm12BB0_239:
	mov	r8, r0
.Lm12BB0_240:
	mov	r0, #168
	add	r11, sp, #84
	str	r0, [sp, #56]
	mov	r0, #0
	mov	r1, #0
	mov	r12, #7
	mov	lr, #1
	mov	r9, #0
	str	r11, [sp, #52]
	str	r0, [sp, #32]                   @ 4-byte Spill
	b	.Lm12BB0_244
.Lm12BB0_241:
	mov	lr, r11
	b	.Lm12BB0_142
.Lm12BB0_242:                              @   in Loop: Header=BB0_244 Depth=1
	ands	r6, r0, #7
	lsr	r5, r0, #3
	add	r0, r0, #1
	eor	r6, r6, #7
	ldrbne	r7, [r11, r5]
	moveq	r7, #0
	orr	r4, r7, r4, lsl r6
	strb	r4, [r11, r5]
.Lm12BB0_243:                              @   in Loop: Header=BB0_244 Depth=1
	ldr	r4, [sp, #28]                   @ 4-byte Reload
	subs	r4, r4, #1
	str	r4, [sp, #28]                   @ 4-byte Spill
	beq	.Lm12BB0_249
.Lm12BB0_244:                              @ =>This Inner Loop Header: Depth=1
	ldr	r4, [sp, #48]                   @ 4-byte Reload
	cmp	r1, r4
	bhs	.Lm12BB0_246
@ %bb.245:                              @   in Loop: Header=BB0_244 Depth=1
	add	r5, sp, #252
	bic	r4, r12, r1
	ldrb	r5, [r5, r1, lsr #3]
	add	r1, r1, #1
	and	r4, lr, r5, lsr r4
	b	.Lm12BB0_247
.Lm12BB0_246:                              @   in Loop: Header=BB0_244 Depth=1
	mov	r4, #1
	str	r4, [sp, #32]                   @ 4-byte Spill
	mov	r4, #0
.Lm12BB0_247:                              @   in Loop: Header=BB0_244 Depth=1
	lsr	r5, r0, #6
	cmp	r5, #20
	bls	.Lm12BB0_242
@ %bb.248:                              @   in Loop: Header=BB0_244 Depth=1
	mov	r9, #1
	b	.Lm12BB0_243
.Lm12BB0_249:
	ldr	r3, [sp, #40]                   @ 4-byte Reload
	movw	r1, #1080
	str	r9, [sp, #64]
	cmp	r0, #1344
	sub	r1, r1, r3
	rsb	r3, r3, #1088
	str	r0, [sp, #60]
	lsr	r3, r3, #1
	sub	r4, r3, r1, lsr #2
	lsr	r5, r1, #2
	rsb	r1, r2, #1920
	lsr	r6, r1, #2
	bhs	.Lm12BB0_251
@ %bb.250:
	ands	r2, r0, #7
	lsr	r1, r0, #3
	eor	r2, r2, #7
	ldrbne	r3, [r11, r1]
	mov	r7, #1
	moveq	r3, #0
	orr	r2, r3, r7, lsl r2
	add	r0, r0, #1
	strb	r2, [r11, r1]
	str	r0, [sp, #60]
	b	.Lm12BB0_252
.Lm12BB0_251:
	mov	r0, #1
	str	r0, [sp, #64]
.Lm12BB0_252:
	add	r7, sp, #52
	mov	r1, r6
	mov	r0, r7
	bl	wrue
	mov	r0, r7
	mov	r1, r6
	bl	wrue
	mov	r0, r7
	mov	r1, r5
	bl	wrue
	mov	r0, r7
	mov	r1, r4
	bl	wrue
	ldr	r0, [sp, #60]
	cmp	r8, r10
	ldr	r1, [sp, #64]
	bls	.Lm12BB0_260
@ %bb.253:
	ldr	r3, [sp, #56]
	sub	r2, r8, r10
	ldr	r8, [sp, #52]
	mov	r12, #7
	mov	lr, #1
	lsl	r7, r3, #3
	b	.Lm12BB0_255
.Lm12BB0_254:                              @   in Loop: Header=BB0_255 Depth=1
	ands	r5, r0, #7
	lsr	r6, r0, #3
	ldrbne	r3, [r8, r6]
	add	r0, r0, #1
	eor	r5, r5, #7
	moveq	r3, #0
	orr	r3, r3, r4, lsl r5
	strb	r3, [r8, r6]
	subs	r2, r2, #1
	beq	.Lm12BB0_260
.Lm12BB0_255:                              @ =>This Inner Loop Header: Depth=1
	ldr	r3, [sp, #48]                   @ 4-byte Reload
	mov	r4, #0
	cmp	r10, r3
	bhs	.Lm12BB0_257
@ %bb.256:                              @   in Loop: Header=BB0_255 Depth=1
	add	r4, sp, #252
	bic	r3, r12, r10
	ldrb	r4, [r4, r10, lsr #3]
	add	r10, r10, #1
	and	r4, lr, r4, lsr r3
	b	.Lm12BB0_258
.Lm12BB0_257:                              @   in Loop: Header=BB0_255 Depth=1
	mov	r3, #1
	str	r3, [sp, #32]                   @ 4-byte Spill
.Lm12BB0_258:                              @   in Loop: Header=BB0_255 Depth=1
	cmp	r0, r7
	blo	.Lm12BB0_254
@ %bb.259:                              @   in Loop: Header=BB0_255 Depth=1
	mov	r1, #1
	subs	r2, r2, #1
	bne	.Lm12BB0_255
.Lm12BB0_260:
	tst	r0, #7
	beq	.Lm12BB0_263
@ %bb.261:
	ldr	r2, [sp, #56]
	lsl	r2, r2, #3
.Lm12BB0_262:                              @ =>This Inner Loop Header: Depth=1
	cmp	r0, r2
	addlo	r0, r0, #1
	movhs	r1, #1
	tst	r0, #7
	bne	.Lm12BB0_262
.Lm12BB0_263:
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	orrs	r1, r1, r2
	bne	.Lm12BB0_7
@ %bb.264:
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	cmp	r1, #0
	beq	.Lm12BB0_7
@ %bb.265:
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	cmp	r0, #0
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	ldrb	r1, [r1, #8]
	strb	r1, [r2]
	beq	.Lm12BB0_275
@ %bb.266:
	lsr	r0, r0, #3
	mov	r6, #1
	cmp	r0, #1
	mov	r2, #0
	movls	r0, r6
	mov	r3, #3
	mov	r5, #0
.Lm12BB0_267:                              @ =>This Inner Loop Header: Depth=1
	ldrb	r7, [r11, r2]
	cmp	r5, #2
	blo	.Lm12BB0_271
@ %bb.268:                              @   in Loop: Header=BB0_267 Depth=1
	cmp	r7, #3
	bhi	.Lm12BB0_271
@ %bb.269:                              @   in Loop: Header=BB0_267 Depth=1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	cmp	r6, r1
	bhs	.Lm12BB0_7
@ %bb.270:                              @   in Loop: Header=BB0_267 Depth=1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	strb	r3, [r1, r6]
	add	r1, r6, #1
	mov	r6, #0
	b	.Lm12BB0_272
.Lm12BB0_271:                              @   in Loop: Header=BB0_267 Depth=1
	mov	r1, r6
	mov	r6, r5
.Lm12BB0_272:                              @   in Loop: Header=BB0_267 Depth=1
	ldr	r5, [sp, #24]                   @ 4-byte Reload
	cmp	r1, r5
	bhs	.Lm12BB0_7
@ %bb.273:                              @   in Loop: Header=BB0_267 Depth=1
	ldr	r5, [sp, #20]                   @ 4-byte Reload
	cmp	r7, #0
	add	r2, r2, #1
	strb	r7, [r5, r1]
	mov	r5, #0
	addeq	r5, r6, #1
	add	r6, r1, #1
	cmp	r0, r2
	bne	.Lm12BB0_267
@ %bb.274:
	mov	r4, #0
	movw	r2, #65534
	cmp	r1, r2
	bhi	.Lm12BB0_8
	b	.Lm12BB0_276
.Lm12BB0_275:
	mov	r6, #1
.Lm12BB0_276:
	ldr	r1, [sp, #448]
	lsr	r0, r6, #8
	add	r5, r6, #8
	mov	r4, #0
	strb	r0, [r1, #6]
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	strb	r6, [r1, #7]
	sub	r7, r0, #8
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	ldr	r6, [sp, #452]
	sub	r2, r7, r0
	add	r1, r5, r2
	cmp	r1, r6
	bhi	.Lm12BB0_8
@ %bb.277:
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	cmp	r7, r0
	beq	.Lm12BB0_280
@ %bb.278:
	ldr	r0, [sp, #448]
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	ldr	r7, [sp, #36]                   @ 4-byte Reload
	add	r0, r0, r5
	add	r3, r3, r7
.Lm12BB0_279:                              @ =>This Inner Loop Header: Depth=1
	ldrb	r7, [r3], #1
	subs	r2, r2, #1
	strb	r7, [r0], #1
	bne	.Lm12BB0_279
.Lm12BB0_280:
	mov	r4, r1
	b	.Lm12BB0_8
.Lm12func_end0:
	.size	mov_avcc_crop, .Lm12func_end0-mov_avcc_crop
                                        @ -- End function
	.p2align	2                               @ -- Begin function wrue
	.type	wrue,%function
wrue:                                   @ @wrue
@ %bb.0:
	push	{r4, r5, r6, r7, r11, lr}
	add	r1, r1, #1
	clz	r12, r1
	subs	r3, r12, #31
	beq	.Lm12BB1_7
@ %bb.1:
	ldr	r2, [r0, #8]
	mov	lr, #0
	mov	r4, #1
	b	.Lm12BB1_3
.Lm12BB1_2:                                @   in Loop: Header=BB1_3 Depth=1
	str	r4, [r0, #12]
	adds	r3, r3, #1
	bhs	.Lm12BB1_7
.Lm12BB1_3:                                @ =>This Inner Loop Header: Depth=1
	ldr	r5, [r0, #4]
	cmp	r2, r5, lsl #3
	bhs	.Lm12BB1_2
@ %bb.4:                                @   in Loop: Header=BB1_3 Depth=1
	tst	r2, #7
	bne	.Lm12BB1_6
@ %bb.5:                                @   in Loop: Header=BB1_3 Depth=1
	ldr	r5, [r0]
	strb	lr, [r5, r2, lsr #3]
	ldr	r2, [r0, #8]
.Lm12BB1_6:                                @   in Loop: Header=BB1_3 Depth=1
	add	r2, r2, #1
	str	r2, [r0, #8]
	adds	r3, r3, #1
	blo	.Lm12BB1_3
.Lm12BB1_7:
	cmp	r1, #0
	popeq	{r4, r5, r6, r7, r11, pc}
.Lm12BB1_8:
	ldr	r4, [r0, #8]
	rsb	r2, r12, #31
	mov	r12, #0
	mov	lr, #1
	b	.Lm12BB1_11
.Lm12BB1_9:                                @   in Loop: Header=BB1_11 Depth=1
	lsr	r3, r4, #3
	ands	r4, r4, #7
	ldreq	r5, [r0]
	eor	r4, r4, #7
	strbeq	r12, [r5, r3]
	lsr	r5, r1, r2
	and	r5, r5, #1
	ldr	r6, [r0]
	ldrb	r7, [r6, r3]
	orr	r4, r7, r5, lsl r4
	strb	r4, [r6, r3]
	ldr	r3, [r0, #8]
	add	r4, r3, #1
	str	r4, [r0, #8]
.Lm12BB1_10:                               @   in Loop: Header=BB1_11 Depth=1
	sub	r2, r2, #1
	cmn	r2, #1
	beq	.Lm12BB1_13
.Lm12BB1_11:                               @ =>This Inner Loop Header: Depth=1
	ldr	r3, [r0, #4]
	cmp	r4, r3, lsl #3
	blo	.Lm12BB1_9
@ %bb.12:                               @   in Loop: Header=BB1_11 Depth=1
	str	lr, [r0, #12]
	b	.Lm12BB1_10
.Lm12BB1_13:
	pop	{r4, r5, r6, r7, r11, pc}
.Lm12func_end1:
	.size	wrue, .Lm12func_end1-wrue
                                        @ -- End function
