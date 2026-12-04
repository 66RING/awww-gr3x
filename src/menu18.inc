@ 由 tools/build_c18.py 从 src/menu18.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	menu_blocks                     @ -- Begin function menu_blocks
	.p2align	2
	.type	menu_blocks,%function
menu_blocks:                            @ @menu_blocks
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #20
	str	r0, [sp, #12]                   @ 4-byte Spill
	mov	r0, #0
	cmp	r3, #12
	blo	.Lu18BB0_11
@ %bb.1:
	ldrb	r6, [r2, #1]
	ldrb	r7, [r2]
	ldrb	r5, [r2, #2]
	ldrb	r4, [r2, #3]
	orr	r7, r7, r6, lsl #8
	movw	r6, #22337
	orr	r7, r7, r5, lsl #16
	movt	r6, #12611
	orr	r7, r7, r4, lsl #24
	cmp	r7, r6
	bne	.Lu18BB0_11
@ %bb.2:
	add	r0, r2, #1
	str	r0, [sp]                        @ 4-byte Spill
	lsl	r9, r1, #2
	mov	r0, #0
	mov	r1, #4
	mov	lr, #12
	stmib	sp, {r2, r3}                    @ 8-byte Folded Spill
.Lu18BB0_3:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB0_7 Depth 2
                                        @       Child Loop BB0_8 Depth 3
	mov	r7, r2
	ldrb	r8, [r7, r1]!
	ldrb	r5, [r7, #5]
	ldrb	r6, [r7, #4]
	orrs	r12, r6, r5, lsl #8
	ldrbne	r4, [r7, #7]
	ldrbne	r5, [r7, #6]
	orrsne	r11, r5, r4, lsl #8
	beq	.Lu18BB0_11
@ %bb.4:                                @   in Loop: Header=BB0_3 Depth=1
	ldrb	r4, [r7, #1]
	orr	r5, r8, r4, lsl #8
	add	r5, r12, r5
	cmp	r5, #720
	bhi	.Lu18BB0_11
@ %bb.5:                                @   in Loop: Header=BB0_3 Depth=1
	ldrb	r6, [r7, #3]
	ldrb	r5, [r7, #2]
	orr	r7, r5, r6, lsl #8
	add	r7, r11, r7
	cmp	r7, #480
	addls	r7, r12, r12, lsl #1
	mlals	r1, r7, r11, lr
	cmpls	r1, r3
	bhi	.Lu18BB0_11
@ %bb.6:                                @   in Loop: Header=BB0_3 Depth=1
	lsl	r10, r6, #8
	add	r5, r10, r5
	ldr	r2, [sp]                        @ 4-byte Reload
	mul	r5, r9, r5
	str	r1, [sp, #16]                   @ 4-byte Spill
	add	r6, r2, lr
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	add	r5, r5, r4, lsl #10
	mov	r4, #0
	add	r1, r5, r8, lsl #2
	add	lr, r2, r1
.Lu18BB0_7:                                @   Parent Loop BB0_3 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB0_8 Depth 3
	mov	r5, r6
	mov	r1, lr
	mov	r10, r12
.Lu18BB0_8:                                @   Parent Loop BB0_3 Depth=1
                                        @     Parent Loop BB0_7 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r2, [r5]
	subs	r10, r10, #1
	ldrb	r8, [r5, #-1]
	ldrb	r3, [r5, #1]
	add	r5, r5, #3
	orr	r2, r8, r2, lsl #8
	orr	r2, r2, r3, lsl #16
	orr	r2, r2, #-16777216
	str	r2, [r1], #4
	bne	.Lu18BB0_8
@ %bb.9:                                @   in Loop: Header=BB0_7 Depth=2
	add	r4, r4, #1
	add	r6, r6, r7
	add	lr, lr, r9
	cmp	r4, r11
	bne	.Lu18BB0_7
@ %bb.10:                               @   in Loop: Header=BB0_3 Depth=1
	ldr	r1, [sp, #16]                   @ 4-byte Reload
	add	r0, r0, #1
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	ldr	r2, [sp, #4]                    @ 4-byte Reload
	add	lr, r1, #8
	cmp	lr, r3
	bls	.Lu18BB0_3
.Lu18BB0_11:
	add	sp, sp, #20
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lu18func_end0:
	.size	menu_blocks, .Lu18func_end0-menu_blocks
                                        @ -- End function
	.globl	menu_cam                        @ -- Begin function menu_cam
	.p2align	2
	.type	menu_cam,%function
menu_cam:                               @ @menu_cam
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #252
	mov	r10, r2
	ldr	r2, [sp, #288]
	mov	r9, r3
	mov	r5, r0
	movw	r0, #39322
	cmp	r2, #36
	mov	r3, r2
	movt	r0, #6553
	movhs	r3, #36
	mov	r7, r1
	umull	r1, r0, r3, r0
	cmp	r2, #10
	movhs	r8, #2
	movlo	r8, #1
	str	r3, [sp, #224]                  @ 4-byte Spill
	sub	r6, r8, #1
	add	r11, sp, #232
	movw	r4, #465
	add	r1, r0, r0, lsl #2
	sub	r1, r3, r1, lsl #1
	str	r1, [sp, #232]
	ldr	r1, [sp, #292]
	mov	r3, r9
	strhs	r0, [sp, #236]
	ldr	r0, [r11, r6, lsl #2]
	str	r1, [sp, #220]                  @ 4-byte Spill
	str	r2, [sp, #228]                  @ 4-byte Spill
	mov	r1, r7
	stm	sp, {r0, r4}
	mov	r0, r5
	mov	r2, r10
	bl	put
	add	r4, r0, r4
	cmp	r6, #0
	beq	.Lu18BB1_5
@ %bb.1:
	sub	r6, r8, #2
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	ldr	r0, [r11, r6, lsl #2]
	stm	sp, {r0, r4}
	mov	r0, r5
	bl	put
	add	r4, r0, r4
	cmp	r6, #0
	beq	.Lu18BB1_5
@ %bb.2:
	sub	r6, r8, #3
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	ldr	r0, [r11, r6, lsl #2]
	stm	sp, {r0, r4}
	mov	r0, r5
	bl	put
	add	r4, r0, r4
	cmp	r6, #0
	beq	.Lu18BB1_5
@ %bb.3:
	ldr	r0, [sp, #232]
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	stm	sp, {r0, r4}
	mov	r0, r5
	bl	put
	add	r4, r0, r4
	cmp	r8, #4
	beq	.Lu18BB1_5
@ %bb.4:
	ldr	r0, [sp, #232]
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	stm	sp, {r0, r4}
	mov	r0, r5
	bl	put
	add	r4, r0, r4
.Lu18BB1_5:
	add	r0, r4, #8
	ldr	r8, [sp, #220]                  @ 4-byte Reload
	str	r0, [sp, #4]
	mov	r0, #10
	str	r0, [sp]
	mov	r0, r5
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	str	r10, [sp, #24]                  @ 4-byte Spill
	str	r9, [sp, #28]                   @ 4-byte Spill
	bl	put
	movw	r0, #1348
	movw	r4, #21730
	mla	r0, r7, r0, r5
	lsl	r6, r7, #2
	mov	r10, #256
	movt	r4, #65342
	str	r0, [sp, #216]                  @ 4-byte Spill
	mov	r0, #1344
	mla	r0, r7, r0, r5
	str	r0, [sp, #212]                  @ 4-byte Spill
	movw	r0, #1340
	mla	r0, r7, r0, r5
	str	r0, [sp, #208]                  @ 4-byte Spill
	movw	r0, #1336
	mla	r0, r7, r0, r5
	str	r0, [sp, #204]                  @ 4-byte Spill
	movw	r0, #1332
	mla	r0, r7, r0, r5
	str	r0, [sp, #200]                  @ 4-byte Spill
	mov	r0, #1328
	mla	r0, r7, r0, r5
	str	r0, [sp, #196]                  @ 4-byte Spill
	movw	r0, #1324
	mla	r0, r7, r0, r5
	str	r0, [sp, #192]                  @ 4-byte Spill
	movw	r0, #1320
	mla	r0, r7, r0, r5
	str	r0, [sp, #188]                  @ 4-byte Spill
	movw	r0, #1316
	mla	r0, r7, r0, r5
	str	r0, [sp, #184]                  @ 4-byte Spill
	mov	r0, #1312
	mla	r0, r7, r0, r5
	str	r0, [sp, #180]                  @ 4-byte Spill
	movw	r0, #1308
	mla	r0, r7, r0, r5
	str	r0, [sp, #176]                  @ 4-byte Spill
	movw	r0, #1304
	mla	r0, r7, r0, r5
	str	r0, [sp, #172]                  @ 4-byte Spill
	movw	r0, #1300
	mla	r0, r7, r0, r5
	str	r0, [sp, #168]                  @ 4-byte Spill
	mov	r0, #1296
	mla	r0, r7, r0, r5
	str	r0, [sp, #164]                  @ 4-byte Spill
	movw	r0, #1292
	mla	r0, r7, r0, r5
	str	r0, [sp, #160]                  @ 4-byte Spill
	movw	r0, #1356
	mla	lr, r7, r0, r5
	add	r0, lr, #32
	str	r0, [sp, #156]                  @ 4-byte Spill
	add	r0, lr, #28
	str	r0, [sp, #152]                  @ 4-byte Spill
	add	r0, lr, #24
	str	r0, [sp, #148]                  @ 4-byte Spill
	add	r0, lr, #20
	str	r0, [sp, #144]                  @ 4-byte Spill
	add	r0, lr, #16
	str	r0, [sp, #140]                  @ 4-byte Spill
	add	r0, lr, #12
	str	r0, [sp, #136]                  @ 4-byte Spill
	add	r0, lr, #8
	str	r0, [sp, #132]                  @ 4-byte Spill
	add	r0, lr, #4
	str	r0, [sp, #128]                  @ 4-byte Spill
	movw	r0, #1352
	mla	r11, r7, r0, r5
	add	r0, r11, #32
	str	r0, [sp, #124]                  @ 4-byte Spill
	add	r0, r11, #28
	str	r0, [sp, #120]                  @ 4-byte Spill
	add	r0, r11, #24
	str	r0, [sp, #116]                  @ 4-byte Spill
	add	r0, r11, #20
	str	r0, [sp, #112]                  @ 4-byte Spill
	add	r0, r11, #16
	str	r0, [sp, #108]                  @ 4-byte Spill
	add	r0, r11, #12
	str	r0, [sp, #104]                  @ 4-byte Spill
	add	r0, r11, #8
	str	r0, [sp, #100]                  @ 4-byte Spill
	add	r0, r11, #4
	str	r0, [sp, #96]                   @ 4-byte Spill
	movw	r0, #1288
	mla	r12, r7, r0, r5
	add	r0, r12, #32
	str	r0, [sp, #92]                   @ 4-byte Spill
	add	r0, r12, #28
	str	r0, [sp, #88]                   @ 4-byte Spill
	add	r0, r12, #24
	str	r0, [sp, #84]                   @ 4-byte Spill
	add	r0, r12, #20
	str	r0, [sp, #80]                   @ 4-byte Spill
	add	r0, r12, #16
	str	r0, [sp, #76]                   @ 4-byte Spill
	add	r0, r12, #12
	str	r0, [sp, #72]                   @ 4-byte Spill
	add	r0, r12, #8
	str	r0, [sp, #68]                   @ 4-byte Spill
	add	r0, r12, #4
	str	r0, [sp, #64]                   @ 4-byte Spill
	movw	r0, #1284
	str	r5, [sp, #16]                   @ 4-byte Spill
	mla	r9, r7, r0, r5
	mov	r5, #0
	add	r0, r9, #32
	str	r0, [sp, #60]                   @ 4-byte Spill
	add	r0, r9, #28
	str	r0, [sp, #56]                   @ 4-byte Spill
	add	r0, r9, #24
	str	r0, [sp, #52]                   @ 4-byte Spill
	add	r0, r9, #20
	str	r0, [sp, #48]                   @ 4-byte Spill
	add	r0, r9, #16
	str	r0, [sp, #44]                   @ 4-byte Spill
	add	r0, r9, #12
	str	r0, [sp, #40]                   @ 4-byte Spill
	add	r0, r9, #8
	str	r0, [sp, #36]                   @ 4-byte Spill
	add	r0, r9, #4
	str	r0, [sp, #32]                   @ 4-byte Spill
	str	r7, [sp, #20]                   @ 4-byte Spill
	b	.Lu18BB1_8
.Lu18BB1_6:                                @   in Loop: Header=BB1_8 Depth=1
	add	r10, r0, #10
.Lu18BB1_7:                                @   in Loop: Header=BB1_8 Depth=1
	cmp	r5, #36
	beq	.Lu18BB1_24
.Lu18BB1_8:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB1_20 Depth 2
	ldr	r0, [sp, #228]                  @ 4-byte Reload
	movw	r2, #10540
	movt	r2, #65317
	movw	r1, #43691
	cmp	r0, r5
	movw	r0, #43691
	movt	r0, #43690
	movwhi	r2, #57576
	mul	r0, r5, r0
	movthi	r2, #65490
	movt	r1, #10922
	ror	r0, r0, #1
	cmp	r0, r1
	mov	r0, r10
	addlo	r0, r0, #5
	cmp	r5, #0
	moveq	r0, r10
	add	r1, r0, #9
	cmp	r1, #720
	bls	.Lu18BB1_18
.Lu18BB1_9:                                @   in Loop: Header=BB1_8 Depth=1
	add	r5, r5, #1
	cmp	r8, #0
	beq	.Lu18BB1_6
@ %bb.10:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r2, [sp, #224]                  @ 4-byte Reload
	cmp	r5, r2
	bne	.Lu18BB1_6
@ %bb.11:                               @   in Loop: Header=BB1_8 Depth=1
	add	r10, r0, #10
	sub	r8, r0, #1
	cmp	r10, #720
	cmpls	r8, r10
	blo	.Lu18BB1_22
@ %bb.12:                               @   in Loop: Header=BB1_8 Depth=1
	add	r2, r0, #1
	cmp	r2, #720
	bhi	.Lu18BB1_15
@ %bb.13:                               @   in Loop: Header=BB1_8 Depth=1
	cmp	r8, r2
	bhs	.Lu18BB1_15
.Lu18BB1_14:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r2, [sp, #160]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #164]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #168]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #172]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #176]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #180]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #184]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #188]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #192]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #200]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #204]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	str	r4, [r2, r8, lsl #2]
.Lu18BB1_15:                               @   in Loop: Header=BB1_8 Depth=1
	cmp	r10, #720
	bhi	.Lu18BB1_23
@ %bb.16:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r8, [sp, #220]                  @ 4-byte Reload
	add	r0, r0, #8
	cmp	r0, r10
	bhs	.Lu18BB1_7
@ %bb.17:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r2, [sp, #160]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #164]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #168]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #172]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #176]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #180]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #184]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #188]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #192]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #196]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #200]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #204]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #208]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #212]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	str	r4, [r2, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	b	.Lu18BB1_7
.Lu18BB1_18:                               @   in Loop: Header=BB1_8 Depth=1
	add	r7, r12, r0, lsl #2
	mov	r3, #17
	b	.Lu18BB1_20
.Lu18BB1_19:                               @   in Loop: Header=BB1_20 Depth=2
	add	r7, r7, r6
	subs	r3, r3, #1
	beq	.Lu18BB1_9
.Lu18BB1_20:                               @   Parent Loop BB1_8 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	cmn	r0, #10
	bhi	.Lu18BB1_19
@ %bb.21:                               @   in Loop: Header=BB1_20 Depth=2
	str	r2, [r7, #32]
	str	r2, [r7, #28]
	str	r2, [r7, #24]
	str	r2, [r7, #20]
	str	r2, [r7, #16]
	str	r2, [r7, #12]
	str	r2, [r7, #8]
	str	r2, [r7, #4]
	str	r2, [r7]
	b	.Lu18BB1_19
.Lu18BB1_22:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	str	r4, [r9, r0, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	str	r4, [r9, r8, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	str	r4, [r9, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #44]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #48]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #52]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #56]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #60]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #64]                   @ 4-byte Reload
	str	r4, [r12, r0, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #68]                   @ 4-byte Reload
	str	r4, [r12, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #72]                   @ 4-byte Reload
	str	r4, [r12, r8, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #76]                   @ 4-byte Reload
	str	r4, [r11, r0, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #80]                   @ 4-byte Reload
	str	r4, [r11, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #84]                   @ 4-byte Reload
	str	r4, [r11, r8, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #92]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #88]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #96]                   @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #100]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #108]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #112]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #116]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #124]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #120]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #128]                  @ 4-byte Reload
	str	r4, [lr, r0, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #132]                  @ 4-byte Reload
	str	r4, [lr, r8, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #136]                  @ 4-byte Reload
	str	r4, [lr, r1, lsl #2]
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #140]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #144]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #148]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #152]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	ldr	r2, [sp, #156]                  @ 4-byte Reload
	str	r4, [r2, r0, lsl #2]
	add	r2, r0, #1
	cmp	r8, r2
	blo	.Lu18BB1_14
	b	.Lu18BB1_15
.Lu18BB1_23:                               @   in Loop: Header=BB1_8 Depth=1
	ldr	r8, [sp, #220]                  @ 4-byte Reload
	b	.Lu18BB1_7
.Lu18BB1_24:
	mov	r0, #12
	cmp	r8, #0
	mvn	r4, #0
	movweq	r0, #11
	str	r4, [sp, #4]
	mov	r5, #14
	str	r0, [sp]
	movweq	r5, #13
	ldr	r6, [sp, #16]                   @ 4-byte Reload
	ldr	r7, [sp, #20]                   @ 4-byte Reload
	ldr	r10, [sp, #24]                  @ 4-byte Reload
	ldr	r9, [sp, #28]                   @ 4-byte Reload
	mov	r0, r6
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	bl	put
	mov	r0, r6
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	str	r4, [sp, #4]
	str	r5, [sp]
	bl	put
	movw	r1, #290
	add	r4, r0, r1
	add	r11, sp, #232
	cmp	r8, #0
	beq	.Lu18BB1_26
@ %bb.25:
	mov	r0, #15
	str	r4, [sp, #292]
	str	r0, [sp, #288]
	b	.Lu18BB1_34
.Lu18BB1_26:
	mov	r0, #16
	mov	r1, r7
	str	r0, [sp]
	mov	r0, r6
	mov	r2, r10
	mov	r3, r9
	str	r4, [sp, #4]
	bl	put
	ldr	r1, [sp, #224]                  @ 4-byte Reload
	mov	r8, #1
	add	r2, r1, #1
	movw	r1, #52429
	movt	r1, #52428
	umull	r1, r3, r2, r1
	lsr	r1, r3, #3
	add	r3, r1, r1, lsl #2
	sub	r2, r2, r3, lsl #1
	str	r2, [sp, #232]
	ldr	r2, [sp, #228]                  @ 4-byte Reload
	cmp	r2, #9
	blo	.Lu18BB1_28
@ %bb.27:
	movw	r2, #39322
	mov	r8, #2
	movt	r2, #6553
	umull	r2, r3, r1, r2
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	str	r1, [sp, #236]
.Lu18BB1_28:
	sub	r5, r8, #1
	add	r4, r0, r4
	mov	r2, r10
	mov	r3, r9
	ldr	r1, [r11, r5, lsl #2]
	str	r4, [sp, #4]
	add	r0, r1, #18
	str	r0, [sp]
	mov	r0, r6
	mov	r1, r7
	bl	put
	add	r4, r0, r4
	cmp	r5, #0
	beq	.Lu18BB1_33
@ %bb.29:
	sub	r5, r8, #2
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	ldr	r0, [r11, r5, lsl #2]
	str	r4, [sp, #4]
	add	r0, r0, #18
	str	r0, [sp]
	mov	r0, r6
	bl	put
	add	r4, r0, r4
	cmp	r5, #0
	beq	.Lu18BB1_33
@ %bb.30:
	sub	r5, r8, #3
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	ldr	r0, [r11, r5, lsl #2]
	str	r4, [sp, #4]
	add	r0, r0, #18
	str	r0, [sp]
	mov	r0, r6
	bl	put
	add	r4, r0, r4
	cmp	r5, #0
	beq	.Lu18BB1_33
@ %bb.31:
	ldr	r0, [sp, #232]
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	add	r0, r0, #18
	str	r0, [sp]
	mov	r0, r6
	str	r4, [sp, #4]
	bl	put
	add	r4, r0, r4
	cmp	r8, #4
	beq	.Lu18BB1_33
@ %bb.32:
	ldr	r0, [sp, #232]
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	add	r0, r0, #18
	str	r0, [sp]
	mov	r0, r6
	str	r4, [sp, #4]
	bl	put
	add	r4, r0, r4
.Lu18BB1_33:
	mov	r0, #17
	str	r0, [sp, #288]
	str	r4, [sp, #292]
.Lu18BB1_34:
	mov	r0, r6
	mov	r1, r7
	mov	r2, r10
	mov	r3, r9
	add	sp, sp, #252
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	b	put
.Lu18func_end1:
	.size	menu_cam, .Lu18func_end1-menu_cam
                                        @ -- End function
	.p2align	2                               @ -- Begin function put
	.type	put,%function
put:                                    @ @put
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #20
	mov	r7, r2
	ldr	r2, [sp, #56]
	mov	r8, r1
	mov	r11, r0
	mov	r0, r7
	mov	r1, r3
	mov	r6, r3
	bl	piece
	mov	r1, r0
	mov	r0, #0
	cmp	r1, #0
	beq	.Lu18BB2_16
@ %bb.1:
	ldr	r5, [sp, #60]
	cmn	r5, #1
	ldrble	r3, [r1, #1]
	ldrble	r2, [r1]
	orrle	r5, r2, r3, lsl #8
	ldrb	r3, [r1, #5]
	ldrb	r2, [r1, #4]
	orr	r2, r2, r3, lsl #8
	add	r3, r2, r5
	cmp	r3, #720
	bhi	.Lu18BB2_16
@ %bb.2:
	ldrb	r3, [r1, #7]
	ldrb	r9, [r1, #3]
	ldrb	r4, [r1, #6]
	ldrb	lr, [r1, #2]
	orr	r4, r4, r3, lsl #8
	orr	r3, lr, r9, lsl #8
	add	r3, r4, r3
	cmp	r3, #480
	bhi	.Lu18BB2_16
@ %bb.3:
	cmp	r4, #0
	beq	.Lu18BB2_15
@ %bb.4:
	add	r0, r7, r6
	str	r0, [sp, #16]                   @ 4-byte Spill
	ldrb	r0, [r1, #9]
	add	r12, r1, #12
	ldrb	r3, [r1, #8]
	str	r4, [sp, #8]                    @ 4-byte Spill
	orr	r10, r3, r0, lsl #8
	lsl	r0, r9, #8
	add	r0, r0, lr
	mov	r3, #0
	add	r1, r12, r10, lsl #2
	mul	r0, r8, r0
	lsl	r0, r0, #2
	add	r0, r0, r5, lsl #2
	add	r9, r11, r0
	lsl	r0, r8, #2
	str	r0, [sp, #4]                    @ 4-byte Spill
.Lu18BB2_5:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_7 Depth 2
                                        @       Child Loop BB2_12 Depth 3
	cmp	r2, #0
	str	r3, [sp, #12]                   @ 4-byte Spill
	beq	.Lu18BB2_14
@ %bb.6:                                @   in Loop: Header=BB2_5 Depth=1
	mov	r0, #0
	mov	r3, r1
	mov	r6, #0
.Lu18BB2_7:                                @   Parent Loop BB2_5 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_12 Depth 3
	add	r1, r3, #2
	ldr	r7, [sp, #16]                   @ 4-byte Reload
	cmp	r1, r7
	bhi	.Lu18BB2_16
@ %bb.8:                                @   in Loop: Header=BB2_7 Depth=2
	ldrb	r7, [r3]
	cmp	r7, #0
	beq	.Lu18BB2_16
@ %bb.9:                                @   in Loop: Header=BB2_7 Depth=2
	add	r4, r6, r7
	cmp	r4, r2
	bhi	.Lu18BB2_16
@ %bb.10:                               @   in Loop: Header=BB2_7 Depth=2
	ldrb	r3, [r3, #1]
	cmp	r10, r3
	bls	.Lu18BB2_16
@ %bb.11:                               @   in Loop: Header=BB2_7 Depth=2
	mov	r11, r12
	add	r6, r9, r6, lsl #2
	ldrb	r3, [r11, r3, lsl #2]!
	ldrb	lr, [r11, #1]
	ldrb	r8, [r11, #2]
	ldrb	r5, [r11, #3]
	orr	r3, r3, lr, lsl #8
	orr	r3, r3, r8, lsl #16
	orr	r3, r3, r5, lsl #24
.Lu18BB2_12:                               @   Parent Loop BB2_5 Depth=1
                                        @     Parent Loop BB2_7 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	str	r3, [r6], #4
	subs	r7, r7, #1
	bne	.Lu18BB2_12
@ %bb.13:                               @   in Loop: Header=BB2_7 Depth=2
	mov	r3, r1
	mov	r6, r4
	cmp	r4, r2
	blo	.Lu18BB2_7
.Lu18BB2_14:                               @   in Loop: Header=BB2_5 Depth=1
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	ldr	r0, [sp, #4]                    @ 4-byte Reload
	add	r3, r3, #1
	add	r9, r9, r0
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	cmp	r3, r0
	bne	.Lu18BB2_5
.Lu18BB2_15:
	mov	r0, r2
.Lu18BB2_16:
	add	sp, sp, #20
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lu18func_end2:
	.size	put, .Lu18func_end2-put
                                        @ -- End function
	.globl	menu_sd_left                    @ -- Begin function menu_sd_left
	.p2align	2
	.type	menu_sd_left,%function
menu_sd_left:                           @ @menu_sd_left
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #52
	mov	r7, r0
	ldr	r6, [sp, #88]
	ldr	r0, [sp, #92]
	mov	r11, r3
	mov	r8, r2
	mov	r5, r1
	cmp	r6, #0
	beq	.Lu18BB3_3
@ %bb.1:
	cmp	r0, #0
	mov	r1, #30
	mov	r0, #31
	mov	r4, #29
	movweq	r1, #43
	movweq	r4, #42
	movweq	r0, #44
	str	r1, [sp, #24]                   @ 4-byte Spill
	str	r0, [sp, #28]                   @ 4-byte Spill
	mov	r0, r8
	mov	r1, r11
	mov	r2, r4
	bl	piece
	cmp	r0, #0
	str	r7, [sp, #16]                   @ 4-byte Spill
	beq	.Lu18BB3_5
@ %bb.2:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	rsb	r0, r0, #200
	b	.Lu18BB3_6
.Lu18BB3_3:
	cmp	r0, #0
	mov	r6, #28
	movweq	r6, #41
	mov	r0, r8
	mov	r1, r11
	mov	r2, r6
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_20
@ %bb.4:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	rsb	r0, r0, #200
	b	.Lu18BB3_21
.Lu18BB3_5:
	mov	r0, #200
.Lu18BB3_6:
	str	r0, [sp, #20]                   @ 4-byte Spill
	movw	r0, #52429
	movt	r0, #52428
	movw	r3, #39322
	umull	r0, r1, r6, r0
	mov	r10, #1
	movt	r3, #6553
	cmp	r6, #10
	lsr	r7, r1, #3
	add	r0, r7, r7, lsl #2
	sub	r0, r6, r0, lsl #1
	str	r0, [sp, #12]                   @ 4-byte Spill
	str	r0, [sp, #32]
	blo	.Lu18BB3_11
@ %bb.7:
	umull	r0, r1, r7, r3
	mov	r10, #2
	cmp	r6, #100
	add	r0, r1, r1, lsl #2
	sub	r0, r7, r0, lsl #1
	str	r0, [sp, #36]
	blo	.Lu18BB3_11
@ %bb.8:
	movw	r0, #34079
	mov	r10, #3
	movt	r0, #20971
	cmp	r6, #1000
	umull	r0, r1, r6, r0
	lsr	r0, r1, #5
	umull	r1, r2, r0, r3
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #40]
	blo	.Lu18BB3_11
@ %bb.9:
	movw	r0, #19923
	mov	r10, #4
	movt	r0, #4194
	umull	r0, r1, r6, r0
	lsr	r0, r1, #6
	umull	r1, r2, r0, r3
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #44]
	movw	r0, #10000
	cmp	r6, r0
	blo	.Lu18BB3_11
@ %bb.10:
	movw	r0, #5977
	mov	r10, #5
	movt	r0, #53687
	umull	r0, r1, r6, r0
	lsr	r0, r1, #13
	umull	r1, r2, r0, r3
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #48]
.Lu18BB3_11:
	str	r7, [sp, #8]                    @ 4-byte Spill
	sub	r7, r10, #1
	add	r0, sp, #32
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r0, [r0, r7, lsl #2]
	add	r2, r0, r1
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_13
@ %bb.12:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r9, r1, r0, lsl #8
	cmp	r7, #0
	bne	.Lu18BB3_14
	b	.Lu18BB3_30
.Lu18BB3_13:
	mov	r9, #0
	cmp	r7, #0
	beq	.Lu18BB3_30
.Lu18BB3_14:
	sub	r7, r10, #2
	add	r0, sp, #32
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r0, [r0, r7, lsl #2]
	add	r2, r0, r1
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_16
@ %bb.15:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB3_17
.Lu18BB3_16:
	mov	r0, #0
.Lu18BB3_17:
	add	r9, r0, r9
	cmp	r7, #0
	beq	.Lu18BB3_30
@ %bb.18:
	sub	r7, r10, #3
	add	r0, sp, #32
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r0, [r0, r7, lsl #2]
	add	r2, r0, r1
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_22
@ %bb.19:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB3_23
.Lu18BB3_20:
	mov	r0, #200
.Lu18BB3_21:
	str	r0, [sp, #92]
	mov	r0, r7
	mov	r1, r5
	mov	r2, r8
	mov	r3, r11
	str	r6, [sp, #88]
	b	.Lu18BB3_46
.Lu18BB3_22:
	mov	r0, #0
.Lu18BB3_23:
	add	r9, r0, r9
	cmp	r7, #0
	beq	.Lu18BB3_30
@ %bb.24:
	sub	r7, r10, #4
	add	r0, sp, #32
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	ldr	r0, [r0, r7, lsl #2]
	add	r2, r0, r1
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_26
@ %bb.25:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB3_27
.Lu18BB3_26:
	mov	r0, #0
.Lu18BB3_27:
	add	r9, r0, r9
	cmp	r7, #0
	beq	.Lu18BB3_30
@ %bb.28:
	add	r0, sp, #32
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	add	r0, r0, r10, lsl #2
	ldr	r0, [r0, #-20]
	add	r2, r0, r1
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_47
@ %bb.29:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB3_48
.Lu18BB3_30:
	ldr	r7, [sp, #16]                   @ 4-byte Reload
.Lu18BB3_31:
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	mov	r0, r8
	mov	r1, r11
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB3_33
@ %bb.32:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	rsb	r0, r0, #0
	b	.Lu18BB3_34
.Lu18BB3_33:
	mov	r0, #0
.Lu18BB3_34:
	str	r4, [sp]
	mov	r2, r8
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	mov	r3, r11
	mov	r10, r8
	mov	r8, r11
	sub	r1, r1, r9
	mov	r9, r7
	add	r4, r1, r0
	mov	r0, r7
	mov	r1, r5
	str	r4, [sp, #4]
	mov	r7, r5
	bl	put
	movw	r5, #39322
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	mov	r2, #1
	movt	r5, #6553
	cmp	r6, #10
	str	r1, [sp, #32]
	blo	.Lu18BB3_39
@ %bb.35:
	ldr	r3, [sp, #8]                    @ 4-byte Reload
	cmp	r6, #100
	umull	r1, r2, r3, r5
	add	r1, r2, r2, lsl #2
	mov	r2, #2
	sub	r1, r3, r1, lsl #1
	str	r1, [sp, #36]
	blo	.Lu18BB3_39
@ %bb.36:
	movw	r1, #34079
	cmp	r6, #1000
	movt	r1, #20971
	umull	r1, r2, r6, r1
	lsr	r1, r2, #5
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	mov	r2, #3
	str	r1, [sp, #40]
	blo	.Lu18BB3_39
@ %bb.37:
	movw	r1, #19923
	movt	r1, #4194
	umull	r1, r2, r6, r1
	lsr	r1, r2, #6
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	mov	r2, #4
	str	r1, [sp, #44]
	movw	r1, #10000
	cmp	r6, r1
	blo	.Lu18BB3_39
@ %bb.38:
	movw	r1, #5977
	movt	r1, #53687
	umull	r1, r2, r6, r1
	lsr	r1, r2, #13
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	mov	r2, #5
	str	r1, [sp, #48]
.Lu18BB3_39:
	sub	r5, r2, #1
	add	r1, sp, #32
	str	r2, [sp, #20]                   @ 4-byte Spill
	add	r4, r4, r0
	ldr	r1, [r1, r5, lsl #2]
	mov	r2, r10
	str	r4, [sp, #4]
	ldr	r11, [sp, #28]                  @ 4-byte Reload
	mov	r3, r8
	add	r0, r1, r11
	str	r0, [sp]
	mov	r0, r9
	mov	r1, r7
	bl	put
	add	r6, r0, r4
	cmp	r5, #0
	beq	.Lu18BB3_44
@ %bb.40:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mov	r1, r7
	mov	r2, r10
	mov	r3, r8
	sub	r4, r0, #2
	add	r0, sp, #32
	ldr	r0, [r0, r4, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, r11
	str	r0, [sp]
	mov	r0, r9
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	beq	.Lu18BB3_44
@ %bb.41:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mov	r5, r11
	add	r11, sp, #32
	mov	r1, r7
	sub	r4, r0, #3
	mov	r2, r10
	mov	r3, r8
	ldr	r0, [r11, r4, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, r5
	str	r0, [sp]
	mov	r0, r9
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	mov	r4, r8
	beq	.Lu18BB3_45
@ %bb.42:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mov	r1, r7
	mov	r2, r10
	mov	r3, r4
	sub	r8, r0, #4
	ldr	r0, [r11, r8, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, r5
	str	r0, [sp]
	mov	r0, r9
	bl	put
	add	r6, r0, r6
	cmp	r8, #0
	beq	.Lu18BB3_45
@ %bb.43:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mov	r1, r7
	mov	r2, r10
	mov	r3, r4
	add	r0, r11, r0, lsl #2
	ldr	r0, [r0, #-20]
	str	r6, [sp, #4]
	add	r0, r0, r5
	str	r0, [sp]
	mov	r0, r9
	bl	put
	add	r6, r0, r6
	b	.Lu18BB3_45
.Lu18BB3_44:
	mov	r4, r8
.Lu18BB3_45:
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	mov	r1, r7
	str	r0, [sp, #88]
	mov	r0, r9
	str	r6, [sp, #92]
	mov	r2, r10
	mov	r3, r4
.Lu18BB3_46:
	add	sp, sp, #52
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	b	put
.Lu18BB3_47:
	mov	r0, #0
.Lu18BB3_48:
	ldr	r7, [sp, #16]                   @ 4-byte Reload
	add	r9, r0, r9
	b	.Lu18BB3_31
.Lu18func_end3:
	.size	menu_sd_left, .Lu18func_end3-menu_sd_left
                                        @ -- End function
	.globl	menu_sd                         @ -- Begin function menu_sd
	.p2align	2
	.type	menu_sd,%function
menu_sd:                                @ @menu_sd
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #100
	ldr	r6, [sp, #140]
	mov	r10, r0
	str	r6, [sp, #44]                   @ 4-byte Spill
	mov	r9, r2
	ldr	r0, [sp, #160]
	cmp	r6, #1
	ldr	r4, [sp, #136]
	movls	r6, #1
	str	r0, [sp, #28]                   @ 4-byte Spill
	movw	r12, #52429
	ldr	r0, [sp, #152]
	mov	r5, r1
	ldr	r2, [sp, #156]
	cmp	r4, r6
	str	r0, [sp, #64]                   @ 4-byte Spill
	mov	r1, r4
	ldr	r0, [sp, #148]
	movhs	r1, #0
	str	r0, [sp, #60]                   @ 4-byte Spill
	mov	r11, r3
	ldr	r0, [sp, #144]
	movt	r12, #52428
	str	r0, [sp, #48]                   @ 4-byte Spill
	cmp	r1, #0
	str	r1, [sp, #56]                   @ 4-byte Spill
	str	r5, [sp, #72]                   @ 4-byte Spill
	str	r3, [sp, #76]                   @ 4-byte Spill
	str	r10, [sp, #68]                  @ 4-byte Spill
	str	r4, [sp, #36]                   @ 4-byte Spill
	str	r2, [sp, #40]                   @ 4-byte Spill
	beq	.Lu18BB4_15
@ %bb.1:
	mov	r7, #672
	cmp	r11, #900
	blo	.Lu18BB4_8
@ %bb.2:
	ldrb	r1, [r9, #1]
	ldrb	r0, [r9]
	ldrb	r2, [r9, #2]
	ldrb	r3, [r9, #3]
	orr	r0, r0, r1, lsl #8
	movw	r1, #20045
	orr	r0, r0, r2, lsl #16
	movt	r1, #12849
	orr	r0, r0, r3, lsl #24
	cmp	r0, r1
	bne	.Lu18BB4_8
@ %bb.3:
	ldrb	r1, [r9, #5]
	ldrb	r0, [r9, #4]
	ldrb	r2, [r9, #6]
	ldrb	r3, [r9, #7]
	orr	r0, r0, r1, lsl #8
	orr	r0, r0, r2, lsl #16
	orr	r0, r0, r3, lsl #24
	cmp	r0, #223
	bne	.Lu18BB4_8
@ %bb.4:
	ldrb	r1, [r9, #309]
	ldrb	r0, [r9, #308]
	ldrb	r2, [r9, #310]
	ldrb	r3, [r9, #311]
	orr	r0, r0, r1, lsl #8
	orr	r0, r0, r2, lsl #16
	orr	r0, r0, r3, lsl #24
	cmp	r0, #900
	blo	.Lu18BB4_8
@ %bb.5:
	add	r1, r0, #12
	cmp	r1, r11
	bhi	.Lu18BB4_8
@ %bb.6:
	add	r0, r9, r0
	ldrb	r3, [r0, #9]
	ldrb	r2, [r0, #8]
	orr	r2, r2, r3, lsl #8
	movw	r3, #257
	sub	r3, r2, r3
	cmn	r3, #256
	blo	.Lu18BB4_8
@ %bb.7:
	add	r1, r1, r2, lsl #2
	cmp	r1, r11
	ldrbls	r1, [r0, #4]
	ldrbls	r0, [r0, #5]
	orrls	r0, r1, r0, lsl #8
	rsbls	r7, r0, #672
.Lu18BB4_8:
	sub	r3, r6, #1
	movw	r5, #39322
	str	r7, [sp, #16]                   @ 4-byte Spill
	mov	r7, #1
	umull	r0, r1, r3, r12
	movt	r5, #6553
	cmp	r3, #10
	lsr	r4, r1, #3
	add	r0, r4, r4, lsl #2
	sub	r0, r3, r0, lsl #1
	str	r0, [sp, #20]                   @ 4-byte Spill
	str	r0, [sp, #80]
	blo	.Lu18BB4_13
@ %bb.9:
	umull	r0, r1, r4, r5
	mov	r7, #2
	cmp	r3, #100
	add	r0, r1, r1, lsl #2
	sub	r0, r4, r0, lsl #1
	str	r0, [sp, #84]
	blo	.Lu18BB4_13
@ %bb.10:
	movw	r0, #34079
	mov	r7, #3
	movt	r0, #20971
	cmp	r3, #1000
	umull	r0, r1, r3, r0
	lsr	r0, r1, #5
	umull	r1, r2, r0, r5
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #88]
	blo	.Lu18BB4_13
@ %bb.11:
	movw	r0, #19923
	mov	r7, #4
	movt	r0, #4194
	umull	r0, r1, r3, r0
	lsr	r0, r1, #6
	umull	r1, r2, r0, r5
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #92]
	movw	r0, #10000
	cmp	r3, r0
	blo	.Lu18BB4_13
@ %bb.12:
	movw	r0, #5977
	mov	r7, #5
	movt	r0, #53687
	umull	r0, r1, r3, r0
	lsr	r0, r1, #13
	umull	r1, r2, r0, r5
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #96]
.Lu18BB4_13:
	str	r4, [sp, #12]                   @ 4-byte Spill
	sub	r4, r7, #1
	add	r8, sp, #80
	mov	r1, r11
	str	r3, [sp, #24]                   @ 4-byte Spill
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #65
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_24
@ %bb.14:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_25
.Lu18BB4_15:
	mov	r0, #672
	cmp	r11, #900
	blo	.Lu18BB4_22
@ %bb.16:
	ldrb	r2, [r9, #1]
	ldrb	r1, [r9]
	ldrb	r3, [r9, #2]
	ldrb	r7, [r9, #3]
	orr	r1, r1, r2, lsl #8
	movw	r2, #20045
	orr	r1, r1, r3, lsl #16
	movt	r2, #12849
	orr	r1, r1, r7, lsl #24
	cmp	r1, r2
	bne	.Lu18BB4_22
@ %bb.17:
	ldrb	r2, [r9, #5]
	ldrb	r1, [r9, #4]
	ldrb	r3, [r9, #6]
	ldrb	r7, [r9, #7]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #223
	bne	.Lu18BB4_22
@ %bb.18:
	ldrb	r2, [r9, #225]
	ldrb	r1, [r9, #224]
	ldrb	r3, [r9, #226]
	ldrb	r7, [r9, #227]
	orr	r1, r1, r2, lsl #8
	ldr	r4, [sp, #56]                   @ 4-byte Reload
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #900
	blo	.Lu18BB4_23
@ %bb.19:
	add	r2, r1, #12
	cmp	r2, r11
	bhi	.Lu18BB4_23
@ %bb.20:
	add	r1, r9, r1
	ldrb	r7, [r1, #9]
	ldrb	r3, [r1, #8]
	orr	r3, r3, r7, lsl #8
	movw	r7, #257
	sub	r7, r3, r7
	cmn	r7, #256
	blo	.Lu18BB4_23
@ %bb.21:
	add	r2, r2, r3, lsl #2
	cmp	r2, r11
	ldrbls	r0, [r1, #4]
	ldrbls	r1, [r1, #5]
	orrls	r0, r0, r1, lsl #8
	rsbls	r0, r0, #672
	b	.Lu18BB4_23
.Lu18BB4_22:
	ldr	r4, [sp, #56]                   @ 4-byte Reload
.Lu18BB4_23:
	str	r0, [sp, #4]
	mov	r0, #54
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	bl	put
	b	.Lu18BB4_87
.Lu18BB4_24:
	mov	r0, #0
.Lu18BB4_25:
	cmp	r4, #0
	str	r0, [sp, #52]                   @ 4-byte Spill
	beq	.Lu18BB4_40
@ %bb.26:
	sub	r4, r7, #2
	mov	r1, r11
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #65
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_28
@ %bb.27:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_29
.Lu18BB4_28:
	mov	r0, #0
.Lu18BB4_29:
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	cmp	r4, #0
	add	r1, r0, r1
	str	r1, [sp, #52]                   @ 4-byte Spill
	beq	.Lu18BB4_40
@ %bb.30:
	sub	r4, r7, #3
	mov	r1, r11
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #65
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_32
@ %bb.31:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_33
.Lu18BB4_32:
	mov	r0, #0
.Lu18BB4_33:
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	cmp	r4, #0
	add	r1, r0, r1
	str	r1, [sp, #52]                   @ 4-byte Spill
	beq	.Lu18BB4_40
@ %bb.34:
	sub	r4, r7, #4
	mov	r1, r11
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #65
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_36
@ %bb.35:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_37
.Lu18BB4_36:
	mov	r0, #0
.Lu18BB4_37:
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	cmp	r4, #0
	add	r1, r0, r1
	str	r1, [sp, #52]                   @ 4-byte Spill
	beq	.Lu18BB4_40
@ %bb.38:
	add	r0, r8, r7, lsl #2
	mov	r1, r11
	ldr	r0, [r0, #-20]
	add	r2, r0, #65
	mov	r0, r9
	bl	piece
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.Lu18BB4_129
@ %bb.39:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_130
.Lu18BB4_40:
	movw	r2, #52429
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	movt	r2, #52428
.Lu18BB4_41:
	umull	r0, r1, r3, r2
	mov	r11, #1
	cmp	r3, #10
	lsr	r5, r1, #3
	add	r0, r5, r5, lsl #2
	sub	r0, r3, r0, lsl #1
	str	r0, [sp, #32]                   @ 4-byte Spill
	str	r0, [sp, #80]
	blo	.Lu18BB4_46
@ %bb.42:
	movw	r0, #39322
	mov	r11, #2
	movt	r0, #6553
	cmp	r3, #100
	umull	r0, r1, r5, r0
	add	r0, r1, r1, lsl #2
	sub	r0, r5, r0, lsl #1
	str	r0, [sp, #84]
	blo	.Lu18BB4_46
@ %bb.43:
	movw	r0, #34079
	mov	r11, #3
	movt	r0, #20971
	cmp	r3, #1000
	umull	r0, r1, r3, r0
	lsr	r0, r1, #5
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #88]
	blo	.Lu18BB4_46
@ %bb.44:
	movw	r0, #19923
	mov	r11, #4
	movt	r0, #4194
	umull	r0, r1, r3, r0
	lsr	r0, r1, #6
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #92]
	movw	r0, #10000
	cmp	r3, r0
	blo	.Lu18BB4_46
@ %bb.45:
	movw	r0, #5977
	mov	r11, #5
	movt	r0, #53687
	umull	r0, r1, r3, r0
	lsr	r0, r1, #13
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #96]
.Lu18BB4_46:
	sub	r4, r11, #1
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #55
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_48
@ %bb.47:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r7, r1, r0, lsl #8
	cmp	r4, #0
	bne	.Lu18BB4_49
	b	.Lu18BB4_63
.Lu18BB4_48:
	mov	r7, #0
	cmp	r4, #0
	beq	.Lu18BB4_63
.Lu18BB4_49:
	sub	r4, r11, #2
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #55
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_51
@ %bb.50:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_52
.Lu18BB4_51:
	mov	r0, #0
.Lu18BB4_52:
	add	r7, r0, r7
	cmp	r4, #0
	beq	.Lu18BB4_63
@ %bb.53:
	sub	r4, r11, #3
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #55
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_55
@ %bb.54:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_56
.Lu18BB4_55:
	mov	r0, #0
.Lu18BB4_56:
	add	r7, r0, r7
	cmp	r4, #0
	beq	.Lu18BB4_63
@ %bb.57:
	sub	r4, r11, #4
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [r8, r4, lsl #2]
	add	r2, r0, #55
	mov	r0, r9
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_59
@ %bb.58:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_60
.Lu18BB4_59:
	mov	r0, #0
.Lu18BB4_60:
	add	r7, r0, r7
	cmp	r4, #0
	beq	.Lu18BB4_63
@ %bb.61:
	add	r0, r8, r11, lsl #2
	ldr	r1, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [r0, #-20]
	add	r2, r0, #55
	mov	r0, r9
	bl	piece
	ldr	r3, [sp, #56]                   @ 4-byte Reload
	cmp	r0, #0
	beq	.Lu18BB4_131
@ %bb.62:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB4_132
.Lu18BB4_63:
	ldr	r3, [sp, #56]                   @ 4-byte Reload
.Lu18BB4_64:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	mov	r1, #1
	cmp	r3, #10
	str	r0, [sp, #80]
	blo	.Lu18BB4_69
@ %bb.65:
	movw	r0, #39322
	cmp	r3, #100
	movt	r0, #6553
	umull	r0, r1, r5, r0
	add	r0, r1, r1, lsl #2
	mov	r1, #2
	sub	r0, r5, r0, lsl #1
	str	r0, [sp, #84]
	blo	.Lu18BB4_69
@ %bb.66:
	movw	r0, #34079
	cmp	r3, #1000
	movt	r0, #20971
	umull	r0, r1, r3, r0
	lsr	r0, r1, #5
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	mov	r1, #3
	str	r0, [sp, #88]
	blo	.Lu18BB4_69
@ %bb.67:
	movw	r0, #19923
	movt	r0, #4194
	umull	r0, r1, r3, r0
	lsr	r0, r1, #6
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	mov	r1, #4
	str	r0, [sp, #92]
	movw	r0, #10000
	cmp	r3, r0
	blo	.Lu18BB4_69
@ %bb.68:
	movw	r0, #5977
	movt	r0, #53687
	umull	r0, r1, r3, r0
	lsr	r0, r1, #13
	movw	r1, #39322
	movt	r1, #6553
	umull	r1, r2, r0, r1
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	mov	r1, #5
	str	r0, [sp, #96]
.Lu18BB4_69:
	str	r1, [sp, #32]                   @ 4-byte Spill
	sub	r4, r1, #1
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	ldr	r0, [r8, r4, lsl #2]
	ldr	r2, [sp, #16]                   @ 4-byte Reload
	add	r1, r1, r7
	add	r0, r0, #55
	sub	r7, r2, r1
	str	r0, [sp]
	str	r7, [sp, #4]
	mov	r0, r10
	ldr	r5, [sp, #72]                   @ 4-byte Reload
	mov	r2, r9
	ldr	r11, [sp, #76]                  @ 4-byte Reload
	mov	r1, r5
	mov	r3, r11
	bl	put
	add	r8, r0, r7
	cmp	r4, #0
	beq	.Lu18BB4_74
@ %bb.70:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	sub	r4, r0, #2
	add	r0, sp, #80
	mov	r7, r10
	ldr	r0, [r0, r4, lsl #2]
	str	r8, [sp, #4]
	add	r0, r0, #55
	str	r0, [sp]
	mov	r0, r10
	bl	put
	add	r8, r0, r8
	cmp	r4, #0
	beq	.Lu18BB4_74
@ %bb.71:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	add	r10, sp, #80
	mov	r1, r5
	mov	r2, r9
	sub	r4, r0, #3
	mov	r3, r11
	ldr	r0, [r10, r4, lsl #2]
	str	r8, [sp, #4]
	add	r0, r0, #55
	str	r0, [sp]
	mov	r0, r7
	bl	put
	add	r8, r0, r8
	cmp	r4, #0
	beq	.Lu18BB4_75
@ %bb.72:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	sub	r4, r0, #4
	ldr	r0, [r10, r4, lsl #2]
	str	r8, [sp, #4]
	add	r0, r0, #55
	str	r0, [sp]
	mov	r0, r7
	bl	put
	add	r8, r0, r8
	cmp	r4, #0
	beq	.Lu18BB4_75
@ %bb.73:
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	mov	r4, r10
	add	r0, r10, r0, lsl #2
	ldr	r0, [r0, #-20]
	str	r8, [sp, #4]
	add	r0, r0, #55
	str	r0, [sp]
	mov	r0, r7
	bl	put
	add	r8, r0, r8
	b	.Lu18BB4_76
.Lu18BB4_74:
	add	r4, sp, #80
	b	.Lu18BB4_76
.Lu18BB4_75:
	mov	r4, r10
.Lu18BB4_76:
	mov	r0, #75
	str	r8, [sp, #4]
	str	r0, [sp]
	mov	r1, r5
	ldr	r10, [sp, #68]                  @ 4-byte Reload
	mov	r2, r9
	mov	r3, r11
	mov	r0, r10
	bl	put
	ldr	r7, [sp, #24]                   @ 4-byte Reload
	movw	r5, #39322
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	mov	r11, #1
	movt	r5, #6553
	cmp	r7, #10
	str	r1, [sp, #80]
	blo	.Lu18BB4_81
@ %bb.77:
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	mov	r11, #2
	cmp	r7, #100
	umull	r1, r2, r3, r5
	add	r1, r2, r2, lsl #2
	sub	r1, r3, r1, lsl #1
	str	r1, [sp, #84]
	blo	.Lu18BB4_81
@ %bb.78:
	movw	r1, #34079
	mov	r11, #3
	movt	r1, #20971
	cmp	r7, #1000
	umull	r1, r2, r7, r1
	lsr	r1, r2, #5
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	str	r1, [sp, #88]
	blo	.Lu18BB4_81
@ %bb.79:
	movw	r1, #19923
	mov	r11, #4
	movt	r1, #4194
	umull	r1, r2, r7, r1
	lsr	r1, r2, #6
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	str	r1, [sp, #92]
	movw	r1, #10000
	cmp	r7, r1
	blo	.Lu18BB4_81
@ %bb.80:
	movw	r1, #5977
	mov	r11, #5
	movt	r1, #53687
	umull	r1, r2, r7, r1
	lsr	r1, r2, #13
	umull	r2, r3, r1, r5
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	str	r1, [sp, #96]
.Lu18BB4_81:
	sub	r7, r11, #1
	mov	r2, r9
	ldr	r1, [r4, r7, lsl #2]
	add	r4, r0, r8
	str	r4, [sp, #4]
	add	r0, r1, #65
	str	r0, [sp]
	ldr	r5, [sp, #72]                   @ 4-byte Reload
	mov	r0, r10
	ldr	r8, [sp, #76]                   @ 4-byte Reload
	mov	r1, r5
	mov	r3, r8
	bl	put
	cmp	r7, #0
	beq	.Lu18BB4_86
@ %bb.82:
	sub	r7, r11, #2
	add	r1, sp, #80
	add	r4, r0, r4
	mov	r2, r9
	ldr	r1, [r1, r7, lsl #2]
	mov	r3, r8
	str	r4, [sp, #4]
	add	r0, r1, #65
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	bl	put
	cmp	r7, #0
	beq	.Lu18BB4_86
@ %bb.83:
	sub	r7, r11, #3
	add	r1, sp, #80
	add	r4, r0, r4
	mov	r2, r9
	ldr	r1, [r1, r7, lsl #2]
	mov	r3, r8
	str	r4, [sp, #4]
	add	r0, r1, #65
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	bl	put
	cmp	r7, #0
	beq	.Lu18BB4_86
@ %bb.84:
	sub	r7, r11, #4
	add	r1, sp, #80
	add	r4, r0, r4
	mov	r2, r9
	ldr	r1, [r1, r7, lsl #2]
	mov	r3, r8
	str	r4, [sp, #4]
	add	r0, r1, #65
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	bl	put
	cmp	r7, #0
	beq	.Lu18BB4_86
@ %bb.85:
	add	r1, sp, #80
	add	r0, r0, r4
	add	r1, r1, r11, lsl #2
	mov	r2, r9
	mov	r3, r8
	ldr	r1, [r1, #-20]
	str	r0, [sp, #4]
	add	r0, r1, #65
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	bl	put
.Lu18BB4_86:
	ldr	r4, [sp, #56]                   @ 4-byte Reload
	mov	r11, r8
.Lu18BB4_87:
	mvn	r8, #0
	mov	r7, #80
	str	r8, [sp, #4]
	mov	r1, r5
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r2, r9
	mov	r3, r11
	cmp	r4, r0
	mov	r0, r10
	movweq	r7, #76
	str	r7, [sp]
	bl	put
	orr	r0, r7, #1
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	str	r8, [sp, #4]
	bl	put
	orr	r0, r7, #2
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	str	r8, [sp, #4]
	bl	put
	orr	r0, r7, #3
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	str	r8, [sp, #4]
	bl	put
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	cmp	r4, #0
	cmpne	r2, #0
	bne	.Lu18BB4_89
.Lu18BB4_88:
	mov	r0, #84
	mov	r1, r5
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	str	r8, [sp, #4]
	bl	put
	b	.Lu18BB4_90
.Lu18BB4_89:
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	mov	r0, r10
	mov	r1, r5
	bl	menu_blocks
	cmp	r0, #0
	beq	.Lu18BB4_88
.Lu18BB4_90:
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	cmp	r0, #2
	blo	.Lu18BB4_93
@ %bb.91:
	mov	r0, #85
	mvn	r4, #0
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	str	r4, [sp, #4]
	bl	put
	mov	r0, #86
	mov	r1, r5
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	str	r4, [sp, #4]
	bl	put
	cmp	r6, #21
	ldr	r1, [sp, #56]                   @ 4-byte Reload
	movhs	r6, #21
	sub	r7, r6, #1
	cmp	r1, #21
	movw	r8, #52429
	sub	r0, r7, r7, lsl #3
	movlo	r7, r1
	movw	r1, #458
	add	r4, r0, r1
	movt	r8, #52428
.Lu18BB4_92:                               @ =>This Inner Loop Header: Depth=1
	cmp	r7, #0
	mov	r0, #88
	movweq	r0, #87
	mov	r1, r5
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	str	r4, [sp, #4]
	bl	put
	sub	r7, r7, #1
	add	r4, r4, #14
	subs	r6, r6, #1
	bne	.Lu18BB4_92
	b	.Lu18BB4_94
.Lu18BB4_93:
	mvn	r0, #0
	mov	r1, r5
	str	r0, [sp, #4]
	mov	r0, #202
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	bl	put
	movw	r8, #52429
	movt	r8, #52428
.Lu18BB4_94:
	ldr	r4, [sp, #56]                   @ 4-byte Reload
	mov	r6, #201
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mov	r1, r11
	cmp	r4, r0
	mov	r0, r9
	movweq	r6, #200
	mov	r2, r6
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB4_96
@ %bb.95:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r7, r1, r0, lsl #8
	b	.Lu18BB4_97
.Lu18BB4_96:
	mov	r7, #0
.Lu18BB4_97:
	movw	r0, #673
	mov	r1, r5
	sub	r0, r0, r7
	str	r0, [sp, #4]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	str	r6, [sp]
	bl	put
	cmp	r4, #0
	beq	.Lu18BB4_124
@ %bb.98:
	mvn	r0, #0
	str	r7, [sp, #52]                   @ 4-byte Spill
	str	r0, [sp, #4]
	mov	r0, #90
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	bl	put
	ldr	r6, [sp, #36]                   @ 4-byte Reload
	mov	r7, #1
	cmp	r6, #10
	umull	r1, r2, r6, r8
	lsr	r2, r2, #3
	add	r1, r2, r2, lsl #2
	sub	r1, r6, r1, lsl #1
	str	r1, [sp, #80]
	blo	.Lu18BB4_103
@ %bb.99:
	movw	r1, #39322
	cmp	r6, #100
	movt	r1, #6553
	umull	r3, r7, r2, r1
	add	r3, r7, r7, lsl #2
	mov	r7, #2
	sub	r2, r2, r3, lsl #1
	str	r2, [sp, #84]
	blo	.Lu18BB4_103
@ %bb.100:
	movw	r2, #34079
	cmp	r6, #1000
	movt	r2, #20971
	umull	r2, r3, r6, r2
	lsr	r2, r3, #5
	umull	r3, r7, r2, r1
	add	r3, r7, r7, lsl #2
	mov	r7, #3
	sub	r2, r2, r3, lsl #1
	str	r2, [sp, #88]
	blo	.Lu18BB4_103
@ %bb.101:
	movw	r2, #19923
	movt	r2, #4194
	umull	r2, r3, r6, r2
	lsr	r2, r3, #6
	umull	r3, r7, r2, r1
	add	r3, r7, r7, lsl #2
	mov	r7, #4
	sub	r2, r2, r3, lsl #1
	str	r2, [sp, #92]
	movw	r2, #10000
	cmp	r6, r2
	blo	.Lu18BB4_103
@ %bb.102:
	movw	r2, #5977
	mov	r7, #5
	movt	r2, #53687
	umull	r2, r3, r6, r2
	lsr	r2, r3, #13
	umull	r1, r3, r2, r1
	add	r1, r3, r3, lsl #2
	sub	r1, r2, r1, lsl #1
	str	r1, [sp, #96]
.Lu18BB4_103:
	sub	r4, r7, #1
	add	r8, sp, #80
	add	r6, r0, #252
	mov	r2, r9
	ldr	r1, [r8, r4, lsl #2]
	mov	r3, r11
	str	r6, [sp, #4]
	add	r0, r1, #92
	str	r0, [sp]
	mov	r0, r10
	mov	r1, r5
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	beq	.Lu18BB4_108
@ %bb.104:
	sub	r4, r7, #2
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	ldr	r0, [r8, r4, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, #92
	str	r0, [sp]
	mov	r0, r10
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	beq	.Lu18BB4_108
@ %bb.105:
	sub	r4, r7, #3
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	ldr	r0, [r8, r4, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, #92
	str	r0, [sp]
	mov	r0, r10
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	beq	.Lu18BB4_108
@ %bb.106:
	sub	r4, r7, #4
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	ldr	r0, [r8, r4, lsl #2]
	str	r6, [sp, #4]
	add	r0, r0, #92
	str	r0, [sp]
	mov	r0, r10
	bl	put
	add	r6, r0, r6
	cmp	r4, #0
	beq	.Lu18BB4_108
@ %bb.107:
	add	r0, r8, r7, lsl #2
	mov	r1, r5
	mov	r2, r9
	mov	r3, r11
	ldr	r0, [r0, #-20]
	str	r6, [sp, #4]
	add	r0, r0, #92
	str	r0, [sp]
	mov	r0, r10
	bl	put
	add	r6, r0, r6
.Lu18BB4_108:
	mov	r0, #91
	mov	r1, r5
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	str	r6, [sp, #4]
	bl	put
	add	r0, r6, r0
	mov	r1, #0
	cmp	r11, #900
	str	r1, [sp, #56]                   @ 4-byte Spill
	blo	.Lu18BB4_120
@ %bb.109:
	ldrb	r2, [r9, #1]
	ldrb	r1, [r9]
	ldrb	r3, [r9, #2]
	ldrb	r7, [r9, #3]
	orr	r1, r1, r2, lsl #8
	movw	r2, #20045
	orr	r1, r1, r3, lsl #16
	movt	r2, #12849
	orr	r1, r1, r7, lsl #24
	cmp	r1, r2
	bne	.Lu18BB4_120
@ %bb.110:
	ldrb	r2, [r9, #5]
	ldrb	r1, [r9, #4]
	ldrb	r3, [r9, #6]
	ldrb	r7, [r9, #7]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #223
	bne	.Lu18BB4_115
@ %bb.111:
	ldrb	r2, [r9, #421]
	ldrb	r1, [r9, #420]
	ldrb	r3, [r9, #422]
	ldrb	r7, [r9, #423]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #900
	blo	.Lu18BB4_115
@ %bb.112:
	add	r2, r1, #12
	cmp	r2, r11
	bhi	.Lu18BB4_115
@ %bb.113:
	add	r1, r9, r1
	ldrb	r7, [r1, #9]
	ldrb	r3, [r1, #8]
	orr	r3, r3, r7, lsl #8
	movw	r7, #257
	sub	r7, r3, r7
	cmn	r7, #256
	blo	.Lu18BB4_115
@ %bb.114:
	add	r2, r2, r3, lsl #2
	cmp	r2, r11
	ldrbls	r2, [r1, #4]
	ldrbls	r1, [r1, #5]
	orrls	r1, r2, r1, lsl #8
	ldrls	r2, [sp, #52]                   @ 4-byte Reload
	addls	r2, r1, r2
	strls	r2, [sp, #52]                   @ 4-byte Spill
.Lu18BB4_115:
	ldrb	r2, [r9, #5]
	ldrb	r1, [r9, #4]
	ldrb	r3, [r9, #6]
	ldrb	r7, [r9, #7]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #223
	bne	.Lu18BB4_120
@ %bb.116:
	ldrb	r2, [r9, #425]
	ldrb	r1, [r9, #424]
	ldrb	r3, [r9, #426]
	ldrb	r7, [r9, #427]
	orr	r1, r1, r2, lsl #8
	orr	r1, r1, r3, lsl #16
	orr	r1, r1, r7, lsl #24
	cmp	r1, #900
	blo	.Lu18BB4_120
@ %bb.117:
	add	r2, r1, #12
	cmp	r2, r11
	bhi	.Lu18BB4_120
@ %bb.118:
	add	r1, r9, r1
	ldrb	r7, [r1, #9]
	ldrb	r3, [r1, #8]
	orr	r3, r3, r7, lsl #8
	movw	r7, #257
	sub	r7, r3, r7
	cmn	r7, #256
	blo	.Lu18BB4_120
@ %bb.119:
	add	r2, r2, r3, lsl #2
	cmp	r2, r11
	ldrbls	r2, [r1, #4]
	ldrbls	r1, [r1, #5]
	orrls	r1, r2, r1, lsl #8
	strls	r1, [sp, #56]                   @ 4-byte Spill
.Lu18BB4_120:
	add	r7, r0, #12
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	cmp	r0, #40
	mov	r11, r0
	movhs	r11, #40
	cmp	r0, #0
	beq	.Lu18BB4_125
@ %bb.121:
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	movw	r0, #663
	ldr	r5, [sp, #76]                   @ 4-byte Reload
	mov	r8, #0
	sub	r10, r0, r1
.Lu18BB4_122:                              @ =>This Inner Loop Header: Depth=1
	ldr	r0, [sp, #60]                   @ 4-byte Reload
	ldrb	r0, [r0, r8]
	sub	r1, r0, #127
	cmn	r1, #95
	mov	r1, r5
	movwlo	r0, #95
	add	r6, r0, #73
	mov	r0, r9
	mov	r2, r6
	bl	piece
	cmp	r0, #0
	mov	r1, #0
	ldrbne	r1, [r0, #4]
	add	r8, r8, #1
	ldrbne	r0, [r0, #5]
	orrne	r1, r1, r0, lsl #8
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	add	r4, r7, r0
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	cmp	r8, r0
	mov	r0, r7
	movlo	r0, r4
	add	r0, r0, r1
	cmp	r0, r10
	bgt	.Lu18BB4_126
@ %bb.123:                              @   in Loop: Header=BB4_122 Depth=1
	stm	sp, {r6, r7}
	mov	r2, r9
	ldr	r5, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	mov	r3, r5
	bl	put
	add	r7, r0, r7
	cmp	r11, r8
	bne	.Lu18BB4_122
	b	.Lu18BB4_127
.Lu18BB4_124:
	mvn	r0, #0
	mov	r1, r5
	str	r0, [sp, #4]
	mov	r0, #89
	str	r0, [sp]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	bl	put
	mov	r1, #102
	add	r0, r0, #264
	str	r1, [sp, #136]
	mov	r1, r5
	str	r0, [sp, #140]
	mov	r0, r10
	mov	r2, r9
	mov	r3, r11
	b	.Lu18BB4_128
.Lu18BB4_125:
	ldr	r5, [sp, #76]                   @ 4-byte Reload
	b	.Lu18BB4_127
.Lu18BB4_126:
	mov	r0, #104
	str	r7, [sp, #4]
	str	r0, [sp]
	mov	r2, r9
	ldr	r5, [sp, #76]                   @ 4-byte Reload
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	mov	r3, r5
	bl	put
	mov	r7, r4
.Lu18BB4_127:
	mov	r0, #103
	str	r7, [sp, #140]
	str	r0, [sp, #136]
	mov	r2, r9
	ldr	r0, [sp, #68]                   @ 4-byte Reload
	mov	r3, r5
	ldr	r1, [sp, #72]                   @ 4-byte Reload
.Lu18BB4_128:
	add	sp, sp, #100
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	b	put
.Lu18BB4_129:
	mov	r0, #0
.Lu18BB4_130:
	movw	r2, #52429
	ldr	r1, [sp, #52]                   @ 4-byte Reload
	movt	r2, #52428
	add	r1, r0, r1
	str	r1, [sp, #52]                   @ 4-byte Spill
	b	.Lu18BB4_41
.Lu18BB4_131:
	mov	r0, #0
.Lu18BB4_132:
	add	r7, r0, r7
	b	.Lu18BB4_64
.Lu18func_end4:
	.size	menu_sd, .Lu18func_end4-menu_sd
                                        @ -- End function
	.globl	menu_void                       @ -- Begin function menu_void
	.p2align	2
	.type	menu_void,%function
menu_void:                              @ @menu_void
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #44
	ldr	r5, [sp, #80]
	mov	r9, #0
	cmp	r5, #2
	bhi	.Lu18BB5_34
@ %bb.1:
	ldr	r6, [sp, #84]
	mov	r7, r2
	movw	r2, #39322
	str	r0, [sp, #16]                   @ 4-byte Spill
	cmp	r6, #99
	movt	r2, #6553
	mov	r11, r6
	str	r1, [sp, #12]                   @ 4-byte Spill
	movhs	r11, #99
	mov	r8, #1
	umull	r0, r1, r11, r2
	cmp	r6, #10
	add	r0, r1, r1, lsl #2
	sub	r0, r11, r0, lsl #1
	str	r0, [sp, #24]
	movw	r0, #52429
	movt	r0, #52428
	blo	.Lu18BB5_3
@ %bb.2:
	umull	r0, r1, r11, r0
	mov	r8, #2
	lsr	r0, r1, #3
	umull	r1, r2, r0, r2
	add	r1, r2, r2, lsl #2
	sub	r0, r0, r1, lsl #1
	str	r0, [sp, #28]
.Lu18BB5_3:
	sub	r4, r8, #1
	add	r0, sp, #24
	cmp	r5, #0
	mov	r10, #213
	ldr	r0, [r0, r4, lsl #2]
	movweq	r10, #203
	mov	r1, r3
	add	r2, r0, r10
	mov	r0, r7
	mov	r5, r3
	bl	piece
	cmp	r0, #0
	str	r7, [sp, #20]                   @ 4-byte Spill
	beq	.Lu18BB5_5
@ %bb.4:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r9, r1, r0, lsl #8
	b	.Lu18BB5_6
.Lu18BB5_5:
	mov	r9, #0
.Lu18BB5_6:
	add	r6, sp, #24
	mov	r7, r5
	cmp	r4, #0
	beq	.Lu18BB5_13
@ %bb.7:
	sub	r4, r8, #2
	mov	r1, r7
	ldr	r0, [r6, r4, lsl #2]
	add	r2, r0, r10
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB5_9
@ %bb.8:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB5_10
.Lu18BB5_9:
	mov	r0, #0
.Lu18BB5_10:
	add	r9, r0, r9
	add	r6, sp, #24
	mov	r7, r5
	cmp	r4, #0
	beq	.Lu18BB5_13
@ %bb.11:
	sub	r4, r8, #3
	mov	r1, r7
	ldr	r0, [r6, r4, lsl #2]
	add	r2, r0, r10
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB5_14
@ %bb.12:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB5_15
.Lu18BB5_13:
	ldr	r1, [sp, #80]
	b	.Lu18BB5_25
.Lu18BB5_14:
	mov	r0, #0
.Lu18BB5_15:
	add	r9, r0, r9
	mov	r7, r5
	cmp	r4, #0
	beq	.Lu18BB5_22
@ %bb.16:
	mvn	r0, #3
	orr	r4, r8, r0
	ldr	r0, [sp, #24]
	mov	r1, r7
	add	r2, r0, r10
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB5_18
@ %bb.17:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB5_19
.Lu18BB5_18:
	mov	r0, #0
.Lu18BB5_19:
	add	r9, r0, r9
	mov	r7, r5
	cmp	r4, #0
	beq	.Lu18BB5_22
@ %bb.20:
	ldr	r0, [sp, #24]
	mov	r1, r7
	add	r2, r0, r10
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	bl	piece
	cmp	r0, #0
	beq	.Lu18BB5_23
@ %bb.21:
	ldrb	r1, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r1, r0, lsl #8
	b	.Lu18BB5_24
.Lu18BB5_22:
	add	r6, sp, #24
	ldr	r1, [sp, #80]
	b	.Lu18BB5_25
.Lu18BB5_23:
	mov	r0, #0
.Lu18BB5_24:
	ldr	r1, [sp, #80]
	add	r6, sp, #24
	add	r9, r0, r9
	mov	r7, r5
.Lu18BB5_25:
	movw	r0, #510
	cmp	r1, #1
	movweq	r0, #522
	cmp	r1, #0
	movweq	r0, #414
	cmp	r9, #0
	beq	.Lu18BB5_33
@ %bb.26:
	movw	r1, #52429
	mov	r8, #1
	movt	r1, #52428
	umull	r1, r2, r11, r1
	lsr	r1, r2, #3
	add	r2, r1, r1, lsl #2
	sub	r2, r11, r2, lsl #1
	str	r2, [sp, #24]
	ldr	r2, [sp, #84]
	cmp	r2, #10
	blo	.Lu18BB5_28
@ %bb.27:
	movw	r2, #39322
	mov	r8, #2
	movt	r2, #6553
	umull	r2, r3, r1, r2
	add	r2, r3, r3, lsl #2
	sub	r1, r1, r2, lsl #1
	str	r1, [sp, #28]
.Lu18BB5_28:
	sub	r4, r8, #1
	sub	r5, r0, r9, lsr #1
	ldr	r11, [sp, #12]                  @ 4-byte Reload
	mov	r3, r7
	ldr	r1, [r6, r4, lsl #2]
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	add	r0, r1, r10
	str	r0, [sp]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r1, r11
	str	r5, [sp, #4]
	bl	put
	cmp	r4, #0
	beq	.Lu18BB5_34
@ %bb.29:
	sub	r4, r8, #2
	add	r5, r0, r5
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	mov	r3, r7
	ldr	r1, [r6, r4, lsl #2]
	str	r5, [sp, #4]
	add	r0, r1, r10
	str	r0, [sp]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r1, r11
	bl	put
	cmp	r4, #0
	beq	.Lu18BB5_34
@ %bb.30:
	sub	r4, r8, #3
	add	r5, r0, r5
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	mov	r3, r7
	ldr	r1, [r6, r4, lsl #2]
	str	r5, [sp, #4]
	add	r0, r1, r10
	str	r0, [sp]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r1, r11
	bl	put
	cmp	r4, #0
	beq	.Lu18BB5_34
@ %bb.31:
	add	r5, r0, r5
	ldr	r0, [sp, #24]
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	mov	r1, r11
	add	r0, r0, r10
	str	r0, [sp]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r3, r7
	str	r5, [sp, #4]
	bl	put
	cmp	r8, #4
	beq	.Lu18BB5_34
@ %bb.32:
	ldr	r1, [sp, #24]
	add	r0, r0, r5
	str	r0, [sp, #4]
	mov	r3, r7
	add	r0, r1, r10
	str	r0, [sp]
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mov	r1, r11
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	bl	put
	b	.Lu18BB5_34
.Lu18BB5_33:
	mov	r9, #0
.Lu18BB5_34:
	mov	r0, r9
	add	sp, sp, #44
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lu18func_end5:
	.size	menu_void, .Lu18func_end5-menu_void
                                        @ -- End function
	.p2align	2                               @ -- Begin function piece
	.type	piece,%function
piece:                                  @ @piece
@ %bb.0:
	mov	r3, r0
	mov	r0, #0
	cmp	r1, #900
	bxlo	lr
.Lu18BB6_1:
	push	{r4, r5, r6, lr}
	ldrb	lr, [r3, #1]
	ldrb	r12, [r3]
	ldrb	r6, [r3, #2]
	ldrb	r5, [r3, #3]
	orr	r4, r12, lr, lsl #8
	orr	r6, r4, r6, lsl #16
	orr	r6, r6, r5, lsl #24
	movw	r5, #20045
	movt	r5, #12849
	cmp	r6, r5
	bne	.Lu18BB6_7
@ %bb.2:
	cmp	r2, #222
	bhi	.Lu18BB6_7
@ %bb.3:
	ldrb	r5, [r3, #5]
	ldrb	r12, [r3, #4]
	ldrb	r4, [r3, #6]
	ldrb	r6, [r3, #7]
	orr	r5, r12, r5, lsl #8
	orr	r5, r5, r4, lsl #16
	orr	r6, r5, r6, lsl #24
	cmp	r6, #223
	bne	.Lu18BB6_7
@ %bb.4:
	add	r2, r3, r2, lsl #2
	ldrb	r5, [r2, #9]
	ldrb	r6, [r2, #8]
	ldrb	r4, [r2, #10]
	ldrb	r2, [r2, #11]
	orr	r6, r6, r5, lsl #8
	orr	r6, r6, r4, lsl #16
	orr	r2, r6, r2, lsl #24
	cmp	r2, #900
	blo	.Lu18BB6_7
@ %bb.5:
	add	r12, r2, #12
	cmp	r12, r1
	bhi	.Lu18BB6_7
@ %bb.6:
	add	r0, r3, r2
	ldrb	r3, [r0, #9]
	ldrb	r2, [r0, #8]
	orr	r2, r2, r3, lsl #8
	add	r3, r12, r2, lsl #2
	cmp	r3, r1
	movw	r1, #257
	sub	r1, r2, r1
	movwhi	r0, #0
	cmn	r1, #256
	movwlo	r0, #0
.Lu18BB6_7:
	pop	{r4, r5, r6, lr}
	bx	lr
.Lu18func_end6:
	.size	piece, .Lu18func_end6-piece
                                        @ -- End function
