@ 由 tools/build_v28.py（build_c18.compile_c） 从 src/gb422.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access -fwrapv
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	gb422_work_bytes                @ -- Begin function gb422_work_bytes
	.p2align	2
	.type	gb422_work_bytes,%function
gb422_work_bytes:                       @ @gb422_work_bytes
@ %bb.0:
	movw	r0, #25388
	bx	lr
.Lq28func_end0:
	.size	gb422_work_bytes, .Lq28func_end0-gb422_work_bytes
                                        @ -- End function
	.globl	gb422_need                      @ -- Begin function gb422_need
	.p2align	2
	.type	gb422_need,%function
gb422_need:                             @ @gb422_need
@ %bb.0:
	mov	r3, r0
	mov	r0, #0
	cmp	r1, #4
	blo	.Lq28BB1_2
@ %bb.1:
	ldrb	r2, [r3]
	cmp	r2, #255
	ldrbeq	r2, [r3, #1]
	cmpeq	r2, #216
	beq	.Lq28BB1_3
.Lq28BB1_2:
	bx	lr
.Lq28BB1_3:
	cmp	r1, #6
	bxlo	lr
.Lq28BB1_4:
	push	{r4, r5, r6, r7, r11, lr}
	mov	r4, #2
	mov	r12, #1
	movw	lr, #273
	b	.Lq28BB1_6
.Lq28BB1_5:                                @   in Loop: Header=BB1_6 Depth=1
	add	r2, r4, #4
	cmp	r2, r1
	bhi	.Lq28BB1_18
.Lq28BB1_6:                                @ =>This Inner Loop Header: Depth=1
	mov	r2, r3
	mov	r6, r4
	ldrb	r4, [r2, r4]!
	cmp	r4, #255
	bne	.Lq28BB1_18
@ %bb.7:                                @   in Loop: Header=BB1_6 Depth=1
	add	r4, r6, #1
	ldrb	r5, [r3, r4]
	cmp	r5, #255
	beq	.Lq28BB1_5
@ %bb.8:                                @   in Loop: Header=BB1_6 Depth=1
	ldrb	r4, [r2, #2]
	ldrb	r7, [r2, #3]
	orr	r7, r7, r4, lsl #8
	cmp	r7, #2
	blo	.Lq28BB1_18
@ %bb.9:                                @   in Loop: Header=BB1_6 Depth=1
	add	r4, r6, r7
	add	r4, r4, #2
	cmp	r4, r1
	bhi	.Lq28BB1_18
@ %bb.10:                               @   in Loop: Header=BB1_6 Depth=1
	cmp	r5, #218
	beq	.Lq28BB1_18
@ %bb.11:                               @   in Loop: Header=BB1_6 Depth=1
	cmp	r5, #192
	beq	.Lq28BB1_15
@ %bb.12:                               @   in Loop: Header=BB1_6 Depth=1
	sub	r2, r5, #193
	cmp	r2, #14
	bhi	.Lq28BB1_5
@ %bb.13:                               @   in Loop: Header=BB1_6 Depth=1
	sub	r2, r5, #196
	cmp	r2, #8
	bhi	.Lq28BB1_18
@ %bb.14:                               @   in Loop: Header=BB1_6 Depth=1
	tst	lr, r12, lsl r2
	bne	.Lq28BB1_5
	b	.Lq28BB1_18
.Lq28BB1_15:
	cmp	r7, #17
	blo	.Lq28BB1_18
@ %bb.16:
	ldrb	r1, [r2, #9]
	cmp	r1, #3
	ldrbeq	r1, [r2, #11]
	cmpeq	r1, #17
	bne	.Lq28BB1_18
@ %bb.17:
	ldrb	r1, [r2, #14]
	cmp	r1, #17
	ldrbeq	r0, [r2, #17]
	subeq	r0, r0, #17
	clzeq	r0, r0
	lsreq	r0, r0, #5
.Lq28BB1_18:
	pop	{r4, r5, r6, r7, r11, lr}
	bx	lr
.Lq28func_end1:
	.size	gb422_need, .Lq28func_end1-gb422_need
                                        @ -- End function
	.globl	gb422_run                       @ -- Begin function gb422_run
	.p2align	2
	.type	gb422_run,%function
gb422_run:                              @ @gb422_run
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #308
	mov	r9, #0
	cmp	r1, #4
	blo	.Lq28BB2_501
@ %bb.1:
	ldrb	r7, [r0]
	cmp	r7, #255
	bne	.Lq28BB2_501
@ %bb.2:
	str	r0, [sp, #260]                  @ 4-byte Spill
	ldrb	r0, [r0, #1]
	str	r1, [sp, #264]                  @ 4-byte Spill
	cmp	r0, #216
	bne	.Lq28BB2_501
@ %bb.3:
	ldr	r10, [sp, #344]
	movw	r0, #4130
	add	r4, r10, r0
	mov	r8, r10
	strb	r9, [r8, #512]!
	strb	r9, [r4]
	mov	r0, r8
	mov	r1, r8
	strb	r9, [r0, #454]!
	str	r0, [sp, #256]                  @ 4-byte Spill
	ldr	r0, [sp, #264]                  @ 4-byte Reload
	strb	r9, [r1, #2262]!
	cmp	r0, #6
	str	r9, [r4, #58]
	str	r9, [r4, #38]
	strb	r9, [r8, #3]
	strb	r9, [r8, #2]
	strb	r9, [r8, #1]
	strb	r9, [r8, #2714]
	strb	r9, [r8, #3166]
	strb	r9, [r8, #906]
	strb	r9, [r8, #1358]
	strb	r9, [r8, #1810]
	blo	.Lq28BB2_501
@ %bb.4:
	movw	r0, #25312
	str	r1, [sp, #232]                  @ 4-byte Spill
	add	r0, r10, r0
	str	r0, [sp, #212]                  @ 4-byte Spill
	movw	r0, #4140
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	add	r0, r10, r0
	str	r0, [sp, #224]                  @ 4-byte Spill
	movw	r0, #15971
	ldr	r11, [sp, #264]                 @ 4-byte Reload
	add	r0, r10, r0
	str	r0, [sp, #220]                  @ 4-byte Spill
	movw	r0, #21856
	str	r3, [sp, #216]                  @ 4-byte Spill
	add	r0, r10, r0
	str	r0, [sp, #228]                  @ 4-byte Spill
	add	r0, r4, #26
	str	r0, [sp, #240]                  @ 4-byte Spill
	add	r0, r4, #14
	str	r0, [sp, #236]                  @ 4-byte Spill
	add	r0, r4, #2
	str	r0, [sp, #244]                  @ 4-byte Spill
	mov	r3, #2
	mov	r0, #0
	str	r0, [sp, #248]                  @ 4-byte Spill
	b	.Lq28BB2_7
.Lq28BB2_5:                                @   in Loop: Header=BB2_7 Depth=1
	add	r3, r3, #2
.Lq28BB2_6:                                @   in Loop: Header=BB2_7 Depth=1
	add	r0, r3, #4
	cmp	r0, r11
	bhi	.Lq28BB2_500
.Lq28BB2_7:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_18 Depth 2
                                        @       Child Loop BB2_24 Depth 3
                                        @       Child Loop BB2_26 Depth 3
                                        @     Child Loop BB2_33 Depth 2
                                        @       Child Loop BB2_39 Depth 3
	mov	r0, r1
	ldrb	r7, [r0, r3]!
	cmp	r7, #255
	bne	.Lq28BB2_500
@ %bb.8:                                @   in Loop: Header=BB2_7 Depth=1
	add	r7, r3, #1
	ldrb	r6, [r1, r7]
	cmp	r6, #216
	beq	.Lq28BB2_5
@ %bb.9:                                @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #255
	bne	.Lq28BB2_11
@ %bb.10:                               @   in Loop: Header=BB2_7 Depth=1
	mov	r3, r7
	b	.Lq28BB2_6
.Lq28BB2_11:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #1
	andne	r7, r6, #248
	cmpne	r7, #208
	beq	.Lq28BB2_5
@ %bb.12:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r7, [r0, #2]
	ldrb	r5, [r0, #3]
	orr	r5, r5, r7, lsl #8
	cmp	r5, #2
	blo	.Lq28BB2_500
@ %bb.13:                               @   in Loop: Header=BB2_7 Depth=1
	add	r7, r3, r5
	add	r3, r7, #2
	cmp	r3, r11
	bhi	.Lq28BB2_500
@ %bb.14:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #221
	beq	.Lq28BB2_41
@ %bb.15:                               @   in Loop: Header=BB2_7 Depth=1
	add	lr, r0, #4
	add	r7, r0, r5
	add	r7, r7, #2
	cmp	r6, #219
	str	r7, [sp, #252]                  @ 4-byte Spill
	beq	.Lq28BB2_30
@ %bb.16:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #196
	bne	.Lq28BB2_43
@ %bb.17:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r5, #2
	beq	.Lq28BB2_6
.Lq28BB2_18:                               @   Parent Loop BB2_7 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_24 Depth 3
                                        @       Child Loop BB2_26 Depth 3
	ldrb	r0, [lr]
	cmp	r0, #31
	bhi	.Lq28BB2_500
@ %bb.19:                               @   in Loop: Header=BB2_18 Depth=2
	and	r7, r0, #15
	cmp	r7, #3
	bhi	.Lq28BB2_500
@ %bb.20:                               @   in Loop: Header=BB2_18 Depth=2
	add	r11, lr, #17
	ldr	r1, [sp, #252]                  @ 4-byte Reload
	str	r3, [sp, #176]                  @ 4-byte Spill
	cmp	r11, r1
	bhi	.Lq28BB2_500
@ %bb.21:                               @   in Loop: Header=BB2_18 Depth=2
	mov	r1, #452
	str	r4, [sp, #172]                  @ 4-byte Spill
	smulbb	r4, r7, r1
	cmp	r0, #16
	movw	r0, #2324
	mov	r9, #0
	movwlo	r0, #516
	add	r12, r10, r0
	strb	r9, [r12, r4]!
	ldrb	r10, [lr, #1]
	strb	r10, [r12, #1]
	ldrb	r7, [lr, #2]
	strb	r7, [r12, #2]
	ldrb	r0, [lr, #3]
	add	r7, r7, r10
	strb	r0, [r12, #3]
	str	r0, [sp, #208]                  @ 4-byte Spill
	ldrb	r0, [lr, #4]
	strb	r0, [r12, #4]
	str	r0, [sp, #204]                  @ 4-byte Spill
	ldrb	r0, [lr, #5]
	strb	r0, [r12, #5]
	str	r0, [sp, #200]                  @ 4-byte Spill
	ldrb	r0, [lr, #6]
	ldr	r3, [sp, #208]                  @ 4-byte Reload
	strb	r0, [r12, #6]
	str	r0, [sp, #196]                  @ 4-byte Spill
	add	r7, r7, r3
	ldrb	r0, [lr, #7]
	ldr	r3, [sp, #204]                  @ 4-byte Reload
	strb	r0, [r12, #7]
	str	r0, [sp, #192]                  @ 4-byte Spill
	add	r7, r7, r3
	ldrb	r0, [lr, #8]
	ldr	r3, [sp, #200]                  @ 4-byte Reload
	strb	r0, [r12, #8]
	str	r0, [sp, #188]                  @ 4-byte Spill
	add	r7, r7, r3
	ldrb	r0, [lr, #9]
	ldr	r3, [sp, #196]                  @ 4-byte Reload
	strb	r0, [r12, #9]
	str	r0, [sp, #184]                  @ 4-byte Spill
	add	r7, r7, r3
	ldrb	r0, [lr, #10]
	ldr	r3, [sp, #192]                  @ 4-byte Reload
	strb	r0, [r12, #10]
	ldrb	r6, [lr, #11]
	add	r7, r7, r3
	ldr	r3, [sp, #188]                  @ 4-byte Reload
	strb	r6, [r12, #11]
	ldrb	r5, [lr, #12]
	add	r7, r7, r3
	ldr	r3, [sp, #184]                  @ 4-byte Reload
	strb	r5, [r12, #12]
	str	r0, [sp, #180]                  @ 4-byte Spill
	add	r7, r7, r3
	ldrb	r4, [lr, #13]
	ldr	r3, [sp, #180]                  @ 4-byte Reload
	strb	r4, [r12, #13]
	ldrb	r1, [lr, #14]
	add	r7, r7, r3
	strb	r1, [r12, #14]
	add	r6, r7, r6
	ldrb	r0, [lr, #15]
	add	r5, r6, r5
	strb	r0, [r12, #15]
	add	r4, r5, r4
	ldrb	lr, [lr, #16]
	add	r1, r4, r1
	add	r0, r1, r0
	strb	lr, [r12, #16]
	add	r4, r0, lr
	cmp	r4, #256
	addls	lr, r11, r4
	ldrls	r0, [sp, #252]                  @ 4-byte Reload
	cmpls	lr, r0
	bhi	.Lq28BB2_501
@ %bb.22:                               @   in Loop: Header=BB2_18 Depth=2
	cmp	r4, #0
	beq	.Lq28BB2_25
@ %bb.23:                               @   in Loop: Header=BB2_18 Depth=2
	add	r5, r12, #17
	mov	r0, #0
.Lq28BB2_24:                               @   Parent Loop BB2_7 Depth=1
                                        @     Parent Loop BB2_18 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r1, [r11, r0]
	strb	r1, [r5, r0]
	add	r0, r0, #1
	cmp	r0, r4
	blo	.Lq28BB2_24
.Lq28BB2_25:                               @   in Loop: Header=BB2_18 Depth=2
	mov	r9, #0
	movw	r5, #418
	mov	r4, #0
	mov	r6, #0
	mov	r7, #0
	mov	r10, #1
.Lq28BB2_26:                               @   Parent Loop BB2_7 Depth=1
                                        @     Parent Loop BB2_18 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r0, r12, r5
	add	r11, r12, r4, lsl #2
	strh	r7, [r0]
	add	r0, r12, r4
	str	r6, [r11, #352]
	add	r4, r4, #1
	ldrb	r0, [r0, #1]
	add	r7, r7, r0
	cmp	r0, #0
	sub	r1, r7, #1
	mvneq	r1, #0
	cmp	r7, r10, lsl r4
	str	r1, [r11, #280]
	bgt	.Lq28BB2_501
@ %bb.27:                               @   in Loop: Header=BB2_26 Depth=3
	add	r6, r6, r0
	add	r5, r5, #2
	lsl	r7, r7, #1
	cmp	r4, #16
	bne	.Lq28BB2_26
@ %bb.28:                               @   in Loop: Header=BB2_18 Depth=2
	ldr	r10, [sp, #344]
	mvn	r0, #-2147483648
	ldr	r4, [sp, #172]                  @ 4-byte Reload
	cmp	r6, #256
	ldr	r1, [sp, #252]                  @ 4-byte Reload
	str	r0, [r12, #344]
	bgt	.Lq28BB2_501
@ %bb.29:                               @   in Loop: Header=BB2_18 Depth=2
	cmp	lr, r1
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	ldr	r11, [sp, #264]                 @ 4-byte Reload
	mov	r0, #1
	ldr	r3, [sp, #176]                  @ 4-byte Reload
	strb	r0, [r12, #450]
	blo	.Lq28BB2_18
	b	.Lq28BB2_6
.Lq28BB2_30:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r5, #2
	beq	.Lq28BB2_6
@ %bb.31:                               @   in Loop: Header=BB2_7 Depth=1
	ldr	r1, [sp, #252]                  @ 4-byte Reload
	mov	r11, r4
	b	.Lq28BB2_33
.Lq28BB2_32:                               @   in Loop: Header=BB2_33 Depth=2
	mov	r0, #1
	mov	lr, r9
	cmp	r9, r1
	strb	r0, [r8, r12]
	bhs	.Lq28BB2_64
.Lq28BB2_33:                               @   Parent Loop BB2_7 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_39 Depth 3
	mov	r4, lr
	ldrb	r0, [r4], #1
	cmp	r0, #31
	bhi	.Lq28BB2_500
@ %bb.34:                               @   in Loop: Header=BB2_33 Depth=2
	and	r12, r0, #15
	cmp	r12, #3
	bhi	.Lq28BB2_500
@ %bb.35:                               @   in Loop: Header=BB2_33 Depth=2
	cmp	r0, #16
	mov	r5, #128
	movwlo	r5, #64
	add	r9, r4, r5
	cmp	r9, r1
	bhi	.Lq28BB2_500
@ %bb.36:                               @   in Loop: Header=BB2_33 Depth=2
	add	r4, r10, r12, lsl #7
	mov	r7, #0
	b	.Lq28BB2_39
.Lq28BB2_37:                               @   in Loop: Header=BB2_39 Depth=3
	add	r5, lr, r7
	ldrb	r5, [r5, #1]
.Lq28BB2_38:                               @   in Loop: Header=BB2_39 Depth=3
	add	r7, r7, #1
	strh	r5, [r4], #2
	cmp	r7, #64
	beq	.Lq28BB2_32
.Lq28BB2_39:                               @   Parent Loop BB2_7 Depth=1
                                        @     Parent Loop BB2_33 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	cmp	r0, #16
	blo	.Lq28BB2_37
@ %bb.40:                               @   in Loop: Header=BB2_39 Depth=3
	add	r5, lr, r7, lsl #1
	ldrb	r6, [r5, #1]
	ldrb	r5, [r5, #2]
	orr	r5, r5, r6, lsl #8
	b	.Lq28BB2_38
.Lq28BB2_41:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r5, #4
	blo	.Lq28BB2_500
@ %bb.42:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r6, [r0, #4]
	ldrb	r0, [r0, #5]
	orr	r0, r0, r6, lsl #8
	str	r0, [r4, #58]
	b	.Lq28BB2_6
.Lq28BB2_43:                               @   in Loop: Header=BB2_7 Depth=1
	and	r1, r6, #254
	cmp	r1, #192
	bne	.Lq28BB2_60
@ %bb.44:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r5, #17
	blo	.Lq28BB2_500
@ %bb.45:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r1, [lr]
	cmp	r1, #8
	bne	.Lq28BB2_500
@ %bb.46:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r1, [r0, #5]
	ldrb	r7, [r0, #6]
	orr	r7, r7, r1, lsl #8
	str	r7, [r4, #46]
	ldrb	r1, [r0, #7]
	ldrb	r6, [r0, #8]
	orr	r6, r6, r1, lsl #8
	str	r6, [r4, #42]
	ldrb	r1, [r0, #9]
	str	r1, [r4, #38]
	cmp	r1, #3
	bne	.Lq28BB2_500
@ %bb.47:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #0
	beq	.Lq28BB2_500
@ %bb.48:                               @   in Loop: Header=BB2_7 Depth=1
	movw	r1, #481
	sub	r1, r7, r1
	cmn	r1, #480
	blo	.Lq28BB2_500
@ %bb.49:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #720
	bhi	.Lq28BB2_500
@ %bb.50:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r1, [r0, #10]
	strb	r1, [r4, #2]
	ldrb	r1, [r0, #11]
	lsr	r10, r1, #4
	strb	r10, [r4, #3]
	ldrb	r1, [r0, #11]
	and	lr, r1, #15
	strb	lr, [r4, #4]
	ldrb	r1, [r0, #12]
	strb	r1, [r4, #5]
	cmp	r1, #3
	bhi	.Lq28BB2_500
@ %bb.51:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r1, [r0, #13]
	strb	r1, [r4, #14]
	ldrb	r1, [r0, #14]
	lsr	r9, r1, #4
	strb	r9, [r4, #15]
	ldrb	r1, [r0, #14]
	and	r12, r1, #15
	strb	r12, [r4, #16]
	ldrb	r1, [r0, #15]
	strb	r1, [r4, #17]
	cmp	r1, #3
	bhi	.Lq28BB2_500
@ %bb.52:                               @   in Loop: Header=BB2_7 Depth=1
	ldrb	r1, [r0, #16]
	strb	r1, [r4, #26]
	ldrb	r1, [r0, #17]
	lsr	r6, r1, #4
	strb	r6, [r4, #27]
	ldrb	r1, [r0, #17]
	and	r7, r1, #15
	strb	r7, [r4, #28]
	ldrb	r0, [r0, #18]
	strb	r0, [r4, #29]
	cmp	r0, #3
	bhi	.Lq28BB2_500
@ %bb.53:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r10, #1
	ldr	r10, [sp, #344]
	bne	.Lq28BB2_500
@ %bb.54:                               @   in Loop: Header=BB2_7 Depth=1
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	cmp	lr, #1
	bne	.Lq28BB2_500
@ %bb.55:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r9, #1
	bne	.Lq28BB2_500
@ %bb.56:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r12, #1
	bne	.Lq28BB2_500
@ %bb.57:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #1
	bne	.Lq28BB2_500
@ %bb.58:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r7, #1
	bne	.Lq28BB2_500
@ %bb.59:                               @   in Loop: Header=BB2_7 Depth=1
	mov	r7, #1
	mov	r0, #1
	str	r7, [r4, #54]
	str	r0, [sp, #248]                  @ 4-byte Spill
	str	r7, [r4, #50]
	b	.Lq28BB2_6
.Lq28BB2_60:                               @   in Loop: Header=BB2_7 Depth=1
	and	r1, r6, #251
	mov	r11, r4
	subs	r7, r1, #200
	sub	r1, r6, #194
	movwne	r7, #1
	cmp	r1, #14
	mov	r4, #0
	mov	r9, #0
	movwlo	r4, #1
	cmp	r6, #217
	beq	.Lq28BB2_501
@ %bb.61:                               @   in Loop: Header=BB2_7 Depth=1
	ands	r1, r4, r7
	bne	.Lq28BB2_501
@ %bb.62:                               @   in Loop: Header=BB2_7 Depth=1
	cmp	r6, #218
	beq	.Lq28BB2_65
@ %bb.63:                               @   in Loop: Header=BB2_7 Depth=1
	ldr	r10, [sp, #344]
.Lq28BB2_64:                               @   in Loop: Header=BB2_7 Depth=1
	mov	r4, r11
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	ldr	r11, [sp, #264]                 @ 4-byte Reload
	b	.Lq28BB2_6
.Lq28BB2_65:
	ldr	r1, [sp, #248]                  @ 4-byte Reload
	cmp	r1, #0
	beq	.Lq28BB2_501
@ %bb.66:
	cmp	r5, #12
	blo	.Lq28BB2_501
@ %bb.67:
	ldrb	r1, [lr]
	cmp	r1, #3
	bne	.Lq28BB2_501
@ %bb.68:
	str	r2, [sp, #252]                  @ 4-byte Spill
	mov	r5, #0
	ldr	r2, [sp, #244]                  @ 4-byte Reload
	ldrb	r1, [r0, #5]
	ldr	r7, [sp, #236]                  @ 4-byte Reload
	ldrb	lr, [r2]
	cmp	lr, r1
	moveq	r5, r2
	ldrb	r2, [r7]
	cmp	r2, r1
	moveq	r5, r7
	ldr	r7, [sp, #240]                  @ 4-byte Reload
	ldrb	r6, [r7]
	cmp	r6, r1
	moveq	r5, r7
	cmp	r5, #0
	beq	.Lq28BB2_501
@ %bb.69:
	ldrb	r1, [r0, #6]
	and	r4, r1, #15
	cmp	r1, #63
	lsr	r7, r1, #4
	cmpls	r4, #3
	strb	r4, [r5, #5]
	strb	r7, [r5, #4]
	bhi	.Lq28BB2_501
@ %bb.70:
	mov	r12, #452
	smulbb	r1, r7, r12
	ldr	r7, [sp, #256]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	beq	.Lq28BB2_501
@ %bb.71:
	smulbb	r1, r4, r12
	ldr	r7, [sp, #232]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	ldrbne	r1, [r5, #3]
	ldrbne	r1, [r8, r1]
	cmpne	r1, #0
	beq	.Lq28BB2_501
@ %bb.72:
	str	r9, [r5, #8]
	mov	r5, #0
	ldrb	r1, [r0, #7]
	ldr	r7, [sp, #244]                  @ 4-byte Reload
	cmp	lr, r1
	moveq	r5, r7
	ldr	r7, [sp, #236]                  @ 4-byte Reload
	cmp	r2, r1
	moveq	r5, r7
	cmp	r6, r1
	ldr	r1, [sp, #240]                  @ 4-byte Reload
	moveq	r5, r1
	cmp	r5, #0
	beq	.Lq28BB2_501
@ %bb.73:
	ldrb	r1, [r0, #8]
	and	r4, r1, #15
	cmp	r1, #63
	lsr	r7, r1, #4
	cmpls	r4, #3
	strb	r4, [r5, #5]
	strb	r7, [r5, #4]
	bhi	.Lq28BB2_501
@ %bb.74:
	smulbb	r1, r7, r12
	ldr	r7, [sp, #256]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	beq	.Lq28BB2_501
@ %bb.75:
	smulbb	r1, r4, r12
	ldr	r7, [sp, #232]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	ldrbne	r1, [r5, #3]
	ldrbne	r1, [r8, r1]
	cmpne	r1, #0
	beq	.Lq28BB2_501
@ %bb.76:
	str	r9, [r5, #8]
	mov	r5, #0
	ldrb	r1, [r0, #9]
	ldr	r7, [sp, #244]                  @ 4-byte Reload
	cmp	lr, r1
	moveq	r5, r7
	ldr	r7, [sp, #236]                  @ 4-byte Reload
	cmp	r2, r1
	moveq	r5, r7
	cmp	r6, r1
	ldr	r1, [sp, #240]                  @ 4-byte Reload
	moveq	r5, r1
	cmp	r5, #0
	beq	.Lq28BB2_501
@ %bb.77:
	ldrb	r1, [r0, #10]
	and	r4, r1, #15
	cmp	r1, #63
	lsr	r7, r1, #4
	cmpls	r4, #3
	strb	r4, [r5, #5]
	strb	r7, [r5, #4]
	bhi	.Lq28BB2_501
@ %bb.78:
	smulbb	r1, r7, r12
	ldr	r7, [sp, #256]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	beq	.Lq28BB2_501
@ %bb.79:
	smulbb	r1, r4, r12
	ldr	r7, [sp, #232]                  @ 4-byte Reload
	ldrb	r1, [r7, r1]
	cmp	r1, #0
	ldrbne	r1, [r5, #3]
	ldrbne	r1, [r8, r1]
	cmpne	r1, #0
	beq	.Lq28BB2_501
@ %bb.80:
	str	r9, [r5, #8]
	ldrb	r1, [r0, #5]
	cmp	r1, lr
	ldrbeq	r1, [r0, #7]
	cmpeq	r1, r2
	bne	.Lq28BB2_501
@ %bb.81:
	cmp	r3, #0
	beq	.Lq28BB2_501
@ %bb.82:
	ldr	r1, [sp, #344]
	ldrb	r0, [r0, #9]
	cmp	r0, r6
	bne	.Lq28BB2_501
@ %bb.83:
	movw	r0, #21728
	add	r8, r1, r0
	ldr	r0, [r11, #42]
	mov	r7, #50
	str	r0, [sp, #140]                  @ 4-byte Spill
	movw	r6, #5243
	ldr	r0, [r11, #46]
	str	r0, [sp, #72]                   @ 4-byte Spill
	movw	r2, :lower16:(STD_QC-(.Lq28PC2_0+8))
	movt	r2, :upper16:(STD_QC-(.Lq28PC2_0+8))
	movw	r5, :lower16:(STD_QL-(.Lq28PC2_1+8))
	movt	r5, :upper16:(STD_QL-(.Lq28PC2_1+8))
	ldr	r4, [sp, #228]                  @ 4-byte Reload
.Lq28PC2_0:
	add	r2, pc, r2
.Lq28PC2_1:
	add	r5, pc, r5
	mov	r0, #0
.Lq28BB2_84:                               @ =>This Inner Loop Header: Depth=1
	ldrb	r1, [r2, r0]
	add	r1, r7, r1, lsl #4
	smulbb	r1, r1, r6
	lsr	r1, r1, #19
	strh	r1, [r4]
	ldrb	r1, [r5, r0]
	add	r0, r0, #1
	cmp	r0, #64
	add	r1, r7, r1, lsl #4
	smulbb	r1, r1, r6
	lsr	r1, r1, #19
	strh	r1, [r4, #-128]
	add	r4, r4, #2
	bne	.Lq28BB2_84
@ %bb.85:
	movw	r9, :lower16:(DC_L_BITS-(.Lq28PC2_2+8))
	ldr	r1, [sp, #344]
	movt	r9, :upper16:(DC_L_BITS-(.Lq28PC2_2+8))
	movw	r12, :lower16:(DC_VALS-(.Lq28PC2_3+8))
	movt	r12, :upper16:(DC_VALS-(.Lq28PC2_3+8))
	movw	r0, #24032
	add	r2, r1, r0
	movw	r0, #21984
	add	r6, r1, r0
.Lq28PC2_2:
	add	r9, pc, r9
.Lq28PC2_3:
	add	r12, pc, r12
	mov	lr, #0
	mov	r4, #1
	mov	r5, #0
	b	.Lq28BB2_87
.Lq28BB2_86:                               @   in Loop: Header=BB2_87 Depth=1
	add	r4, r4, #1
	lsl	r5, r5, #1
	cmp	r4, #17
	beq	.Lq28BB2_90
.Lq28BB2_87:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_89 Depth 2
	ldrb	r0, [r9, r4]
	cmp	r0, #0
	beq	.Lq28BB2_86
@ %bb.88:                               @   in Loop: Header=BB2_87 Depth=1
	add	r7, r12, lr
	add	lr, lr, r0
.Lq28BB2_89:                               @   Parent Loop BB2_87 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r7], #1
	subs	r0, r0, #1
	strb	r4, [r2, r1]
	add	r1, r6, r1, lsl #1
	strh	r5, [r1]
	add	r5, r5, #1
	bne	.Lq28BB2_89
	b	.Lq28BB2_86
.Lq28BB2_90:
	ldr	r1, [sp, #344]
	movw	r0, #24288
	mov	r7, #0
	mov	r4, #1
	add	r2, r1, r0
	movw	r0, #22496
	add	r6, r1, r0
	mov	r5, #0
	b	.Lq28BB2_92
.Lq28BB2_91:                               @   in Loop: Header=BB2_92 Depth=1
	add	r4, r4, #1
	lsl	r5, r5, #1
	cmp	r4, #17
	beq	.Lq28BB2_95
.Lq28BB2_92:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_94 Depth 2
	movw	r0, :lower16:(AC_L_BITS-(.Lq28PC2_4+8))
	movt	r0, :upper16:(AC_L_BITS-(.Lq28PC2_4+8))
.Lq28PC2_4:
	add	r0, pc, r0
	ldrb	r0, [r0, r4]
	cmp	r0, #0
	beq	.Lq28BB2_91
@ %bb.93:                               @   in Loop: Header=BB2_92 Depth=1
	movw	r1, :lower16:(AC_L_VALS-(.Lq28PC2_5+8))
	movt	r1, :upper16:(AC_L_VALS-(.Lq28PC2_5+8))
.Lq28PC2_5:
	add	r1, pc, r1
	add	lr, r1, r7
	add	r7, r7, r0
.Lq28BB2_94:                               @   Parent Loop BB2_92 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [lr], #1
	subs	r0, r0, #1
	strb	r4, [r2, r1]
	add	r1, r6, r1, lsl #1
	strh	r5, [r1]
	add	r5, r5, #1
	bne	.Lq28BB2_94
	b	.Lq28BB2_91
.Lq28BB2_95:
	ldr	r1, [sp, #344]
	movw	r0, #24544
	mov	lr, #0
	mov	r7, #1
	add	r2, r1, r0
	movw	r0, #23008
	add	r6, r1, r0
	mov	r5, #0
	b	.Lq28BB2_97
.Lq28BB2_96:                               @   in Loop: Header=BB2_97 Depth=1
	add	r7, r7, #1
	lsl	r5, r5, #1
	cmp	r7, #17
	beq	.Lq28BB2_100
.Lq28BB2_97:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_99 Depth 2
	movw	r0, :lower16:(DC_C_BITS-(.Lq28PC2_6+8))
	movt	r0, :upper16:(DC_C_BITS-(.Lq28PC2_6+8))
.Lq28PC2_6:
	add	r0, pc, r0
	ldrb	r0, [r0, r7]
	cmp	r0, #0
	beq	.Lq28BB2_96
@ %bb.98:                               @   in Loop: Header=BB2_97 Depth=1
	add	r4, r12, lr
	add	lr, lr, r0
.Lq28BB2_99:                               @   Parent Loop BB2_97 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r4], #1
	subs	r0, r0, #1
	strb	r7, [r2, r1]
	add	r1, r6, r1, lsl #1
	strh	r5, [r1]
	add	r5, r5, #1
	bne	.Lq28BB2_99
	b	.Lq28BB2_96
.Lq28BB2_100:
	movw	r10, :lower16:(AC_C_BITS-(.Lq28PC2_7+8))
	ldr	r2, [sp, #344]
	movt	r10, :upper16:(AC_C_BITS-(.Lq28PC2_7+8))
	movw	r12, :lower16:(AC_C_VALS-(.Lq28PC2_8+8))
	movw	r0, #24800
	movt	r12, :upper16:(AC_C_VALS-(.Lq28PC2_8+8))
	add	r0, r2, r0
	movw	r1, #23520
	add	r2, r2, r1
.Lq28PC2_7:
	add	r10, pc, r10
.Lq28PC2_8:
	add	r12, pc, r12
	mov	lr, #0
	mov	r4, #1
	mov	r5, #0
	b	.Lq28BB2_102
.Lq28BB2_101:                              @   in Loop: Header=BB2_102 Depth=1
	add	r4, r4, #1
	lsl	r5, r5, #1
	cmp	r4, #17
	beq	.Lq28BB2_105
.Lq28BB2_102:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_104 Depth 2
	ldrb	r7, [r10, r4]
	cmp	r7, #0
	beq	.Lq28BB2_101
@ %bb.103:                              @   in Loop: Header=BB2_102 Depth=1
	add	r6, r12, lr
	add	lr, lr, r7
.Lq28BB2_104:                              @   Parent Loop BB2_102 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r1, [r6], #1
	subs	r7, r7, #1
	strb	r4, [r0, r1]
	add	r1, r2, r1, lsl #1
	strh	r5, [r1]
	add	r5, r5, #1
	bne	.Lq28BB2_104
	b	.Lq28BB2_101
.Lq28BB2_105:
	ldr	r1, [sp, #212]                  @ 4-byte Reload
	mov	r0, #0
	strb	r0, [sp, #304]
	str	r0, [sp, #300]
	str	r0, [r1, #4]
	str	r0, [r1, #8]
	str	r0, [r1]
	str	r0, [sp, #296]
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	ldr	r1, [sp, #216]                  @ 4-byte Reload
	str	r0, [sp, #288]
	add	r2, r0, r1
	cmp	r1, #0
	str	r2, [sp, #292]
	beq	.Lq28BB2_107
@ %bb.106:
	ldr	r0, [sp, #252]                  @ 4-byte Reload
	mov	r1, #255
	strb	r1, [r0], #1
	str	r0, [sp, #288]
	b	.Lq28BB2_108
.Lq28BB2_107:
	mov	r0, #1
	strb	r0, [sp, #304]
	ldr	r0, [sp, #252]                  @ 4-byte Reload
.Lq28BB2_108:
	cmp	r0, r2
	bhs	.Lq28BB2_110
@ %bb.109:
	mov	r1, #216
	strb	r1, [r0], #1
	str	r0, [sp, #288]
	b	.Lq28BB2_111
.Lq28BB2_110:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_111:
	cmp	r0, r2
	bhs	.Lq28BB2_113
@ %bb.112:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_114
.Lq28BB2_113:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_114:
	cmp	r0, r2
	bhs	.Lq28BB2_116
@ %bb.115:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #224
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_117
.Lq28BB2_116:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_117:
	cmp	r0, r2
	bhs	.Lq28BB2_119
@ %bb.118:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_120
.Lq28BB2_119:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_120:
	cmp	r0, r2
	bhs	.Lq28BB2_122
@ %bb.121:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #16
	strb	r1, [r0]
	b	.Lq28BB2_123
.Lq28BB2_122:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_123:
	mov	r0, #0
	b	.Lq28BB2_126
.Lq28BB2_124:                              @   in Loop: Header=BB2_126 Depth=1
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_125:                              @   in Loop: Header=BB2_126 Depth=1
	add	r0, r0, #1
	cmp	r0, #14
	beq	.Lq28BB2_128
.Lq28BB2_126:                              @ =>This Inner Loop Header: Depth=1
	ldr	r2, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r2, r1
	bhs	.Lq28BB2_124
@ %bb.127:                              @   in Loop: Header=BB2_126 Depth=1
	add	r1, r2, #1
	str	r1, [sp, #288]
	movw	r1, :lower16:(write_headers.JFIF-(.Lq28PC2_9+8))
	movt	r1, :upper16:(write_headers.JFIF-(.Lq28PC2_9+8))
.Lq28PC2_9:
	add	r1, pc, r1
	ldrb	r1, [r1, r0]
	strb	r1, [r2]
	b	.Lq28BB2_125
.Lq28BB2_128:
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	cmp	r0, r2
	bhs	.Lq28BB2_130
@ %bb.129:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_131
.Lq28BB2_130:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_131:
	cmp	r0, r2
	bhs	.Lq28BB2_133
@ %bb.132:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #219
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_134
.Lq28BB2_133:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_134:
	cmp	r0, r2
	bhs	.Lq28BB2_136
@ %bb.135:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_137
.Lq28BB2_136:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_137:
	cmp	r0, r2
	bhs	.Lq28BB2_139
@ %bb.138:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #67
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_140
.Lq28BB2_139:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_140:
	cmp	r0, r2
	bhs	.Lq28BB2_142
@ %bb.141:
	mov	r2, #0
	add	r1, r0, #1
	str	r1, [sp, #288]
	strb	r2, [r0]
	b	.Lq28BB2_145
.Lq28BB2_142:
	mov	r0, #1
	mov	r2, #0
	strb	r0, [sp, #304]
	b	.Lq28BB2_145
.Lq28BB2_143:                              @   in Loop: Header=BB2_145 Depth=1
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_144:                              @   in Loop: Header=BB2_145 Depth=1
	add	r2, r2, #1
	cmp	r2, #64
	beq	.Lq28BB2_147
.Lq28BB2_145:                              @ =>This Inner Loop Header: Depth=1
	ldr	r0, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r0, r1
	bhs	.Lq28BB2_143
@ %bb.146:                              @   in Loop: Header=BB2_145 Depth=1
	add	r1, r0, #1
	str	r1, [sp, #288]
	movw	r1, :lower16:(ZZ422-(.Lq28PC2_14+8))
	movt	r1, :upper16:(ZZ422-(.Lq28PC2_14+8))
.Lq28PC2_14:
	add	r1, pc, r1
	ldrb	r1, [r1, r2]
	ldrb	r1, [r8, r1, lsl #1]
	strb	r1, [r0]
	b	.Lq28BB2_144
.Lq28BB2_147:
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	cmp	r0, r2
	bhs	.Lq28BB2_149
@ %bb.148:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_150
.Lq28BB2_149:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_150:
	cmp	r0, r2
	bhs	.Lq28BB2_152
@ %bb.151:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #219
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_153
.Lq28BB2_152:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_153:
	cmp	r0, r2
	bhs	.Lq28BB2_155
@ %bb.154:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_156
.Lq28BB2_155:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_156:
	cmp	r0, r2
	bhs	.Lq28BB2_158
@ %bb.157:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #67
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_159
.Lq28BB2_158:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_159:
	cmp	r0, r2
	bhs	.Lq28BB2_161
@ %bb.160:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #1
	strb	r1, [r0]
	b	.Lq28BB2_162
.Lq28BB2_161:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_162:
	movw	r2, :lower16:(ZZ422-(.Lq28PC2_13+8))
	mov	r0, #0
	movt	r2, :upper16:(ZZ422-(.Lq28PC2_13+8))
	ldr	r5, [sp, #228]                  @ 4-byte Reload
.Lq28PC2_13:
	add	r2, pc, r2
	mov	r6, #1
	b	.Lq28BB2_165
.Lq28BB2_163:                              @   in Loop: Header=BB2_165 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	ldrb	r1, [r2, r0]
	ldrb	r1, [r5, r1, lsl #1]
	strb	r1, [r7]
.Lq28BB2_164:                              @   in Loop: Header=BB2_165 Depth=1
	add	r0, r0, #1
	cmp	r0, #64
	beq	.Lq28BB2_167
.Lq28BB2_165:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	blo	.Lq28BB2_163
@ %bb.166:                              @   in Loop: Header=BB2_165 Depth=1
	strb	r6, [sp, #304]
	b	.Lq28BB2_164
.Lq28BB2_167:
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	cmp	r2, r0
	bhs	.Lq28BB2_169
@ %bb.168:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #255
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_170
.Lq28BB2_169:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_170:
	cmp	r2, r0
	bhs	.Lq28BB2_172
@ %bb.171:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #192
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_173
.Lq28BB2_172:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_173:
	cmp	r2, r0
	bhs	.Lq28BB2_175
@ %bb.174:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_176
.Lq28BB2_175:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_176:
	cmp	r2, r0
	bhs	.Lq28BB2_178
@ %bb.177:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #17
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_179
.Lq28BB2_178:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_179:
	cmp	r2, r0
	bhs	.Lq28BB2_181
@ %bb.180:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #8
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_182
.Lq28BB2_181:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_182:
	cmp	r2, r0
	bhs	.Lq28BB2_184
@ %bb.183:
	add	r0, r2, #1
	str	r0, [sp, #288]
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	lsr	r0, r0, #8
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_185
.Lq28BB2_184:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_185:
	cmp	r2, r0
	bhs	.Lq28BB2_187
@ %bb.186:
	add	r0, r2, #1
	str	r0, [sp, #288]
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_188
.Lq28BB2_187:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_188:
	cmp	r2, r0
	bhs	.Lq28BB2_190
@ %bb.189:
	add	r0, r2, #1
	str	r0, [sp, #288]
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	lsr	r0, r0, #8
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_191
.Lq28BB2_190:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_191:
	cmp	r2, r0
	bhs	.Lq28BB2_193
@ %bb.192:
	add	r0, r2, #1
	str	r0, [sp, #288]
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_194
.Lq28BB2_193:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_194:
	cmp	r2, r0
	bhs	.Lq28BB2_196
@ %bb.195:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #3
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_197
.Lq28BB2_196:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_197:
	cmp	r2, r0
	bhs	.Lq28BB2_199
@ %bb.198:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #1
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_200
.Lq28BB2_199:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_200:
	cmp	r2, r0
	bhs	.Lq28BB2_202
@ %bb.201:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #33
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_203
.Lq28BB2_202:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_203:
	cmp	r2, r0
	bhs	.Lq28BB2_205
@ %bb.204:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_206
.Lq28BB2_205:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_206:
	cmp	r2, r0
	bhs	.Lq28BB2_208
@ %bb.207:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #2
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_209
.Lq28BB2_208:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_209:
	cmp	r2, r0
	bhs	.Lq28BB2_211
@ %bb.210:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #17
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_212
.Lq28BB2_211:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_212:
	cmp	r2, r0
	bhs	.Lq28BB2_214
@ %bb.213:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #1
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_215
.Lq28BB2_214:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_215:
	cmp	r2, r0
	bhs	.Lq28BB2_217
@ %bb.216:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #3
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_218
.Lq28BB2_217:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_218:
	cmp	r2, r0
	bhs	.Lq28BB2_220
@ %bb.219:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #17
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_221
.Lq28BB2_220:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_221:
	cmp	r2, r0
	bhs	.Lq28BB2_223
@ %bb.222:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #1
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_224
.Lq28BB2_223:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_224:
	cmp	r2, r0
	bhs	.Lq28BB2_226
@ %bb.225:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #255
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_227
.Lq28BB2_226:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_227:
	cmp	r2, r0
	bhs	.Lq28BB2_229
@ %bb.228:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #196
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_230
.Lq28BB2_229:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_230:
	cmp	r2, r0
	bhs	.Lq28BB2_232
@ %bb.231:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_233
.Lq28BB2_232:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_233:
	cmp	r2, r0
	bhs	.Lq28BB2_235
@ %bb.234:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #31
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_236
.Lq28BB2_235:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_236:
	cmp	r2, r0
	bhs	.Lq28BB2_238
@ %bb.237:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	b	.Lq28BB2_239
.Lq28BB2_238:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_239:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_242
.Lq28BB2_240:                              @   in Loop: Header=BB2_242 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_241:                              @   in Loop: Header=BB2_242 Depth=1
	add	r0, r0, #1
	cmp	r0, #16
	beq	.Lq28BB2_244
.Lq28BB2_242:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_240
@ %bb.243:                              @   in Loop: Header=BB2_242 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	add	r1, r9, r0
	ldrb	r1, [r1, #1]
	strb	r1, [r7]
	b	.Lq28BB2_241
.Lq28BB2_244:
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	cmp	r2, r0
	bhs	.Lq28BB2_246
@ %bb.245:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_247
.Lq28BB2_246:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_247:
	cmp	r2, r0
	bhs	.Lq28BB2_249
@ %bb.248:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #1
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_250
.Lq28BB2_249:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_250:
	cmp	r2, r0
	bhs	.Lq28BB2_252
@ %bb.251:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #2
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_253
.Lq28BB2_252:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_253:
	cmp	r2, r0
	bhs	.Lq28BB2_255
@ %bb.254:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #3
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_256
.Lq28BB2_255:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_256:
	cmp	r2, r0
	bhs	.Lq28BB2_258
@ %bb.257:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #4
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_259
.Lq28BB2_258:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_259:
	cmp	r2, r0
	bhs	.Lq28BB2_261
@ %bb.260:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #5
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_262
.Lq28BB2_261:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_262:
	cmp	r2, r0
	bhs	.Lq28BB2_264
@ %bb.263:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #6
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_265
.Lq28BB2_264:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_265:
	cmp	r2, r0
	bhs	.Lq28BB2_267
@ %bb.266:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #7
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_268
.Lq28BB2_267:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_268:
	cmp	r2, r0
	bhs	.Lq28BB2_270
@ %bb.269:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #8
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_271
.Lq28BB2_270:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_271:
	cmp	r2, r0
	bhs	.Lq28BB2_273
@ %bb.272:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #9
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_274
.Lq28BB2_273:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_274:
	cmp	r2, r0
	bhs	.Lq28BB2_276
@ %bb.275:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #10
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_277
.Lq28BB2_276:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_277:
	cmp	r2, r0
	bhs	.Lq28BB2_279
@ %bb.278:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #11
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_280
.Lq28BB2_279:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_280:
	cmp	r2, r0
	bhs	.Lq28BB2_282
@ %bb.281:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #255
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_283
.Lq28BB2_282:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_283:
	cmp	r2, r0
	bhs	.Lq28BB2_285
@ %bb.284:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #196
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_286
.Lq28BB2_285:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_286:
	cmp	r2, r0
	bhs	.Lq28BB2_288
@ %bb.287:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_289
.Lq28BB2_288:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_289:
	cmp	r2, r0
	bhs	.Lq28BB2_291
@ %bb.290:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #181
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_292
.Lq28BB2_291:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_292:
	cmp	r2, r0
	bhs	.Lq28BB2_294
@ %bb.293:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #16
	strb	r0, [r2]
	b	.Lq28BB2_295
.Lq28BB2_294:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_295:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_298
.Lq28BB2_296:                              @   in Loop: Header=BB2_298 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_297:                              @   in Loop: Header=BB2_298 Depth=1
	add	r0, r0, #1
	cmp	r0, #16
	beq	.Lq28BB2_300
.Lq28BB2_298:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_296
@ %bb.299:                              @   in Loop: Header=BB2_298 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	movw	r1, :lower16:(AC_L_BITS-(.Lq28PC2_10+8))
	movt	r1, :upper16:(AC_L_BITS-(.Lq28PC2_10+8))
.Lq28PC2_10:
	add	r1, pc, r1
	add	r1, r1, r0
	ldrb	r1, [r1, #1]
	strb	r1, [r7]
	b	.Lq28BB2_297
.Lq28BB2_300:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_303
.Lq28BB2_301:                              @   in Loop: Header=BB2_303 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_302:                              @   in Loop: Header=BB2_303 Depth=1
	add	r0, r0, #1
	cmp	r0, #162
	beq	.Lq28BB2_305
.Lq28BB2_303:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_301
@ %bb.304:                              @   in Loop: Header=BB2_303 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	movw	r1, :lower16:(AC_L_VALS-(.Lq28PC2_11+8))
	movt	r1, :upper16:(AC_L_VALS-(.Lq28PC2_11+8))
.Lq28PC2_11:
	add	r1, pc, r1
	ldrb	r1, [r1, r0]
	strb	r1, [r7]
	b	.Lq28BB2_302
.Lq28BB2_305:
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	cmp	r0, r2
	bhs	.Lq28BB2_307
@ %bb.306:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_308
.Lq28BB2_307:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_308:
	cmp	r0, r2
	bhs	.Lq28BB2_310
@ %bb.309:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #196
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_311
.Lq28BB2_310:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_311:
	cmp	r0, r2
	bhs	.Lq28BB2_313
@ %bb.312:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_314
.Lq28BB2_313:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_314:
	cmp	r0, r2
	bhs	.Lq28BB2_316
@ %bb.315:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #31
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_317
.Lq28BB2_316:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_317:
	cmp	r0, r2
	bhs	.Lq28BB2_319
@ %bb.318:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #1
	strb	r1, [r0]
	b	.Lq28BB2_320
.Lq28BB2_319:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_320:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_323
.Lq28BB2_321:                              @   in Loop: Header=BB2_323 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_322:                              @   in Loop: Header=BB2_323 Depth=1
	add	r0, r0, #1
	cmp	r0, #16
	beq	.Lq28BB2_325
.Lq28BB2_323:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_321
@ %bb.324:                              @   in Loop: Header=BB2_323 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	movw	r1, :lower16:(DC_C_BITS-(.Lq28PC2_12+8))
	movt	r1, :upper16:(DC_C_BITS-(.Lq28PC2_12+8))
.Lq28PC2_12:
	add	r1, pc, r1
	add	r1, r1, r0
	ldrb	r1, [r1, #1]
	strb	r1, [r7]
	b	.Lq28BB2_322
.Lq28BB2_325:
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	cmp	r2, r0
	bhs	.Lq28BB2_327
@ %bb.326:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_328
.Lq28BB2_327:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_328:
	cmp	r2, r0
	bhs	.Lq28BB2_330
@ %bb.329:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #1
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_331
.Lq28BB2_330:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_331:
	cmp	r2, r0
	bhs	.Lq28BB2_333
@ %bb.332:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #2
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_334
.Lq28BB2_333:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_334:
	cmp	r2, r0
	bhs	.Lq28BB2_336
@ %bb.335:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #3
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_337
.Lq28BB2_336:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_337:
	cmp	r2, r0
	bhs	.Lq28BB2_339
@ %bb.338:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #4
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_340
.Lq28BB2_339:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_340:
	cmp	r2, r0
	bhs	.Lq28BB2_342
@ %bb.341:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #5
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_343
.Lq28BB2_342:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_343:
	cmp	r2, r0
	bhs	.Lq28BB2_345
@ %bb.344:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #6
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_346
.Lq28BB2_345:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_346:
	cmp	r2, r0
	bhs	.Lq28BB2_348
@ %bb.347:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #7
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_349
.Lq28BB2_348:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_349:
	cmp	r2, r0
	bhs	.Lq28BB2_351
@ %bb.350:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #8
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_352
.Lq28BB2_351:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_352:
	cmp	r2, r0
	bhs	.Lq28BB2_354
@ %bb.353:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #9
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_355
.Lq28BB2_354:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_355:
	cmp	r2, r0
	bhs	.Lq28BB2_357
@ %bb.356:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #10
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_358
.Lq28BB2_357:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_358:
	cmp	r2, r0
	bhs	.Lq28BB2_360
@ %bb.359:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #11
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_361
.Lq28BB2_360:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_361:
	cmp	r2, r0
	bhs	.Lq28BB2_363
@ %bb.362:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #255
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_364
.Lq28BB2_363:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_364:
	cmp	r2, r0
	bhs	.Lq28BB2_366
@ %bb.365:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #196
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_367
.Lq28BB2_366:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_367:
	cmp	r2, r0
	bhs	.Lq28BB2_369
@ %bb.368:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #0
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_370
.Lq28BB2_369:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_370:
	cmp	r2, r0
	bhs	.Lq28BB2_372
@ %bb.371:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #181
	strb	r0, [r2]
	ldr	r2, [sp, #288]
	ldr	r0, [sp, #292]
	b	.Lq28BB2_373
.Lq28BB2_372:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_373:
	cmp	r2, r0
	bhs	.Lq28BB2_375
@ %bb.374:
	add	r0, r2, #1
	str	r0, [sp, #288]
	mov	r0, #17
	strb	r0, [r2]
	b	.Lq28BB2_376
.Lq28BB2_375:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_376:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_379
.Lq28BB2_377:                              @   in Loop: Header=BB2_379 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_378:                              @   in Loop: Header=BB2_379 Depth=1
	add	r0, r0, #1
	cmp	r0, #16
	beq	.Lq28BB2_381
.Lq28BB2_379:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_377
@ %bb.380:                              @   in Loop: Header=BB2_379 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	add	r1, r10, r0
	ldrb	r1, [r1, #1]
	strb	r1, [r7]
	b	.Lq28BB2_378
.Lq28BB2_381:
	mov	r0, #0
	mov	r2, #1
	b	.Lq28BB2_384
.Lq28BB2_382:                              @   in Loop: Header=BB2_384 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_383:                              @   in Loop: Header=BB2_384 Depth=1
	add	r0, r0, #1
	cmp	r0, #162
	beq	.Lq28BB2_386
.Lq28BB2_384:                              @ =>This Inner Loop Header: Depth=1
	ldr	r7, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r7, r1
	bhs	.Lq28BB2_382
@ %bb.385:                              @   in Loop: Header=BB2_384 Depth=1
	add	r1, r7, #1
	str	r1, [sp, #288]
	ldrb	r1, [r12, r0]
	strb	r1, [r7]
	b	.Lq28BB2_383
.Lq28BB2_386:
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	cmp	r0, r2
	bhs	.Lq28BB2_388
@ %bb.387:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_389
.Lq28BB2_388:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_389:
	cmp	r0, r2
	bhs	.Lq28BB2_391
@ %bb.390:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #218
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_392
.Lq28BB2_391:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_392:
	cmp	r0, r2
	bhs	.Lq28BB2_394
@ %bb.393:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_395
.Lq28BB2_394:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_395:
	cmp	r0, r2
	bhs	.Lq28BB2_397
@ %bb.396:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #12
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_398
.Lq28BB2_397:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_398:
	cmp	r0, r2
	bhs	.Lq28BB2_400
@ %bb.399:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #3
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_401
.Lq28BB2_400:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_401:
	cmp	r0, r2
	bhs	.Lq28BB2_403
@ %bb.402:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #1
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_404
.Lq28BB2_403:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_404:
	cmp	r0, r2
	bhs	.Lq28BB2_406
@ %bb.405:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_407
.Lq28BB2_406:
	strb	r1, [sp, #304]
.Lq28BB2_407:
	cmp	r0, r2
	bhs	.Lq28BB2_409
@ %bb.408:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #2
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_410
.Lq28BB2_409:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_410:
	cmp	r0, r2
	bhs	.Lq28BB2_412
@ %bb.411:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #17
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_413
.Lq28BB2_412:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_413:
	cmp	r0, r2
	bhs	.Lq28BB2_415
@ %bb.414:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #3
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_416
.Lq28BB2_415:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_416:
	cmp	r0, r2
	bhs	.Lq28BB2_418
@ %bb.417:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #17
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_419
.Lq28BB2_418:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_419:
	cmp	r0, r2
	bhs	.Lq28BB2_421
@ %bb.420:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_422
.Lq28BB2_421:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_422:
	cmp	r0, r2
	bhs	.Lq28BB2_424
@ %bb.423:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #63
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r2, [sp, #292]
	b	.Lq28BB2_425
.Lq28BB2_424:
	mov	r1, #1
	strb	r1, [sp, #304]
.Lq28BB2_425:
	cmp	r0, r2
	bhs	.Lq28BB2_427
@ %bb.426:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #0
	strb	r1, [r0]
	b	.Lq28BB2_428
.Lq28BB2_427:
	mov	r0, #1
	strb	r0, [sp, #304]
.Lq28BB2_428:
	mov	r0, #0
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	strb	r0, [sp, #284]
	str	r0, [sp, #280]
	str	r0, [sp, #276]
	ldr	r0, [sp, #264]                  @ 4-byte Reload
	add	r0, r1, r0
	str	r0, [sp, #272]
	add	r0, r1, r3
	str	r0, [sp, #268]
	ldr	r1, [sp, #72]                   @ 4-byte Reload
	ldr	r0, [r11, #54]
	sub	r2, r1, #1
	add	r1, r2, r0, lsl #3
	cmp	r1, r2
	bhs	.Lq28BB2_444
.Lq28BB2_429:
	ldr	r6, [sp, #300]
	cmp	r6, #0
	beq	.Lq28BB2_442
@ %bb.430:
	rsb	r0, r6, #8
	cmp	r0, #1
	blt	.Lq28BB2_442
@ %bb.431:
	ldr	r7, [sp, #296]
	rsb	r0, r6, #9
	mov	r1, #127
	mov	r2, #1
	mov	r3, #0
	b	.Lq28BB2_435
.Lq28BB2_432:                              @   in Loop: Header=BB2_435 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_433:                              @   in Loop: Header=BB2_435 Depth=1
	mov	r6, #0
	mov	r7, #0
	str	r6, [sp, #296]
.Lq28BB2_434:                              @   in Loop: Header=BB2_435 Depth=1
	sub	r0, r0, #1
	cmp	r0, #1
	bls	.Lq28BB2_442
.Lq28BB2_435:                              @ =>This Inner Loop Header: Depth=1
	sub	r5, r0, #2
	add	r6, r6, #1
	cmp	r6, #8
	and	r5, r2, r1, lsr r5
	orr	r7, r5, r7, lsl #1
	str	r7, [sp, #296]
	bne	.Lq28BB2_434
@ %bb.436:                              @   in Loop: Header=BB2_435 Depth=1
	ldr	r6, [sp, #288]
	ldr	r5, [sp, #292]
	cmp	r6, r5
	bhs	.Lq28BB2_438
@ %bb.437:                              @   in Loop: Header=BB2_435 Depth=1
	add	r5, r6, #1
	str	r5, [sp, #288]
	strb	r7, [r6]
	ldr	r7, [sp, #296]
	b	.Lq28BB2_439
.Lq28BB2_438:                              @   in Loop: Header=BB2_435 Depth=1
	strb	r2, [sp, #304]
.Lq28BB2_439:                              @   in Loop: Header=BB2_435 Depth=1
	cmp	r7, #255
	bne	.Lq28BB2_433
@ %bb.440:                              @   in Loop: Header=BB2_435 Depth=1
	ldr	r7, [sp, #288]
	ldr	r6, [sp, #292]
	cmp	r7, r6
	bhs	.Lq28BB2_432
@ %bb.441:                              @   in Loop: Header=BB2_435 Depth=1
	add	r6, r7, #1
	str	r6, [sp, #288]
	strb	r3, [r7]
	b	.Lq28BB2_433
.Lq28BB2_442:
	ldr	r0, [sp, #288]
	ldr	r1, [sp, #292]
	cmp	r0, r1
	bhs	.Lq28BB2_502
@ %bb.443:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #255
	strb	r1, [r0]
	ldr	r0, [sp, #288]
	ldr	r1, [sp, #292]
	b	.Lq28BB2_503
.Lq28BB2_444:
	lsl	r0, r0, #3
	ldr	r3, [sp, #344]
	str	r0, [sp, #104]                  @ 4-byte Spill
	udiv	r0, r1, r0
	ldr	r1, [sp, #140]                  @ 4-byte Reload
	movw	r2, #25324
	str	r0, [sp, #28]                   @ 4-byte Spill
	add	r2, r3, r2
	add	r0, r1, #7
	str	r0, [sp, #56]                   @ 4-byte Spill
	str	r2, [sp, #216]                  @ 4-byte Spill
	lsr	r0, r0, #3
	str	r0, [sp, #32]                   @ 4-byte Spill
	movw	r0, #9488
	add	r0, r3, r0
	str	r0, [sp, #20]                   @ 4-byte Spill
	movw	r0, #15248
	add	r0, r3, r0
	str	r0, [sp, #16]                   @ 4-byte Spill
	movw	r0, #4448
	add	r0, r3, r0
	str	r0, [sp, #52]                   @ 4-byte Spill
	movw	r0, #10208
	add	r0, r3, r0
	str	r0, [sp, #48]                   @ 4-byte Spill
	movw	r0, #15968
	add	r0, r3, r0
	str	r0, [sp, #44]                   @ 4-byte Spill
	movw	r0, #4451
	add	r0, r3, r0
	str	r0, [sp, #24]                   @ 4-byte Spill
	movw	r0, #4156
	add	r0, r3, r0
	str	r0, [sp, #36]                   @ 4-byte Spill
	movw	r0, #4144
	add	r0, r3, r0
	str	r0, [sp, #40]                   @ 4-byte Spill
	movw	r0, #25331
	add	r0, r3, r0
	str	r0, [sp, #116]                  @ 4-byte Spill
	movw	r0, #25330
	add	r0, r3, r0
	str	r0, [sp, #100]                  @ 4-byte Spill
	movw	r0, #25329
	add	r0, r3, r0
	str	r0, [sp, #96]                   @ 4-byte Spill
	movw	r0, #25328
	add	r0, r3, r0
	str	r0, [sp, #92]                   @ 4-byte Spill
	movw	r0, #25327
	add	r0, r3, r0
	str	r0, [sp, #88]                   @ 4-byte Spill
	movw	r0, #25326
	add	r0, r3, r0
	str	r0, [sp, #84]                   @ 4-byte Spill
	movw	r0, #25325
	add	r0, r3, r0
	str	r0, [sp, #80]                   @ 4-byte Spill
	rsb	r0, r1, #0
	str	r0, [sp, #120]                  @ 4-byte Spill
	sub	r0, r1, #1
	str	r0, [sp, #136]                  @ 4-byte Spill
	ldr	r0, [r11, #58]
	str	r0, [sp, #64]                   @ 4-byte Spill
	add	r0, r1, #15
	str	r0, [sp, #76]                   @ 4-byte Spill
	lsr	r0, r0, #4
	str	r0, [sp, #124]                  @ 4-byte Spill
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	str	r0, [sp, #68]                   @ 4-byte Spill
	mov	r0, #0
	str	r0, [sp, #60]                   @ 4-byte Spill
.Lq28BB2_445:                              @ =>This Loop Header: Depth=1
                                        @     Child Loop BB2_454 Depth 2
                                        @       Child Loop BB2_477 Depth 3
                                        @       Child Loop BB2_482 Depth 3
                                        @       Child Loop BB2_460 Depth 3
                                        @         Child Loop BB2_463 Depth 4
                                        @       Child Loop BB2_468 Depth 3
                                        @       Child Loop BB2_473 Depth 3
                                        @     Child Loop BB2_449 Depth 2
                                        @       Child Loop BB2_451 Depth 3
                                        @     Child Loop BB2_487 Depth 2
                                        @       Child Loop BB2_489 Depth 3
                                        @         Child Loop BB2_490 Depth 4
                                        @         Child Loop BB2_492 Depth 4
                                        @         Child Loop BB2_494 Depth 4
                                        @         Child Loop BB2_496 Depth 4
	ldr	r10, [sp, #104]                 @ 4-byte Reload
	ldr	r1, [sp, #68]                   @ 4-byte Reload
	ldr	r0, [sp, #56]                   @ 4-byte Reload
	cmp	r1, r10
	movlo	r10, r1
	cmp	r0, #8
	bhs	.Lq28BB2_452
.Lq28BB2_446:                              @   in Loop: Header=BB2_445 Depth=1
	ldr	r1, [sp, #104]                  @ 4-byte Reload
	ldr	r2, [sp, #60]                   @ 4-byte Reload
	ldr	r0, [sp, #72]                   @ 4-byte Reload
	mls	r12, r2, r1, r0
	cmp	r12, r1
	movhs	r12, r1
	add	r1, r12, #7
	bic	r0, r1, #7
	str	r0, [sp, #108]                  @ 4-byte Spill
	cmp	r12, r0
	bhs	.Lq28BB2_484
@ %bb.447:                              @   in Loop: Header=BB2_445 Depth=1
	ldr	r0, [sp, #344]
	mov	r5, #720
	mla	r1, r10, r5, r0
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	mla	r2, r10, r5, r0
	ldr	r0, [sp, #16]                   @ 4-byte Reload
	mla	r3, r10, r5, r0
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	mla	r7, r10, r5, r0
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	mla	r6, r10, r5, r0
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	mla	r5, r10, r5, r0
	b	.Lq28BB2_449
.Lq28BB2_448:                              @   in Loop: Header=BB2_449 Depth=2
	add	r7, r7, #720
	add	r6, r6, #720
	add	r5, r5, #720
	add	r12, r12, #1
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	cmp	r12, r0
	bhs	.Lq28BB2_485
.Lq28BB2_449:                              @   Parent Loop BB2_445 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_451 Depth 3
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.Lq28BB2_448
@ %bb.450:                              @   in Loop: Header=BB2_449 Depth=2
	mov	r4, #0
.Lq28BB2_451:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_449 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	sub	r0, r1, r4
	ldrb	r0, [r0, #3728]
	strb	r0, [r7, -r4]
	ldrb	r0, [r2, -r4]
	strb	r0, [r6, -r4]
	ldrb	r0, [r3, -r4]
	strb	r0, [r5, -r4]
	sub	r4, r4, #1
	ldr	r0, [sp, #120]                  @ 4-byte Reload
	cmp	r0, r4
	bne	.Lq28BB2_451
	b	.Lq28BB2_448
.Lq28BB2_452:                              @   in Loop: Header=BB2_445 Depth=1
	ldr	r8, [sp, #24]                   @ 4-byte Reload
	movw	r0, #10211
	mov	r5, #0
	str	r0, [sp, #264]                  @ 4-byte Spill
	ldr	r0, [sp, #220]                  @ 4-byte Reload
	str	r0, [sp, #260]                  @ 4-byte Spill
	b	.Lq28BB2_454
.Lq28BB2_453:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r0, [sp, #260]                  @ 4-byte Reload
	add	r8, r8, #8
	add	r5, r5, #1
	add	r0, r0, #8
	str	r0, [sp, #260]                  @ 4-byte Spill
	ldr	r0, [sp, #264]                  @ 4-byte Reload
	add	r0, r0, #8
	str	r0, [sp, #264]                  @ 4-byte Spill
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	cmp	r5, r0
	beq	.Lq28BB2_446
.Lq28BB2_454:                              @   Parent Loop BB2_445 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_477 Depth 3
                                        @       Child Loop BB2_482 Depth 3
                                        @       Child Loop BB2_460 Depth 3
                                        @         Child Loop BB2_463 Depth 4
                                        @       Child Loop BB2_468 Depth 3
                                        @       Child Loop BB2_473 Depth 3
	ldr	r0, [r11, #58]
	cmp	r0, #0
	beq	.Lq28BB2_457
@ %bb.455:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r1, [sp, #64]                   @ 4-byte Reload
	cmp	r1, #0
	beq	.Lq28BB2_475
.Lq28BB2_456:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r0, [sp, #64]                   @ 4-byte Reload
	sub	r0, r0, #1
	str	r0, [sp, #64]                   @ 4-byte Spill
.Lq28BB2_457:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r0, [r11, #54]
	cmp	r0, #0
	beq	.Lq28BB2_465
@ %bb.458:                              @   in Loop: Header=BB2_454 Depth=2
	mov	r9, #0
	mov	r4, r8
	mov	r6, #0
	b	.Lq28BB2_460
.Lq28BB2_459:                              @   in Loop: Header=BB2_460 Depth=3
	add	r4, r4, #5760
	add	r6, r6, #1
	ldr	r0, [r11, #54]
	cmp	r6, r0
	bhs	.Lq28BB2_465
.Lq28BB2_460:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB2_463 Depth 4
	ldr	r0, [sp, #344]
	add	r1, sp, #268
	ldr	r2, [sp, #244]                  @ 4-byte Reload
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	bl	decode_block
	cmp	r0, #0
	beq	.Lq28BB2_501
@ %bb.461:                              @   in Loop: Header=BB2_460 Depth=3
	mov	r0, #0
	mov	r1, r4
	b	.Lq28BB2_463
.Lq28BB2_462:                              @   in Loop: Header=BB2_463 Depth=4
	add	r0, r0, #8
	add	r1, r1, #720
	cmp	r0, #64
	beq	.Lq28BB2_459
.Lq28BB2_463:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @       Parent Loop BB2_460 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	cmp	r5, #90
	bhs	.Lq28BB2_462
@ %bb.464:                              @   in Loop: Header=BB2_463 Depth=4
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	add	r2, r7, r0
	ldrb	r3, [r2, #-7]
	strb	r3, [r1, #-3]
	ldrb	r3, [r2, #-6]
	strb	r3, [r1, #-2]
	ldrb	r3, [r2, #-5]
	strb	r3, [r1, #-1]
	ldrb	r3, [r2, #-4]
	strb	r3, [r1]
	ldrb	r3, [r2, #-3]
	strb	r3, [r1, #1]
	ldrb	r3, [r2, #-2]
	strb	r3, [r1, #2]
	ldrb	r2, [r2, #-1]
	strb	r2, [r1, #3]
	ldrb	r2, [r7, r0]
	strb	r2, [r1, #4]
	b	.Lq28BB2_462
.Lq28BB2_465:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r0, [sp, #344]
	add	r1, sp, #268
	ldr	r2, [sp, #40]                   @ 4-byte Reload
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	bl	decode_block
	cmp	r0, #0
	beq	.Lq28BB2_500
@ %bb.466:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r1, [sp, #264]                  @ 4-byte Reload
	mov	r0, #0
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	b	.Lq28BB2_468
.Lq28BB2_467:                              @   in Loop: Header=BB2_468 Depth=3
	add	r1, r1, #720
	add	r0, r0, #8
	subs	r2, r2, #1
	beq	.Lq28BB2_470
.Lq28BB2_468:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	cmp	r5, #89
	bhi	.Lq28BB2_467
@ %bb.469:                              @   in Loop: Header=BB2_468 Depth=3
	ldr	r7, [sp, #104]                  @ 4-byte Reload
	ldr	r6, [sp, #216]                  @ 4-byte Reload
	ldr	r4, [sp, #344]
	udiv	r7, r0, r7
	add	r3, r4, r1
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #-3]
	ldr	r6, [sp, #80]                   @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #-2]
	ldr	r6, [sp, #84]                   @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #-1]
	ldr	r6, [sp, #88]                   @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r4, r1]
	ldr	r6, [sp, #92]                   @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #1]
	ldr	r6, [sp, #96]                   @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #2]
	ldr	r6, [sp, #100]                  @ 4-byte Reload
	ldrb	r6, [r6, r7, lsl #3]
	strb	r6, [r3, #3]
	ldr	r6, [sp, #116]                  @ 4-byte Reload
	ldrb	r7, [r6, r7, lsl #3]
	strb	r7, [r3, #4]
	b	.Lq28BB2_467
.Lq28BB2_470:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r0, [sp, #344]
	add	r1, sp, #268
	ldr	r2, [sp, #36]                   @ 4-byte Reload
	ldr	r3, [sp, #216]                  @ 4-byte Reload
	bl	decode_block
	cmp	r0, #0
	beq	.Lq28BB2_500
@ %bb.471:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r1, [sp, #260]                  @ 4-byte Reload
	mov	r0, #0
	ldr	r2, [sp, #104]                  @ 4-byte Reload
	b	.Lq28BB2_473
.Lq28BB2_472:                              @   in Loop: Header=BB2_473 Depth=3
	add	r1, r1, #720
	add	r0, r0, #8
	subs	r2, r2, #1
	beq	.Lq28BB2_453
.Lq28BB2_473:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	cmp	r5, #89
	bhi	.Lq28BB2_472
@ %bb.474:                              @   in Loop: Header=BB2_473 Depth=3
	ldr	r3, [sp, #104]                  @ 4-byte Reload
	ldr	r7, [sp, #216]                  @ 4-byte Reload
	udiv	r3, r0, r3
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #-3]
	ldr	r7, [sp, #80]                   @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #-2]
	ldr	r7, [sp, #84]                   @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #-1]
	ldr	r7, [sp, #88]                   @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1]
	ldr	r7, [sp, #92]                   @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #1]
	ldr	r7, [sp, #96]                   @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #2]
	ldr	r7, [sp, #100]                  @ 4-byte Reload
	ldrb	r7, [r7, r3, lsl #3]
	strb	r7, [r1, #3]
	ldr	r7, [sp, #116]                  @ 4-byte Reload
	ldrb	r3, [r7, r3, lsl #3]
	strb	r3, [r1, #4]
	b	.Lq28BB2_472
.Lq28BB2_475:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r1, [sp, #268]
	mov	r9, #0
	ldr	r2, [sp, #272]
	strb	r9, [sp, #284]
	str	r9, [sp, #280]
	str	r9, [sp, #276]
	b	.Lq28BB2_477
.Lq28BB2_476:                              @   in Loop: Header=BB2_477 Depth=3
	str	r1, [sp, #268]
.Lq28BB2_477:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	add	r1, r1, #1
	cmp	r1, r2
	bhs	.Lq28BB2_501
@ %bb.478:                              @   in Loop: Header=BB2_477 Depth=3
	ldrb	r3, [r1, #-1]
	cmp	r3, #255
	bne	.Lq28BB2_476
@ %bb.479:                              @   in Loop: Header=BB2_477 Depth=3
	ldrb	r3, [r1]
	sub	r3, r3, #216
	cmn	r3, #9
	bls	.Lq28BB2_476
@ %bb.480:                              @   in Loop: Header=BB2_454 Depth=2
	add	r1, r1, #1
	str	r1, [sp, #268]
	ldr	r1, [r11, #38]
	cmp	r1, #0
	beq	.Lq28BB2_483
@ %bb.481:                              @   in Loop: Header=BB2_454 Depth=2
	ldr	r2, [sp, #224]                  @ 4-byte Reload
.Lq28BB2_482:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_454 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	mov	r3, #0
	subs	r1, r1, #1
	str	r3, [r2], #12
	bne	.Lq28BB2_482
.Lq28BB2_483:                              @   in Loop: Header=BB2_454 Depth=2
	str	r0, [sp, #64]                   @ 4-byte Spill
	b	.Lq28BB2_456
.Lq28BB2_484:                              @   in Loop: Header=BB2_445 Depth=1
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	cmp	r0, #0
	beq	.Lq28BB2_498
.Lq28BB2_485:                              @   in Loop: Header=BB2_445 Depth=1
	mov	r0, #0
	str	r0, [sp, #112]                  @ 4-byte Spill
	ldr	r0, [sp, #44]                   @ 4-byte Reload
	str	r0, [sp, #132]                  @ 4-byte Spill
	ldr	r0, [sp, #48]                   @ 4-byte Reload
	str	r0, [sp, #128]                  @ 4-byte Spill
	ldr	r0, [sp, #52]                   @ 4-byte Reload
	str	r0, [sp, #144]                  @ 4-byte Spill
	b	.Lq28BB2_487
.Lq28BB2_486:                              @   in Loop: Header=BB2_487 Depth=2
	ldr	r0, [sp, #132]                  @ 4-byte Reload
	ldr	r1, [sp, #112]                  @ 4-byte Reload
	add	r0, r0, #5760
	str	r0, [sp, #132]                  @ 4-byte Spill
	ldr	r0, [sp, #128]                  @ 4-byte Reload
	add	r1, r1, #8
	str	r1, [sp, #112]                  @ 4-byte Spill
	add	r0, r0, #5760
	str	r0, [sp, #128]                  @ 4-byte Spill
	ldr	r0, [sp, #144]                  @ 4-byte Reload
	add	r0, r0, #5760
	str	r0, [sp, #144]                  @ 4-byte Spill
	ldr	r0, [sp, #108]                  @ 4-byte Reload
	cmp	r1, r0
	bhs	.Lq28BB2_498
.Lq28BB2_487:                              @   Parent Loop BB2_445 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB2_489 Depth 3
                                        @         Child Loop BB2_490 Depth 4
                                        @         Child Loop BB2_492 Depth 4
                                        @         Child Loop BB2_494 Depth 4
                                        @         Child Loop BB2_496 Depth 4
	ldr	r0, [sp, #76]                   @ 4-byte Reload
	cmp	r0, #16
	blo	.Lq28BB2_486
@ %bb.488:                              @   in Loop: Header=BB2_487 Depth=2
	mov	r0, #0
	str	r0, [sp, #212]                  @ 4-byte Spill
.Lq28BB2_489:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_487 Depth=2
                                        @ =>    This Loop Header: Depth=3
                                        @         Child Loop BB2_490 Depth 4
                                        @         Child Loop BB2_492 Depth 4
                                        @         Child Loop BB2_494 Depth 4
                                        @         Child Loop BB2_496 Depth 4
	ldr	r10, [sp, #212]                 @ 4-byte Reload
	mov	r0, #6
	ldr	r1, [sp, #136]                  @ 4-byte Reload
	ldr	r3, [sp, #144]                  @ 4-byte Reload
	orr	r2, r0, r10, lsl #4
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	cmp	r2, r0
	movhs	r2, r1
	add	r12, r3, r2
	str	r2, [sp, #204]                  @ 4-byte Spill
	mov	r2, #7
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	add	lr, r3, r2
	str	r2, [sp, #196]                  @ 4-byte Spill
	mov	r2, #5
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	add	r9, r3, r2
	str	r2, [sp, #208]                  @ 4-byte Spill
	mov	r2, #4
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	add	r8, r3, r2
	str	r2, [sp, #200]                  @ 4-byte Spill
	mov	r2, #3
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	add	r6, r3, r2
	str	r2, [sp, #192]                  @ 4-byte Spill
	mov	r2, #2
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	add	r5, r3, r2
	str	r2, [sp, #188]                  @ 4-byte Spill
	mov	r2, #1
	orr	r2, r2, r10, lsl #4
	cmp	r2, r0
	movhs	r2, r1
	cmp	r0, r10, lsl #4
	lslhi	r1, r10, #4
	add	r4, r3, r2
	add	r7, r3, r1
	str	r1, [sp, #180]                  @ 4-byte Spill
	lsl	r10, r10, #4
	movw	r0, #25324
	mov	r1, #0
	str	r2, [sp, #184]                  @ 4-byte Spill
.Lq28BB2_490:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_487 Depth=2
                                        @       Parent Loop BB2_489 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r3, [sp, #344]
	ldrb	r2, [r7, r1]
	strb	r2, [r3, r0]!
	add	r0, r0, #8
	ldrb	r2, [r4, r1]
	strb	r2, [r3, #1]
	ldrb	r2, [r5, r1]
	strb	r2, [r3, #2]
	ldrb	r2, [r6, r1]
	strb	r2, [r3, #3]
	ldrb	r2, [r8, r1]
	strb	r2, [r3, #4]
	ldrb	r2, [r9, r1]
	strb	r2, [r3, #5]
	ldrb	r2, [r12, r1]
	strb	r2, [r3, #6]
	ldrb	r2, [lr, r1]
	add	r1, r1, #720
	cmp	r1, #5760
	strb	r2, [r3, #7]
	bne	.Lq28BB2_490
@ %bb.491:                              @   in Loop: Header=BB2_489 Depth=3
	ldr	r0, [sp, #344]
	add	r1, sp, #288
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	mov	r6, #0
	mov	r3, #0
	str	r6, [sp, #4]
	str	r6, [sp]
	bl	encode_block
	ldr	r0, [sp, #140]                  @ 4-byte Reload
	orr	r3, r10, #14
	ldr	r1, [sp, #136]                  @ 4-byte Reload
	cmp	r3, r0
	ldr	r2, [sp, #144]                  @ 4-byte Reload
	movhs	r3, r1
	add	r12, r2, r3
	str	r3, [sp, #148]                  @ 4-byte Spill
	orr	r3, r10, #15
	cmp	r3, r0
	movhs	r3, r1
	add	lr, r2, r3
	str	r3, [sp, #176]                  @ 4-byte Spill
	orr	r3, r10, #13
	cmp	r3, r0
	movhs	r3, r1
	add	r9, r2, r3
	str	r3, [sp, #172]                  @ 4-byte Spill
	orr	r3, r10, #12
	cmp	r3, r0
	movhs	r3, r1
	add	r8, r2, r3
	str	r3, [sp, #168]                  @ 4-byte Spill
	orr	r3, r10, #11
	cmp	r3, r0
	movhs	r3, r1
	add	r5, r2, r3
	str	r3, [sp, #164]                  @ 4-byte Spill
	orr	r3, r10, #10
	cmp	r3, r0
	movhs	r3, r1
	add	r4, r2, r3
	str	r3, [sp, #160]                  @ 4-byte Spill
	orr	r3, r10, #9
	cmp	r3, r0
	movhs	r3, r1
	add	r7, r2, r3
	str	r3, [sp, #156]                  @ 4-byte Spill
	orr	r3, r10, #8
	cmp	r3, r0
	movhs	r3, r1
	add	r0, r2, r3
	movw	r1, #25324
	str	r3, [sp, #152]                  @ 4-byte Spill
.Lq28BB2_492:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_487 Depth=2
                                        @       Parent Loop BB2_489 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldr	r3, [sp, #344]
	ldrb	r2, [r0, r6]
	strb	r2, [r3, r1]!
	add	r1, r1, #8
	ldrb	r2, [r7, r6]
	strb	r2, [r3, #1]
	ldrb	r2, [r4, r6]
	strb	r2, [r3, #2]
	ldrb	r2, [r5, r6]
	strb	r2, [r3, #3]
	ldrb	r2, [r8, r6]
	strb	r2, [r3, #4]
	ldrb	r2, [r9, r6]
	strb	r2, [r3, #5]
	ldrb	r2, [r12, r6]
	strb	r2, [r3, #6]
	ldrb	r2, [lr, r6]
	add	r6, r6, #720
	cmp	r6, #5760
	strb	r2, [r3, #7]
	bne	.Lq28BB2_492
@ %bb.493:                              @   in Loop: Header=BB2_489 Depth=3
	ldr	r0, [sp, #344]
	add	r1, sp, #288
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	mov	r6, #0
	mov	r3, #0
	str	r6, [sp, #4]
	str	r6, [sp]
	bl	encode_block
	ldr	r2, [sp, #128]                  @ 4-byte Reload
	ldr	r0, [sp, #204]                  @ 4-byte Reload
	ldr	r3, [sp, #192]                  @ 4-byte Reload
	add	r10, r2, r0
	ldr	r0, [sp, #196]                  @ 4-byte Reload
	add	r9, r2, r3
	ldr	r3, [sp, #188]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #264]                  @ 4-byte Spill
	ldr	r0, [sp, #152]                  @ 4-byte Reload
	add	r12, r2, r3
	ldr	r3, [sp, #184]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #260]                  @ 4-byte Spill
	ldr	r0, [sp, #156]                  @ 4-byte Reload
	add	lr, r2, r3
	ldr	r3, [sp, #180]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #256]                  @ 4-byte Spill
	ldr	r0, [sp, #160]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #248]                  @ 4-byte Spill
	ldr	r0, [sp, #164]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #240]                  @ 4-byte Spill
	ldr	r0, [sp, #168]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #236]                  @ 4-byte Spill
	ldr	r0, [sp, #172]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #232]                  @ 4-byte Spill
	ldr	r0, [sp, #148]                  @ 4-byte Reload
	add	r0, r2, r0
	str	r0, [sp, #228]                  @ 4-byte Spill
	ldr	r0, [sp, #176]                  @ 4-byte Reload
	add	r8, r2, r0
	ldr	r0, [sp, #208]                  @ 4-byte Reload
	add	r1, r2, r0
	ldr	r0, [sp, #200]                  @ 4-byte Reload
	add	r0, r2, r0
	add	r2, r2, r3
	movw	r3, #25324
.Lq28BB2_494:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_487 Depth=2
                                        @       Parent Loop BB2_489 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r7, [r2, r6]
	ldrb	r4, [lr, r6]
	add	r4, r4, r7
	ldr	r7, [sp, #344]
	lsr	r4, r4, #1
	strb	r4, [r7, r3]!
	add	r3, r3, #8
	ldrb	r4, [r9, r6]
	ldrb	r5, [r12, r6]
	add	r4, r5, r4
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r7, #1]
	ldrb	r4, [r0, r6]
	ldrb	r5, [r1, r6]
	add	r4, r5, r4
	lsr	r4, r4, #1
	strb	r4, [r7, #2]
	ldr	r4, [sp, #264]                  @ 4-byte Reload
	ldrb	r5, [r10, r6]
	ldrb	r4, [r4, r6]
	add	r4, r5, r4
	ldr	r5, [sp, #256]                  @ 4-byte Reload
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r7, #3]
	ldr	r4, [sp, #260]                  @ 4-byte Reload
	ldrb	r5, [r5, r6]
	ldrb	r4, [r4, r6]
	add	r4, r5, r4
	ldr	r5, [sp, #248]                  @ 4-byte Reload
	lsr	r4, r4, #1
	strb	r4, [r7, #4]
	ldr	r4, [sp, #240]                  @ 4-byte Reload
	ldrb	r5, [r5, r6]
	ldrb	r4, [r4, r6]
	add	r4, r5, r4
	ldr	r5, [sp, #232]                  @ 4-byte Reload
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r7, #5]
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	ldrb	r5, [r5, r6]
	ldrb	r4, [r4, r6]
	add	r4, r5, r4
	ldr	r5, [sp, #228]                  @ 4-byte Reload
	lsr	r4, r4, #1
	strb	r4, [r7, #6]
	ldrb	r4, [r8, r6]
	ldrb	r5, [r5, r6]
	add	r6, r6, #720
	add	r4, r5, r4
	cmp	r6, #5760
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r7, #7]
	bne	.Lq28BB2_494
@ %bb.495:                              @   in Loop: Header=BB2_489 Depth=3
	mov	r0, #1
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	str	r0, [sp, #4]
	add	r1, sp, #288
	str	r0, [sp]
	mov	r3, #1
	ldr	r0, [sp, #344]
	bl	encode_block
	ldr	r0, [sp, #132]                  @ 4-byte Reload
	ldr	r1, [sp, #204]                  @ 4-byte Reload
	add	r10, r0, r1
	ldr	r1, [sp, #196]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #264]                  @ 4-byte Spill
	ldr	r1, [sp, #152]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #260]                  @ 4-byte Spill
	ldr	r1, [sp, #156]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #256]                  @ 4-byte Spill
	ldr	r1, [sp, #160]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #248]                  @ 4-byte Spill
	ldr	r1, [sp, #164]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #240]                  @ 4-byte Spill
	ldr	r1, [sp, #168]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #236]                  @ 4-byte Spill
	ldr	r1, [sp, #172]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #232]                  @ 4-byte Spill
	ldr	r1, [sp, #148]                  @ 4-byte Reload
	add	r1, r0, r1
	str	r1, [sp, #228]                  @ 4-byte Spill
	ldr	r1, [sp, #176]                  @ 4-byte Reload
	add	r8, r0, r1
	ldr	r1, [sp, #208]                  @ 4-byte Reload
	add	r2, r0, r1
	ldr	r1, [sp, #200]                  @ 4-byte Reload
	add	r3, r0, r1
	ldr	r1, [sp, #192]                  @ 4-byte Reload
	add	r7, r0, r1
	ldr	r1, [sp, #188]                  @ 4-byte Reload
	add	r6, r0, r1
	ldr	r1, [sp, #184]                  @ 4-byte Reload
	add	r12, r0, r1
	ldr	r1, [sp, #180]                  @ 4-byte Reload
	add	lr, r0, r1
	mov	r1, #0
	movw	r0, #25324
.Lq28BB2_496:                              @   Parent Loop BB2_445 Depth=1
                                        @     Parent Loop BB2_487 Depth=2
                                        @       Parent Loop BB2_489 Depth=3
                                        @ =>      This Inner Loop Header: Depth=4
	ldrb	r4, [lr, r1]
	ldrb	r5, [r12, r1]
	ldr	r9, [sp, #344]
	add	r4, r5, r4
	lsr	r4, r4, #1
	strb	r4, [r9, r0]!
	add	r0, r0, #8
	ldrb	r4, [r7, r1]
	ldrb	r5, [r6, r1]
	add	r4, r5, r4
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r9, #1]
	ldrb	r4, [r3, r1]
	ldrb	r5, [r2, r1]
	add	r4, r5, r4
	lsr	r4, r4, #1
	strb	r4, [r9, #2]
	ldr	r4, [sp, #264]                  @ 4-byte Reload
	ldrb	r5, [r10, r1]
	ldrb	r4, [r4, r1]
	add	r4, r5, r4
	ldr	r5, [sp, #256]                  @ 4-byte Reload
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r9, #3]
	ldr	r4, [sp, #260]                  @ 4-byte Reload
	ldrb	r5, [r5, r1]
	ldrb	r4, [r4, r1]
	add	r4, r5, r4
	ldr	r5, [sp, #248]                  @ 4-byte Reload
	lsr	r4, r4, #1
	strb	r4, [r9, #4]
	ldr	r4, [sp, #240]                  @ 4-byte Reload
	ldrb	r5, [r5, r1]
	ldrb	r4, [r4, r1]
	add	r4, r5, r4
	ldr	r5, [sp, #232]                  @ 4-byte Reload
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r9, #5]
	ldr	r4, [sp, #236]                  @ 4-byte Reload
	ldrb	r5, [r5, r1]
	ldrb	r4, [r4, r1]
	add	r4, r5, r4
	ldr	r5, [sp, #228]                  @ 4-byte Reload
	lsr	r4, r4, #1
	strb	r4, [r9, #6]
	ldrb	r4, [r8, r1]
	ldrb	r5, [r5, r1]
	add	r1, r1, #720
	add	r4, r5, r4
	cmp	r1, #5760
	add	r4, r4, #1
	lsr	r4, r4, #1
	strb	r4, [r9, #7]
	bne	.Lq28BB2_496
@ %bb.497:                              @   in Loop: Header=BB2_489 Depth=3
	mov	r0, #2
	ldr	r2, [sp, #216]                  @ 4-byte Reload
	str	r0, [sp, #4]
	mov	r0, #1
	str	r0, [sp]
	add	r1, sp, #288
	ldr	r0, [sp, #344]
	mov	r3, #1
	bl	encode_block
	ldr	r1, [sp, #212]                  @ 4-byte Reload
	ldr	r0, [sp, #124]                  @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #212]                  @ 4-byte Spill
	cmp	r1, r0
	bne	.Lq28BB2_489
	b	.Lq28BB2_486
.Lq28BB2_498:                              @   in Loop: Header=BB2_445 Depth=1
	ldrb	r0, [sp, #304]
	cmp	r0, #0
	bne	.Lq28BB2_500
@ %bb.499:                              @   in Loop: Header=BB2_445 Depth=1
	ldr	r0, [sp, #104]                  @ 4-byte Reload
	ldr	r1, [sp, #68]                   @ 4-byte Reload
	sub	r1, r1, r0
	str	r1, [sp, #68]                   @ 4-byte Spill
	ldr	r1, [sp, #60]                   @ 4-byte Reload
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	add	r1, r1, #1
	str	r1, [sp, #60]                   @ 4-byte Spill
	cmp	r1, r0
	blo	.Lq28BB2_445
	b	.Lq28BB2_429
.Lq28BB2_500:
	mov	r9, #0
.Lq28BB2_501:
	mov	r0, r9
	add	sp, sp, #308
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lq28BB2_502:
	mov	r2, #1
	strb	r2, [sp, #304]
.Lq28BB2_503:
	mov	r9, #0
	cmp	r0, r1
	bhs	.Lq28BB2_501
@ %bb.504:
	add	r1, r0, #1
	str	r1, [sp, #288]
	mov	r1, #217
	strb	r1, [r0]
	ldrb	r0, [sp, #304]
	cmp	r0, #0
	ldreq	r1, [sp, #288]
	ldreq	r0, [sp, #252]                  @ 4-byte Reload
	subeq	r9, r1, r0
	b	.Lq28BB2_501
.Lq28func_end2:
	.size	gb422_run, .Lq28func_end2-gb422_run
                                        @ -- End function
	.p2align	2                               @ -- Begin function decode_block
	.type	decode_block,%function
decode_block:                           @ @decode_block
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #36
	str	r3, [sp, #16]                   @ 4-byte Spill
	movw	r7, #4192
	mov	r3, #0
	mov	lr, r0
	str	r3, [lr, r7]!
	ldrb	r10, [r2, #4]
	mov	r7, lr
	str	r3, [lr, #252]
	str	r3, [r7, #224]!
	str	r3, [lr, #248]
	str	r3, [lr, #244]
	str	r3, [lr, #240]
	str	r3, [lr, #236]
	str	r3, [lr, #232]
	str	r3, [lr, #228]
	str	r3, [lr, #220]
	str	r3, [lr, #216]
	str	r3, [lr, #212]
	str	r3, [lr, #208]
	str	r3, [lr, #204]
	str	r3, [lr, #200]
	str	r3, [lr, #196]
	str	r3, [lr, #192]
	str	r3, [lr, #188]
	str	r3, [lr, #184]
	str	r3, [lr, #180]
	str	r3, [lr, #176]
	str	r3, [lr, #172]
	str	r3, [lr, #168]
	str	r3, [lr, #164]
	str	r3, [lr, #160]
	str	r3, [lr, #156]
	str	r3, [lr, #152]
	str	r3, [lr, #148]
	str	r3, [lr, #144]
	str	r3, [lr, #140]
	str	r3, [lr, #136]
	str	r3, [lr, #132]
	str	r3, [lr, #128]
	str	r3, [lr, #124]
	str	r3, [lr, #120]
	str	r3, [lr, #116]
	str	r3, [lr, #112]
	str	r3, [lr, #108]
	str	r3, [lr, #104]
	str	r3, [lr, #100]
	str	r3, [lr, #96]
	str	r3, [lr, #92]
	str	r3, [lr, #88]
	str	r3, [lr, #84]
	str	r3, [lr, #80]
	str	r3, [lr, #76]
	str	r3, [lr, #72]
	str	r3, [lr, #68]
	str	r3, [lr, #64]
	str	r3, [lr, #60]
	str	r3, [lr, #56]
	str	r3, [lr, #52]
	str	r3, [lr, #48]
	str	r3, [lr, #44]
	str	r3, [lr, #40]
	str	r3, [lr, #36]
	str	r3, [lr, #32]
	str	r3, [lr, #28]
	str	r3, [lr, #24]
	str	r3, [lr, #20]
	str	r3, [lr, #16]
	str	r3, [lr, #12]
	str	r3, [lr, #8]
	str	r3, [lr, #4]
	ldrb	r3, [r2, #3]
	str	r3, [sp, #32]                   @ 4-byte Spill
	ldrb	r3, [r2, #5]
	str	r2, [sp, #28]                   @ 4-byte Spill
	mov	r2, #452
	smlabb	r6, r10, r2, r0
	ldr	r4, [r1, #12]
	str	r7, [sp, #8]                    @ 4-byte Spill
	smlabb	r8, r3, r2, r0
	cmp	r4, #25
	str	r3, [sp, #24]                   @ 4-byte Spill
	bge	.Lq28BB3_2
@ %bb.1:
	ldr	r5, [r1, #8]
	rsb	r3, r4, #24
	ldrb	r12, [r1, #16]
	b	.Lq28BB3_14
.Lq28BB3_2:
	ldr	r5, [r1, #8]
.Lq28BB3_3:
	movw	r2, #2324
	add	r12, r6, #516
	add	r2, r8, r2
	str	r2, [sp, #20]                   @ 4-byte Spill
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	sub	r9, r4, #1
	mov	r3, #0
	movw	r7, #934
	add	r2, r0, r2, lsl #7
	str	r2, [sp, #32]                   @ 4-byte Spill
	mov	r2, #452
	smlabb	r11, r10, r2, r0
	movw	r2, #517
	add	r8, r11, r2
	rsb	r2, r4, #25
	str	r2, [sp, #12]                   @ 4-byte Spill
	mov	r2, #0
	b	.Lq28BB3_5
.Lq28BB3_4:                                @   in Loop: Header=BB3_5 Depth=1
	sub	r3, r3, #1
	add	r7, r7, #2
	mov	r5, r6
	cmn	r3, #16
	beq	.Lq28BB3_74
.Lq28BB3_5:                                @ =>This Inner Loop Header: Depth=1
	add	r6, r9, r3
	str	r6, [r1, #12]
	lsl	r6, r5, #1
	lsl	r2, r2, #1
	str	r6, [r1, #8]
	orr	r2, r2, r5, lsr #31
	ldrb	r5, [r8, -r3]
	cmp	r5, #0
	beq	.Lq28BB3_4
@ %bb.6:                                @   in Loop: Header=BB3_5 Depth=1
	sub	r5, r11, r3, lsl #2
	ldr	r5, [r5, #796]
	cmp	r2, r5
	bgt	.Lq28BB3_4
@ %bb.7:
	mov	r5, #452
	smlabb	r8, r10, r5, r0
	sub	r5, r8, r3, lsl #2
	ldr	r5, [r5, #868]
	add	r2, r5, r2
	add	r5, r8, r7
	ldrh	r5, [r5]
	sub	r2, r2, r5
	add	r2, r12, r2
	mov	r12, #0
	ldrb	r10, [r2, #17]
	cmp	r10, #11
	bhi	.Lq28BB3_75
@ %bb.8:
	cmp	r10, #0
	beq	.Lq28BB3_21
@ %bb.9:
	add	r5, r4, r3
	sub	r2, r5, #1
	cmp	r2, #24
	bgt	.Lq28BB3_33
@ %bb.10:
	ldr	r2, [sp, #12]                   @ 4-byte Reload
	ldrb	r4, [r1, #16]
	sub	r7, r2, r3
	sub	r3, r5, #9
	b	.Lq28BB3_25
.Lq28BB3_11:                               @   in Loop: Header=BB3_14 Depth=1
	add	r2, r2, #2
	str	r2, [r1]
	mov	r11, #255
.Lq28BB3_12:                               @   in Loop: Header=BB3_14 Depth=1
	mov	r12, #0
.Lq28BB3_13:                               @   in Loop: Header=BB3_14 Depth=1
	orr	r5, r5, r11, lsl r3
	add	r4, r9, #8
	sub	r3, r3, #8
	cmp	r9, #17
	str	r4, [r1, #12]
	str	r5, [r1, #8]
	bge	.Lq28BB3_3
.Lq28BB3_14:                               @ =>This Inner Loop Header: Depth=1
	mov	r9, r4
	mov	r11, #0
	cmp	r12, #0
	bne	.Lq28BB3_13
@ %bb.15:                               @   in Loop: Header=BB3_14 Depth=1
	ldr	r2, [r1]
	ldr	r4, [r1, #4]
	cmp	r2, r4
	bhs	.Lq28BB3_12
@ %bb.16:                               @   in Loop: Header=BB3_14 Depth=1
	ldrb	r7, [r2]
	cmp	r7, #255
	beq	.Lq28BB3_18
@ %bb.17:                               @   in Loop: Header=BB3_14 Depth=1
	mov	r12, #0
	mov	r11, r7
	add	r2, r2, #1
	str	r2, [r1]
	b	.Lq28BB3_13
.Lq28BB3_18:                               @   in Loop: Header=BB3_14 Depth=1
	add	r7, r2, #1
	cmp	r7, r4
	bhs	.Lq28BB3_20
@ %bb.19:                               @   in Loop: Header=BB3_14 Depth=1
	ldrb	r7, [r7]
	cmp	r7, #0
	beq	.Lq28BB3_11
.Lq28BB3_20:                               @   in Loop: Header=BB3_14 Depth=1
	mov	r12, #1
	strb	r12, [r1, #16]
	b	.Lq28BB3_13
.Lq28BB3_21:
	mov	r2, #0
	b	.Lq28BB3_34
.Lq28BB3_22:                               @   in Loop: Header=BB3_25 Depth=1
	add	r2, r2, #2
	str	r2, [r1]
	mov	r5, #255
.Lq28BB3_23:                               @   in Loop: Header=BB3_25 Depth=1
	mov	r4, #0
.Lq28BB3_24:                               @   in Loop: Header=BB3_25 Depth=1
	add	r2, r3, #16
	orr	r6, r6, r5, lsl r7
	add	r3, r3, #8
	sub	r7, r7, #8
	cmp	r3, #17
	str	r2, [r1, #12]
	str	r6, [r1, #8]
	bge	.Lq28BB3_32
.Lq28BB3_25:                               @ =>This Inner Loop Header: Depth=1
	mov	r5, #0
	cmp	r4, #0
	bne	.Lq28BB3_24
@ %bb.26:                               @   in Loop: Header=BB3_25 Depth=1
	ldr	r2, [r1]
	ldr	r4, [r1, #4]
	cmp	r2, r4
	bhs	.Lq28BB3_23
@ %bb.27:                               @   in Loop: Header=BB3_25 Depth=1
	ldrb	r12, [r2]
	cmp	r12, #255
	beq	.Lq28BB3_29
@ %bb.28:                               @   in Loop: Header=BB3_25 Depth=1
	mov	r4, #0
	mov	r5, r12
	add	r2, r2, #1
	str	r2, [r1]
	b	.Lq28BB3_24
.Lq28BB3_29:                               @   in Loop: Header=BB3_25 Depth=1
	add	r12, r2, #1
	cmp	r12, r4
	bhs	.Lq28BB3_31
@ %bb.30:                               @   in Loop: Header=BB3_25 Depth=1
	ldrb	r4, [r12]
	cmp	r4, #0
	beq	.Lq28BB3_22
.Lq28BB3_31:                               @   in Loop: Header=BB3_25 Depth=1
	mov	r4, #1
	strb	r4, [r1, #16]
	b	.Lq28BB3_24
.Lq28BB3_32:
	add	r2, r3, #8
.Lq28BB3_33:
	sub	r2, r2, r10
	rsb	r3, r10, #32
	str	r2, [r1, #12]
	lsl	r2, r6, r10
	str	r2, [r1, #8]
	lsr	r2, r6, r3
	mvn	r7, #0
	cmp	r6, #0
	add	r2, r2, r7, lsl r10
	add	r2, r2, #1
	lsrmi	r2, r6, r3
.Lq28BB3_34:
	ldr	r7, [sp, #28]                   @ 4-byte Reload
	ldr	r3, [r7, #8]
	add	r2, r3, r2
	ldr	r3, [sp, #32]                   @ 4-byte Reload
	str	r2, [r7, #8]
	ldrh	r3, [r3]
	mul	r2, r2, r3
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	str	r2, [lr]
	mov	r2, #452
	smlabb	r2, r3, r2, r0
	movw	r0, #2325
	movw	r3, #2604
	add	r11, r2, r0
	add	r0, r2, r3
	movw	r3, #2742
	add	r10, r2, r3
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	str	r0, [sp, #12]                   @ 4-byte Spill
	add	r2, r2, #17
	str	r2, [sp, #24]                   @ 4-byte Spill
	mov	r2, #1
	str	r10, [sp, #4]                   @ 4-byte Spill
.Lq28BB3_35:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB3_49 Depth 2
                                        @     Child Loop BB3_40 Depth 2
                                        @     Child Loop BB3_61 Depth 2
	ldr	r12, [r1, #12]
	str	r2, [sp, #28]                   @ 4-byte Spill
	cmp	r12, #25
	bge	.Lq28BB3_37
@ %bb.36:                               @   in Loop: Header=BB3_35 Depth=1
	ldr	r8, [r1, #8]
	rsb	r2, r12, #24
	ldrb	r3, [r1, #16]
	b	.Lq28BB3_49
.Lq28BB3_37:                               @   in Loop: Header=BB3_35 Depth=1
	ldr	r8, [r1, #8]
.Lq28BB3_38:                               @   in Loop: Header=BB3_35 Depth=1
	rsb	r6, r12, #25
	sub	r5, r12, #9
	sub	r2, r12, #1
	mov	r3, #0
	mov	r4, r0
	mov	r7, #0
	b	.Lq28BB3_40
.Lq28BB3_39:                               @   in Loop: Header=BB3_40 Depth=2
	sub	r3, r3, #1
	add	r6, r6, #1
	sub	r5, r5, #1
	add	r4, r4, #4
	add	r10, r10, #2
	mov	r8, r9
	cmn	r3, #16
	beq	.Lq28BB3_74
.Lq28BB3_40:                               @   Parent Loop BB3_35 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	add	r0, r2, r3
	lsl	r9, r8, #1
	str	r0, [r1, #12]
	lsl	r0, r7, #1
	str	r9, [r1, #8]
	orr	r7, r0, r8, lsr #31
	ldrb	r0, [r11, -r3]
	cmp	r0, #0
	beq	.Lq28BB3_39
@ %bb.41:                               @   in Loop: Header=BB3_40 Depth=2
	ldr	r0, [r4]
	cmp	r7, r0
	bgt	.Lq28BB3_39
@ %bb.42:                               @   in Loop: Header=BB3_35 Depth=1
	ldr	r0, [r4, #72]
	ldrh	r2, [r10]
	add	r0, r0, r7
	sub	r0, r0, r2
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	ldrb	r0, [r2, r0]
	ands	r8, r0, #15
	lsr	r2, r0, #4
	beq	.Lq28BB3_56
@ %bb.43:                               @   in Loop: Header=BB3_35 Depth=1
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	add	r10, r2, r0
	cmp	r10, #63
	bgt	.Lq28BB3_74
@ %bb.44:                               @   in Loop: Header=BB3_35 Depth=1
	add	r0, r12, r3
	sub	r3, r0, #1
	cmp	r3, #24
	bgt	.Lq28BB3_69
@ %bb.45:                               @   in Loop: Header=BB3_35 Depth=1
	ldrb	r3, [r1, #16]
	b	.Lq28BB3_61
.Lq28BB3_46:                               @   in Loop: Header=BB3_49 Depth=2
	add	r3, r3, #2
	str	r3, [r1]
	mov	r4, #255
.Lq28BB3_47:                               @   in Loop: Header=BB3_49 Depth=2
	mov	r3, #0
.Lq28BB3_48:                               @   in Loop: Header=BB3_49 Depth=2
	orr	r8, r8, r4, lsl r2
	add	r12, r5, #8
	sub	r2, r2, #8
	cmp	r5, #17
	str	r12, [r1, #12]
	str	r8, [r1, #8]
	bge	.Lq28BB3_38
.Lq28BB3_49:                               @   Parent Loop BB3_35 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r5, r12
	mov	r4, #0
	cmp	r3, #0
	bne	.Lq28BB3_48
@ %bb.50:                               @   in Loop: Header=BB3_49 Depth=2
	ldr	r3, [r1]
	ldr	r7, [r1, #4]
	cmp	r3, r7
	bhs	.Lq28BB3_47
@ %bb.51:                               @   in Loop: Header=BB3_49 Depth=2
	ldrb	r6, [r3]
	cmp	r6, #255
	beq	.Lq28BB3_53
@ %bb.52:                               @   in Loop: Header=BB3_49 Depth=2
	add	r3, r3, #1
	str	r3, [r1]
	mov	r3, #0
	mov	r4, r6
	b	.Lq28BB3_48
.Lq28BB3_53:                               @   in Loop: Header=BB3_49 Depth=2
	add	r6, r3, #1
	cmp	r6, r7
	bhs	.Lq28BB3_55
@ %bb.54:                               @   in Loop: Header=BB3_49 Depth=2
	ldrb	r7, [r6]
	cmp	r7, #0
	beq	.Lq28BB3_46
.Lq28BB3_55:                               @   in Loop: Header=BB3_49 Depth=2
	mov	r3, #1
	strb	r3, [r1, #16]
	b	.Lq28BB3_48
.Lq28BB3_56:                               @   in Loop: Header=BB3_35 Depth=1
	cmp	r2, #15
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	bne	.Lq28BB3_70
@ %bb.57:                               @   in Loop: Header=BB3_35 Depth=1
	add	r2, r2, #16
	cmp	r2, #64
	blt	.Lq28BB3_35
	b	.Lq28BB3_70
.Lq28BB3_58:                               @   in Loop: Header=BB3_61 Depth=2
	add	r0, r3, #2
	str	r0, [r1]
	mov	r4, #255
.Lq28BB3_59:                               @   in Loop: Header=BB3_61 Depth=2
	mov	r3, #0
.Lq28BB3_60:                               @   in Loop: Header=BB3_61 Depth=2
	add	r0, r5, #16
	orr	r9, r9, r4, lsl r6
	add	r5, r5, #8
	sub	r6, r6, #8
	cmp	r5, #17
	str	r0, [r1, #12]
	str	r9, [r1, #8]
	bge	.Lq28BB3_68
.Lq28BB3_61:                               @   Parent Loop BB3_35 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	mov	r4, #0
	cmp	r3, #0
	bne	.Lq28BB3_60
@ %bb.62:                               @   in Loop: Header=BB3_61 Depth=2
	ldr	r3, [r1]
	ldr	r2, [r1, #4]
	cmp	r3, r2
	bhs	.Lq28BB3_59
@ %bb.63:                               @   in Loop: Header=BB3_61 Depth=2
	ldrb	r7, [r3]
	add	r12, r3, #1
	cmp	r7, #255
	beq	.Lq28BB3_65
@ %bb.64:                               @   in Loop: Header=BB3_61 Depth=2
	mov	r3, #0
	mov	r4, r7
	str	r12, [r1]
	b	.Lq28BB3_60
.Lq28BB3_65:                               @   in Loop: Header=BB3_61 Depth=2
	cmp	r12, r2
	bhs	.Lq28BB3_67
@ %bb.66:                               @   in Loop: Header=BB3_61 Depth=2
	ldrb	r0, [r12]
	cmp	r0, #0
	beq	.Lq28BB3_58
.Lq28BB3_67:                               @   in Loop: Header=BB3_61 Depth=2
	mov	r3, #1
	strb	r3, [r1, #16]
	b	.Lq28BB3_60
.Lq28BB3_68:                               @   in Loop: Header=BB3_35 Depth=1
	add	r3, r5, #8
.Lq28BB3_69:                               @   in Loop: Header=BB3_35 Depth=1
	sub	r0, r3, r8
	str	r0, [r1, #12]
	lsl	r0, r9, r8
	mvn	r3, #0
	str	r0, [r1, #8]
	rsb	r0, r8, #32
	cmp	r9, #0
	lsr	r2, r9, r0
	add	r2, r2, r3, lsl r8
	add	r2, r2, #1
	lsrmi	r2, r9, r0
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	add	r0, r0, r10, lsl #1
	ldrh	r0, [r0]
	mul	r0, r2, r0
	movw	r2, :lower16:(ZZ422-(.Lq28PC3_0+8))
	movt	r2, :upper16:(ZZ422-(.Lq28PC3_0+8))
.Lq28PC3_0:
	add	r2, pc, r2
	ldrb	r2, [r2, r10]
	str	r0, [lr, r2, lsl #2]
	add	r2, r10, #1
	ldr	r0, [sp, #12]                   @ 4-byte Reload
	ldr	r10, [sp, #4]                   @ 4-byte Reload
	cmp	r2, #64
	blt	.Lq28BB3_35
.Lq28BB3_70:
	ldr	r12, [sp, #8]                   @ 4-byte Reload
	movw	r9, #44541
	movw	r10, #58163
	mov	r0, #8
	movt	r9, #65535
	movt	r10, #65535
.Lq28BB3_71:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r12, #-192]
	str	r0, [sp, #20]                   @ 4-byte Spill
	movw	r0, #12299
	ldr	r7, [r12, #-128]
	mul	r5, r2, r0
	ldr	r0, [r12]
	str	r0, [sp, #24]                   @ 4-byte Spill
	add	r1, r2, r0
	add	r8, r7, r0
	movw	r0, #62340
	str	r1, [sp, #28]                   @ 4-byte Spill
	mla	r4, r1, r10, r5
	ldr	r5, [r12, #-64]
	movt	r0, #65535
	add	r2, r2, r5
	ldr	r3, [r12, #-160]
	add	r1, r2, r8
	ldr	r10, [r12, #-32]
	mul	r2, r2, r0
	movw	r0, #9633
	ldr	r6, [r12, #-224]
	ldr	r11, [r12, #-96]
	mla	r0, r1, r0, r2
	str	r6, [sp]                        @ 4-byte Spill
	str	r0, [sp, #4]                    @ 4-byte Spill
	add	r4, r4, r0
	movw	r0, #6270
	mul	r2, r3, r0
	add	r0, r10, r3
	movw	r3, #4433
	mla	r2, r0, r3, r2
	add	r3, r11, r6
	str	r3, [sp, #12]                   @ 4-byte Spill
	movw	r6, #49467
	movt	r6, #65535
	str	r2, [sp, #8]                    @ 4-byte Spill
	add	r3, r2, r3, lsl #13
	add	r3, r3, #1024
	sub	r2, r3, r4
	asr	r2, r2, #11
	str	r2, [r12]
	add	r2, r4, r3
	mul	r4, r8, r6
	add	r3, r7, r5
	asr	r2, r2, #11
	str	r2, [r12, #-224]
	movw	r2, #25172
	mul	r2, r7, r2
	movw	r7, #9633
	mla	r8, r1, r7, r4
	add	r1, r6, #932
	str	r1, [sp, #32]                   @ 4-byte Spill
	mul	r4, r10, r1
	movw	r1, #4433
	movw	r10, #58163
	mla	r2, r3, r9, r2
	movt	r10, #65535
	mla	r0, r0, r1, r4
	ldr	r1, [sp]                        @ 4-byte Reload
	sub	r4, r1, r11
	movw	r1, #16819
	add	r2, r2, r8
	add	r7, r0, r4, lsl #13
	rsb	r0, r0, r4, lsl #13
	add	r7, r7, #1024
	add	r0, r0, #1024
	sub	r6, r7, r2
	add	r2, r2, r7
	asr	r2, r2, #11
	asr	r6, r6, #11
	str	r2, [r12, #-192]
	mul	r2, r5, r1
	ldr	r1, [sp, #4]                    @ 4-byte Reload
	str	r6, [r12, #-32]
	mla	r2, r3, r9, r2
	add	r2, r2, r1
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	sub	r3, r0, r2
	add	r0, r2, r0
	ldr	r2, [sp, #8]                    @ 4-byte Reload
	asr	r0, r0, #11
	asr	r3, r3, #11
	str	r0, [r12, #-160]
	movw	r0, #2446
	mul	r0, r1, r0
	ldr	r1, [sp, #28]                   @ 4-byte Reload
	str	r3, [r12, #-64]
	mla	r0, r1, r10, r0
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	rsb	r1, r2, r1, lsl #13
	add	r1, r1, #1024
	add	r0, r0, r8
	sub	r2, r1, r0
	add	r0, r0, r1
	asr	r0, r0, #11
	asr	r2, r2, #11
	str	r0, [r12, #-128]
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	str	r2, [r12, #-96]
	add	r12, r12, #4
	subs	r0, r0, #1
	bne	.Lq28BB3_71
@ %bb.72:
	add	r7, lr, #28
	mov	r2, #0
.Lq28BB3_73:                               @ =>This Inner Loop Header: Depth=1
	ldr	r0, [r7, #-24]
	str	r2, [sp, #28]                   @ 4-byte Spill
	movw	r2, #12299
	ldr	r9, [r7]
	mul	r2, r0, r2
	ldr	lr, [r7, #-8]
	add	r3, r0, r9
	ldr	r4, [r7, #-16]
	add	r0, r0, lr
	mla	r2, r3, r10, r2
	str	r3, [sp, #24]                   @ 4-byte Spill
	movw	r3, #62340
	add	r6, r4, r9
	movt	r3, #65535
	add	r8, r0, r6
	mul	r0, r0, r3
	movw	r3, #9633
	ldr	r1, [r7, #-20]
	mla	r0, r8, r3, r0
	ldr	r10, [r7, #-4]
	movw	r3, #4433
	ldr	r5, [r7, #-28]
	str	r5, [sp]                        @ 4-byte Spill
	str	r0, [sp, #4]                    @ 4-byte Spill
	add	r2, r2, r0
	movw	r0, #6270
	mul	r0, r1, r0
	add	r1, r10, r1
	mla	r12, r1, r3, r0
	ldr	r0, [r7, #-12]
	add	r5, r0, r5
	str	r5, [sp, #12]                   @ 4-byte Spill
	str	r12, [sp, #8]                   @ 4-byte Spill
	add	r11, r12, r5, lsl #13
	add	r11, r11, #131072
	sub	r12, r11, r2
	asr	r5, r12, #18
	add	r12, r2, r11
	str	r5, [r7]
	movw	r11, #44541
	asr	r2, r12, #18
	movt	r11, #65535
	str	r2, [sp, #20]                   @ 4-byte Spill
	str	r2, [r7, #-28]
	movw	r2, #25172
	mul	r5, r4, r2
	movw	r2, #49467
	movt	r2, #65535
	mul	r6, r6, r2
	movw	r2, #9633
	add	r4, r4, lr
	mla	r6, r8, r2, r6
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	mla	r5, r4, r11, r5
	mul	r2, r10, r2
	movw	r10, #58163
	movt	r10, #65535
	mla	r1, r1, r3, r2
	ldr	r2, [sp]                        @ 4-byte Reload
	add	r5, r5, r6
	sub	r0, r2, r0
	add	r2, r1, r0, lsl #13
	rsb	r0, r1, r0, lsl #13
	add	r2, r2, #131072
	add	r0, r0, #131072
	sub	r3, r2, r5
	add	r2, r5, r2
	asr	r2, r2, #18
	asr	r3, r3, #18
	str	r2, [r7, #-24]
	movw	r2, #16819
	mul	r2, lr, r2
	str	r3, [r7, #-4]
	ldr	r3, [sp, #4]                    @ 4-byte Reload
	mla	r2, r4, r11, r2
	add	r2, r2, r3
	ldr	r3, [sp, #16]                   @ 4-byte Reload
	sub	r1, r0, r2
	add	r0, r2, r0
	ldr	r2, [sp, #8]                    @ 4-byte Reload
	asr	r0, r0, #18
	asr	r1, r1, #18
	str	r0, [r7, #-20]
	movw	r0, #2446
	str	r1, [r7, #-8]
	mul	r0, r9, r0
	ldr	r1, [sp, #24]                   @ 4-byte Reload
	mla	r0, r1, r10, r0
	ldr	r1, [sp, #12]                   @ 4-byte Reload
	rsb	r1, r2, r1, lsl #13
	add	r1, r1, #131072
	add	r0, r0, r6
	sub	r2, r1, r0
	add	r0, r0, r1
	mov	r1, #255
	asr	r0, r0, #18
	asr	r2, r2, #18
	str	r0, [r7, #-16]
	mov	r0, #128
	add	r0, r0, r12, asr #18
	str	r2, [r7, #-12]
	cmp	r0, #255
	ldr	r2, [sp, #28]                   @ 4-byte Reload
	movhs	r0, r1
	ldr	r1, [sp, #20]                   @ 4-byte Reload
	mov	r12, #1
	cmn	r1, #128
	mov	r1, #255
	movwlt	r0, #0
	strb	r0, [r3, r2]!
	add	r2, r2, #8
	ldr	r0, [r7, #-24]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #1]
	mov	r1, #255
	ldr	r0, [r7, #-20]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #2]
	mov	r1, #255
	ldr	r0, [r7, #-16]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #3]
	mov	r1, #255
	ldr	r0, [r7, #-12]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #4]
	mov	r1, #255
	ldr	r0, [r7, #-8]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #5]
	mov	r1, #255
	ldr	r0, [r7, #-4]
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	strb	r1, [r3, #6]
	mov	r1, #255
	ldr	r0, [r7], #32
	add	r0, r0, #128
	cmp	r0, #255
	movlo	r1, r0
	cmp	r0, #0
	movwmi	r1, #0
	cmp	r2, #64
	strb	r1, [r3, #7]
	bne	.Lq28BB3_73
	b	.Lq28BB3_75
.Lq28BB3_74:
	mov	r12, #0
.Lq28BB3_75:
	mov	r0, r12
	add	sp, sp, #36
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lq28func_end3:
	.size	decode_block, .Lq28func_end3-decode_block
                                        @ -- End function
	.p2align	2                               @ -- Begin function encode_block
	.type	encode_block,%function
encode_block:                           @ @encode_block
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #36
	str	r3, [sp]                        @ 4-byte Spill
	movw	r3, #25056
	add	r7, r0, r3
	mov	r6, #0
.Lq28BB4_1:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r3, [r2, r6]
	sub	r3, r3, #128
	str	r3, [r7, r6, lsl #2]
	add	r6, r6, #1
	cmp	r6, #64
	bne	.Lq28BB4_1
@ %bb.2:
	add	r2, r7, #28
	stmib	sp, {r0, r7}                    @ 8-byte Folded Spill
	mov	r0, #8
.Lq28BB4_3:                                @ =>This Inner Loop Header: Depth=1
	ldr	r9, [r2, #-24]
	ldr	r7, [r2, #-20]
	ldr	r5, [r2, #-8]
	ldr	r6, [r2, #-4]
	ldr	lr, [r2, #-28]
	add	r3, r5, r7
	ldr	r12, [r2]
	ldr	r8, [r2, #-16]
	ldr	r10, [r2, #-12]
	add	r4, r12, lr
	str	r0, [sp, #32]                   @ 4-byte Spill
	add	r0, r6, r9
	str	r3, [sp, #28]                   @ 4-byte Spill
	add	r3, r3, r0
	str	r0, [sp, #24]                   @ 4-byte Spill
	add	r0, r10, r8
	str	r0, [sp, #20]                   @ 4-byte Spill
	add	r0, r0, r4
	sub	r11, r0, r3
	add	r0, r0, r3
	str	r4, [sp, #16]                   @ 4-byte Spill
	sub	r3, lr, r12
	lsl	r4, r11, #2
	lsl	r0, r0, #2
	str	r4, [r2, #-12]
	sub	r4, r8, r10
	sub	lr, r9, r6
	sub	r12, r7, r5
	movw	r7, #49467
	str	r0, [r2, #-28]
	add	r0, r4, lr
	add	r11, r12, r3
	movt	r7, #65535
	add	r6, r0, r11
	mul	r0, r0, r7
	movw	r5, #9633
	add	r7, r4, r3
	movw	r10, #44541
	mla	r9, r6, r5, r0
	movw	r0, #58163
	movt	r0, #65535
	mul	r7, r7, r0
	movw	r0, #2446
	movw	r5, #4433
	movt	r10, #65535
	add	r8, r7, #1024
	mla	r4, r4, r0, r8
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	add	r4, r4, r9
	asr	r4, r4, #11
	str	r4, [r2]
	ldr	r4, [sp, #24]                   @ 4-byte Reload
	sub	r7, r4, r0
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	ldr	r4, [sp, #16]                   @ 4-byte Reload
	sub	r4, r4, r0
	add	r0, r4, r7
	mul	r0, r0, r5
	movw	r5, #49467
	movt	r5, #65535
	add	r5, r5, #932
	add	r0, r0, #1024
	mla	r7, r7, r5, r0
	asr	r7, r7, #11
	str	r7, [r2, #-4]
	movw	r7, #6270
	mla	r0, r4, r7, r0
	movw	r4, #9633
	asr	r0, r0, #11
	str	r0, [r2, #-20]
	movw	r0, #62340
	movt	r0, #65535
	mul	r0, r11, r0
	mla	r0, r6, r4, r0
	add	r4, r12, lr
	movw	r6, #16819
	mul	r4, r4, r10
	add	r4, r4, #1024
	mla	r7, r12, r6, r4
	add	r7, r7, r0
	asr	r7, r7, #11
	str	r7, [r2, #-8]
	movw	r7, #25172
	mla	r7, lr, r7, r4
	add	r7, r7, r9
	asr	r7, r7, #11
	str	r7, [r2, #-16]
	movw	r7, #12299
	mla	r3, r3, r7, r8
	add	r0, r3, r0
	asr	r0, r0, #11
	str	r0, [r2, #-24]
	add	r2, r2, #32
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	subs	r0, r0, #1
	bne	.Lq28BB4_3
@ %bb.4:
	ldr	r0, [sp, #8]                    @ 4-byte Reload
	str	r5, [sp, #12]                   @ 4-byte Spill
	add	r2, r0, #224
	mov	r0, #8
.Lq28BB4_5:                                @ =>This Inner Loop Header: Depth=1
	str	r0, [sp, #32]                   @ 4-byte Spill
	ldr	r11, [r2, #-192]
	ldr	r4, [r2, #-32]
	ldr	r7, [r2, #-160]
	ldr	r0, [r2, #-64]
	add	r6, r4, r11
	ldr	r8, [r2, #-224]
	ldr	r5, [r2, #-128]
	add	r3, r0, r7
	ldr	r10, [r2]
	add	r12, r3, r6
	ldr	r9, [r2, #-96]
	str	r6, [sp, #28]                   @ 4-byte Spill
	add	r6, r9, r5
	str	r3, [sp, #24]                   @ 4-byte Spill
	add	r3, r10, r8
	str	r6, [sp, #20]                   @ 4-byte Spill
	add	lr, r6, r3
	str	r3, [sp, #16]                   @ 4-byte Spill
	sub	r6, lr, r12
	add	r3, r12, lr
	add	r6, r6, #2
	sub	r12, r8, r10
	sub	r8, r7, r0
	sub	r5, r5, r9
	asr	r6, r6, #2
	sub	r0, r11, r4
	str	r6, [r2, #-96]
	movw	r6, #49467
	add	r7, r5, r0
	add	r10, r8, r12
	movt	r6, #65535
	add	r4, r7, r10
	mul	r7, r7, r6
	movw	r9, #9633
	movw	r6, #58163
	movt	r6, #65535
	add	r3, r3, #2
	mla	lr, r4, r9, r7
	add	r7, r5, r12
	asr	r3, r3, #2
	mul	r7, r7, r6
	movw	r6, #2446
	str	r3, [r2, #-224]
	ldr	r3, [sp, #28]                   @ 4-byte Reload
	add	r11, r7, #16384
	mla	r5, r5, r6, r11
	ldr	r6, [sp, #16]                   @ 4-byte Reload
	add	r5, r5, lr
	asr	r5, r5, #15
	str	r5, [r2]
	ldr	r5, [sp, #24]                   @ 4-byte Reload
	sub	r5, r3, r5
	ldr	r3, [sp, #20]                   @ 4-byte Reload
	sub	r7, r6, r3
	movw	r3, #4433
	add	r6, r7, r5
	mul	r6, r6, r3
	ldr	r3, [sp, #12]                   @ 4-byte Reload
	add	r6, r6, #16384
	mla	r5, r5, r3, r6
	movw	r3, #6270
	mla	r7, r7, r3, r6
	add	r6, r8, r0
	movw	r3, #16819
	asr	r5, r5, #15
	str	r5, [r2, #-32]
	movw	r5, #44541
	movt	r5, #65535
	asr	r7, r7, #15
	mul	r6, r6, r5
	str	r7, [r2, #-160]
	movw	r7, #62340
	movt	r7, #65535
	mul	r7, r10, r7
	add	r6, r6, #16384
	mla	r5, r8, r3, r6
	movw	r3, #25172
	mla	r0, r0, r3, r6
	mla	r7, r4, r9, r7
	add	r0, r0, lr
	asr	r0, r0, #15
	add	r5, r5, r7
	str	r0, [r2, #-128]
	movw	r0, #12299
	mla	r0, r12, r0, r11
	asr	r5, r5, #15
	str	r5, [r2, #-64]
	add	r0, r0, r7
	asr	r0, r0, #15
	str	r0, [r2, #-192]
	add	r2, r2, #4
	ldr	r0, [sp, #32]                   @ 4-byte Reload
	subs	r0, r0, #1
	bne	.Lq28BB4_5
@ %bb.6:
	ldm	sp, {r0, r11}                   @ 8-byte Folded Reload
	movw	r2, #21728
	ldr	r5, [sp, #8]                    @ 4-byte Reload
	add	r0, r11, r0, lsl #7
	add	r0, r0, r2
	mov	r2, #0
	b	.Lq28BB4_9
.Lq28BB4_7:                                @   in Loop: Header=BB4_9 Depth=1
	add	r6, r7, r6
	mov	r7, #0
	cmp	r6, r3
	udivge	r7, r6, r3
.Lq28BB4_8:                                @   in Loop: Header=BB4_9 Depth=1
	str	r7, [r5, r2, lsl #1]
	add	r2, r2, #2
	cmp	r2, #128
	beq	.Lq28BB4_11
.Lq28BB4_9:                                @ =>This Inner Loop Header: Depth=1
	add	r3, r0, r2
	ldr	r6, [r5, r2, lsl #1]
	ldrh	r3, [r3]
	cmn	r6, #1
	lsl	r7, r3, #2
	lsl	r3, r3, #3
	bgt	.Lq28BB4_7
@ %bb.10:                               @   in Loop: Header=BB4_9 Depth=1
	sub	r6, r7, r6
	mov	r7, #0
	cmp	r6, r3
	udivge	r7, r6, r3
	rsb	r7, r7, #0
	b	.Lq28BB4_8
.Lq28BB4_11:
	ldr	r0, [sp, #76]
	movw	r2, #25312
	ldr	r10, [r5]
	ldr	r7, [sp, #72]
	add	r0, r11, r0, lsl #2
	ldr	r9, [r0, r2]!
	movw	r2, #21984
	add	r2, r11, r2
	str	r2, [sp, #20]                   @ 4-byte Spill
	subs	r3, r10, r9
	str	r10, [r0]
	movw	r2, #24032
	mov	r0, r3
	add	r2, r11, r2
	rsbmi	r0, r3, #0
	str	r2, [sp, #24]                   @ 4-byte Spill
	clz	lr, r0
	subs	r0, r10, r9
	rsb	r8, lr, #32
	add	r2, r2, r7, lsl #9
	movne	r0, r8
	ldrb	r7, [r2, r0]
	mov	r2, #1
	cmp	r7, #0
	beq	.Lq28BB4_22
@ %bb.12:
	ldr	r5, [sp, #72]
	mov	r12, #0
	ldr	r6, [sp, #20]                   @ 4-byte Reload
	ldr	r4, [r1, #12]
	add	r6, r6, r5, lsl #10
	add	r0, r6, r0, lsl #1
	add	r6, r7, #1
	ldr	r7, [r1, #8]
	ldrh	r0, [r0]
	b	.Lq28BB4_16
.Lq28BB4_13:                               @   in Loop: Header=BB4_16 Depth=1
	strb	r2, [r1, #16]
.Lq28BB4_14:                               @   in Loop: Header=BB4_16 Depth=1
	mov	r4, #0
	mov	r7, #0
	str	r4, [r1, #12]
	str	r4, [r1, #8]
.Lq28BB4_15:                               @   in Loop: Header=BB4_16 Depth=1
	sub	r6, r6, #1
	cmp	r6, #1
	bls	.Lq28BB4_22
.Lq28BB4_16:                               @ =>This Inner Loop Header: Depth=1
	sub	r5, r6, #2
	add	r4, r4, #1
	str	r4, [r1, #12]
	cmp	r4, #8
	and	r5, r2, r0, lsr r5
	orr	r7, r5, r7, lsl #1
	str	r7, [r1, #8]
	bne	.Lq28BB4_15
@ %bb.17:                               @   in Loop: Header=BB4_16 Depth=1
	ldr	r4, [r1]
	ldr	r5, [r1, #4]
	cmp	r4, r5
	bhs	.Lq28BB4_19
@ %bb.18:                               @   in Loop: Header=BB4_16 Depth=1
	add	r5, r4, #1
	str	r5, [r1]
	strb	r7, [r4]
	ldr	r7, [r1, #8]
	cmp	r7, #255
	bne	.Lq28BB4_14
	b	.Lq28BB4_20
.Lq28BB4_19:                               @   in Loop: Header=BB4_16 Depth=1
	strb	r2, [r1, #16]
	cmp	r7, #255
	bne	.Lq28BB4_14
.Lq28BB4_20:                               @   in Loop: Header=BB4_16 Depth=1
	ldr	r4, [r1]
	ldr	r5, [r1, #4]
	cmp	r4, r5
	bhs	.Lq28BB4_13
@ %bb.21:                               @   in Loop: Header=BB4_16 Depth=1
	add	r5, r4, #1
	str	r5, [r1]
	strb	r12, [r4]
	b	.Lq28BB4_14
.Lq28BB4_22:
	ldr	r0, [sp, #72]
	cmp	r10, r9
	ldr	r7, [sp, #8]                    @ 4-byte Reload
	orr	r12, r2, r0, lsl #1
	bne	.Lq28BB4_74
.Lq28BB4_23:
	movw	r0, #24272
	add	lr, r11, r0
	movw	r0, #22464
	lsl	r2, r12, #9
	add	r0, r11, r0
	mov	r8, #0
	add	r10, r0, r2
	mov	r5, #1
	mov	r2, #1
	mov	r3, #0
	b	.Lq28BB4_25
.Lq28BB4_24:                               @   in Loop: Header=BB4_25 Depth=1
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	mov	r3, #0
	ldr	r7, [sp, #8]                    @ 4-byte Reload
	cmp	r2, #64
	beq	.Lq28BB4_73
.Lq28BB4_25:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB4_30 Depth 2
                                        @       Child Loop BB4_35 Depth 3
                                        @     Child Loop BB4_44 Depth 2
                                        @     Child Loop BB4_54 Depth 2
	movw	r0, :lower16:(ZZ422-(.Lq28PC4_0+8))
	movt	r0, :upper16:(ZZ422-(.Lq28PC4_0+8))
.Lq28PC4_0:
	add	r0, pc, r0
	ldrb	r0, [r0, r2]
	ldr	r11, [r7, r0, lsl #2]
	cmp	r11, #0
	beq	.Lq28BB4_60
@ %bb.26:                               @   in Loop: Header=BB4_25 Depth=1
	cmp	r3, #16
	str	r2, [sp, #32]                   @ 4-byte Spill
	bhs	.Lq28BB4_30
.Lq28BB4_27:                               @   in Loop: Header=BB4_25 Depth=1
	cmp	r11, #0
	mov	r0, r11
	rsbmi	r0, r11, #0
	ldr	r9, [r1, #12]
	clz	r0, r0
	str	r0, [sp, #28]                   @ 4-byte Spill
	rsb	r0, r0, #32
	orr	r2, r0, r3, lsl #4
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	add	r3, r3, r12, lsl #8
	ldrb	r7, [r3, r2]
	ldr	r3, [r1, #8]
	cmp	r7, #0
	beq	.Lq28BB4_50
@ %bb.28:                               @   in Loop: Header=BB4_25 Depth=1
	ldr	r4, [sp, #20]                   @ 4-byte Reload
	add	r7, r7, #1
	add	r4, r4, r12, lsl #9
	add	r2, r4, r2, lsl #1
	ldrh	r2, [r2]
	b	.Lq28BB4_44
.Lq28BB4_29:                               @   in Loop: Header=BB4_30 Depth=2
	sub	r3, r3, #16
	cmp	r3, #15
	bls	.Lq28BB4_27
.Lq28BB4_30:                               @   Parent Loop BB4_25 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB4_35 Depth 3
	ldrb	r0, [lr, r12, lsl #8]
	cmp	r0, #0
	beq	.Lq28BB4_29
@ %bb.31:                               @   in Loop: Header=BB4_30 Depth=2
	add	r2, r0, #1
	ldrh	r7, [r10]
	ldr	r4, [r1, #8]
	ldr	r0, [r1, #12]
	b	.Lq28BB4_35
.Lq28BB4_32:                               @   in Loop: Header=BB4_35 Depth=3
	strb	r5, [r1, #16]
.Lq28BB4_33:                               @   in Loop: Header=BB4_35 Depth=3
	mov	r0, #0
	mov	r4, #0
	str	r0, [r1, #12]
	str	r0, [r1, #8]
.Lq28BB4_34:                               @   in Loop: Header=BB4_35 Depth=3
	sub	r2, r2, #1
	cmp	r2, #1
	bls	.Lq28BB4_29
.Lq28BB4_35:                               @   Parent Loop BB4_25 Depth=1
                                        @     Parent Loop BB4_30 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	sub	r6, r2, #2
	add	r0, r0, #1
	str	r0, [r1, #12]
	cmp	r0, #8
	and	r6, r5, r7, lsr r6
	orr	r4, r6, r4, lsl #1
	str	r4, [r1, #8]
	bne	.Lq28BB4_34
@ %bb.36:                               @   in Loop: Header=BB4_35 Depth=3
	ldr	r0, [r1]
	ldr	r6, [r1, #4]
	cmp	r0, r6
	bhs	.Lq28BB4_38
@ %bb.37:                               @   in Loop: Header=BB4_35 Depth=3
	add	r6, r0, #1
	str	r6, [r1]
	strb	r4, [r0]
	ldr	r4, [r1, #8]
	cmp	r4, #255
	bne	.Lq28BB4_33
	b	.Lq28BB4_39
.Lq28BB4_38:                               @   in Loop: Header=BB4_35 Depth=3
	strb	r5, [r1, #16]
	cmp	r4, #255
	bne	.Lq28BB4_33
.Lq28BB4_39:                               @   in Loop: Header=BB4_35 Depth=3
	ldr	r0, [r1]
	ldr	r4, [r1, #4]
	cmp	r0, r4
	bhs	.Lq28BB4_32
@ %bb.40:                               @   in Loop: Header=BB4_35 Depth=3
	add	r4, r0, #1
	str	r4, [r1]
	strb	r8, [r0]
	b	.Lq28BB4_33
.Lq28BB4_41:                               @   in Loop: Header=BB4_44 Depth=2
	strb	r5, [r1, #16]
.Lq28BB4_42:                               @   in Loop: Header=BB4_44 Depth=2
	mov	r9, #0
	mov	r3, #0
	str	r9, [r1, #8]
.Lq28BB4_43:                               @   in Loop: Header=BB4_44 Depth=2
	sub	r7, r7, #1
	cmp	r7, #1
	bls	.Lq28BB4_50
.Lq28BB4_44:                               @   Parent Loop BB4_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r4, r7, #2
	add	r9, r9, #1
	cmp	r9, #8
	and	r4, r5, r2, lsr r4
	orr	r3, r4, r3, lsl #1
	str	r3, [r1, #8]
	bne	.Lq28BB4_43
@ %bb.45:                               @   in Loop: Header=BB4_44 Depth=2
	ldr	r4, [r1]
	ldr	r6, [r1, #4]
	cmp	r4, r6
	bhs	.Lq28BB4_47
@ %bb.46:                               @   in Loop: Header=BB4_44 Depth=2
	add	r6, r4, #1
	str	r6, [r1]
	strb	r3, [r4]
	ldr	r3, [r1, #8]
	cmp	r3, #255
	bne	.Lq28BB4_42
	b	.Lq28BB4_48
.Lq28BB4_47:                               @   in Loop: Header=BB4_44 Depth=2
	strb	r5, [r1, #16]
	cmp	r3, #255
	bne	.Lq28BB4_42
.Lq28BB4_48:                               @   in Loop: Header=BB4_44 Depth=2
	ldr	r3, [r1]
	ldr	r4, [r1, #4]
	cmp	r3, r4
	bhs	.Lq28BB4_41
@ %bb.49:                               @   in Loop: Header=BB4_44 Depth=2
	add	r4, r3, #1
	str	r4, [r1]
	strb	r8, [r3]
	b	.Lq28BB4_42
.Lq28BB4_50:                               @   in Loop: Header=BB4_25 Depth=1
	ldr	r2, [sp, #32]                   @ 4-byte Reload
	cmp	r11, #0
	mvn	r4, #0
	add	r2, r2, #1
	str	r2, [sp, #32]                   @ 4-byte Spill
	sub	r2, r11, #-2147483647
	bicmi	r11, r2, r4, lsl r0
	ldr	r0, [sp, #28]                   @ 4-byte Reload
	rsb	r2, r0, #33
	b	.Lq28BB4_54
.Lq28BB4_51:                               @   in Loop: Header=BB4_54 Depth=2
	strb	r5, [r1, #16]
.Lq28BB4_52:                               @   in Loop: Header=BB4_54 Depth=2
	mov	r9, #0
	mov	r3, #0
	str	r9, [r1, #12]
	str	r9, [r1, #8]
.Lq28BB4_53:                               @   in Loop: Header=BB4_54 Depth=2
	sub	r2, r2, #1
	cmp	r2, #1
	bls	.Lq28BB4_24
.Lq28BB4_54:                               @   Parent Loop BB4_25 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	sub	r0, r2, #2
	add	r9, r9, #1
	str	r9, [r1, #12]
	cmp	r9, #8
	and	r0, r5, r11, lsr r0
	orr	r3, r0, r3, lsl #1
	str	r3, [r1, #8]
	bne	.Lq28BB4_53
@ %bb.55:                               @   in Loop: Header=BB4_54 Depth=2
	ldr	r0, [r1]
	ldr	r4, [r1, #4]
	cmp	r0, r4
	bhs	.Lq28BB4_57
@ %bb.56:                               @   in Loop: Header=BB4_54 Depth=2
	add	r4, r0, #1
	str	r4, [r1]
	strb	r3, [r0]
	ldr	r3, [r1, #8]
	cmp	r3, #255
	bne	.Lq28BB4_52
	b	.Lq28BB4_58
.Lq28BB4_57:                               @   in Loop: Header=BB4_54 Depth=2
	strb	r5, [r1, #16]
	cmp	r3, #255
	bne	.Lq28BB4_52
.Lq28BB4_58:                               @   in Loop: Header=BB4_54 Depth=2
	ldr	r0, [r1]
	ldr	r3, [r1, #4]
	cmp	r0, r3
	bhs	.Lq28BB4_51
@ %bb.59:                               @   in Loop: Header=BB4_54 Depth=2
	add	r3, r0, #1
	str	r3, [r1]
	strb	r8, [r0]
	b	.Lq28BB4_52
.Lq28BB4_60:                               @   in Loop: Header=BB4_25 Depth=1
	add	r2, r2, #1
	add	r3, r3, #1
	cmp	r2, #64
	bne	.Lq28BB4_25
@ %bb.61:
	cmp	r3, #0
	beq	.Lq28BB4_73
@ %bb.62:
	ldr	r0, [sp, #24]                   @ 4-byte Reload
	ldrb	r2, [r0, r12, lsl #8]
	cmp	r2, #0
	beq	.Lq28BB4_73
@ %bb.63:
	ldr	r0, [sp, #20]                   @ 4-byte Reload
	add	r2, r2, #1
	ldr	r6, [r1, #8]
	mov	r3, #1
	add	r0, r0, r12, lsl #9
	ldr	r5, [r1, #12]
	mov	r7, #0
	ldrh	r0, [r0]
	b	.Lq28BB4_67
.Lq28BB4_64:                               @   in Loop: Header=BB4_67 Depth=1
	strb	r3, [r1, #16]
.Lq28BB4_65:                               @   in Loop: Header=BB4_67 Depth=1
	mov	r5, #0
	mov	r6, #0
	str	r5, [r1, #12]
	str	r5, [r1, #8]
.Lq28BB4_66:                               @   in Loop: Header=BB4_67 Depth=1
	sub	r2, r2, #1
	cmp	r2, #1
	bls	.Lq28BB4_73
.Lq28BB4_67:                               @ =>This Inner Loop Header: Depth=1
	sub	r4, r2, #2
	add	r5, r5, #1
	str	r5, [r1, #12]
	cmp	r5, #8
	and	r4, r3, r0, lsr r4
	orr	r6, r4, r6, lsl #1
	str	r6, [r1, #8]
	bne	.Lq28BB4_66
@ %bb.68:                               @   in Loop: Header=BB4_67 Depth=1
	ldr	r5, [r1]
	ldr	r4, [r1, #4]
	cmp	r5, r4
	bhs	.Lq28BB4_70
@ %bb.69:                               @   in Loop: Header=BB4_67 Depth=1
	add	r4, r5, #1
	str	r4, [r1]
	strb	r6, [r5]
	ldr	r6, [r1, #8]
	cmp	r6, #255
	bne	.Lq28BB4_65
	b	.Lq28BB4_71
.Lq28BB4_70:                               @   in Loop: Header=BB4_67 Depth=1
	strb	r3, [r1, #16]
	cmp	r6, #255
	bne	.Lq28BB4_65
.Lq28BB4_71:                               @   in Loop: Header=BB4_67 Depth=1
	ldr	r6, [r1]
	ldr	r5, [r1, #4]
	cmp	r6, r5
	bhs	.Lq28BB4_64
@ %bb.72:                               @   in Loop: Header=BB4_67 Depth=1
	add	r5, r6, #1
	str	r5, [r1]
	strb	r7, [r6]
	b	.Lq28BB4_65
.Lq28BB4_73:
	add	sp, sp, #36
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lq28BB4_74:
	sub	r0, r3, #-2147483647
	mvn	r2, #0
	cmp	r3, #0
	ldr	r6, [r1, #8]
	ldr	r5, [r1, #12]
	bicmi	r3, r0, r2, lsl r8
	rsb	r0, lr, #33
	mov	r2, #1
	mov	lr, #0
	b	.Lq28BB4_78
.Lq28BB4_75:                               @   in Loop: Header=BB4_78 Depth=1
	strb	r2, [r1, #16]
.Lq28BB4_76:                               @   in Loop: Header=BB4_78 Depth=1
	mov	r5, #0
	mov	r6, #0
	str	r5, [r1, #12]
	str	r5, [r1, #8]
.Lq28BB4_77:                               @   in Loop: Header=BB4_78 Depth=1
	sub	r0, r0, #1
	cmp	r0, #1
	bls	.Lq28BB4_23
.Lq28BB4_78:                               @ =>This Inner Loop Header: Depth=1
	sub	r4, r0, #2
	add	r5, r5, #1
	str	r5, [r1, #12]
	cmp	r5, #8
	and	r4, r2, r3, lsr r4
	orr	r6, r4, r6, lsl #1
	str	r6, [r1, #8]
	bne	.Lq28BB4_77
@ %bb.79:                               @   in Loop: Header=BB4_78 Depth=1
	ldr	r5, [r1]
	ldr	r4, [r1, #4]
	cmp	r5, r4
	bhs	.Lq28BB4_81
@ %bb.80:                               @   in Loop: Header=BB4_78 Depth=1
	add	r4, r5, #1
	str	r4, [r1]
	strb	r6, [r5]
	ldr	r6, [r1, #8]
	cmp	r6, #255
	bne	.Lq28BB4_76
	b	.Lq28BB4_82
.Lq28BB4_81:                               @   in Loop: Header=BB4_78 Depth=1
	strb	r2, [r1, #16]
	cmp	r6, #255
	bne	.Lq28BB4_76
.Lq28BB4_82:                               @   in Loop: Header=BB4_78 Depth=1
	ldr	r6, [r1]
	ldr	r5, [r1, #4]
	cmp	r6, r5
	bhs	.Lq28BB4_75
@ %bb.83:                               @   in Loop: Header=BB4_78 Depth=1
	add	r5, r6, #1
	str	r5, [r1]
	strb	lr, [r6]
	b	.Lq28BB4_76
.Lq28func_end4:
	.size	encode_block, .Lq28func_end4-encode_block
                                        @ -- End function
	.type	STD_QL,%object                  @ @STD_QL
    .p2align 4                          @ 原来的只读常量段，并进 .text
STD_QL:
	.ascii	"\020\013\n\020\030(3=\f\f\016\023\032:<7\016\r\020\030(9E8\016\021\026\0353WP>\022\026%8DmgM\030#7@Qhq\\1@NWgyxeH\\_bpdgc"
	.size	STD_QL, 64

	.type	STD_QC,%object                  @ @STD_QC
STD_QC:
	.ascii	"\021\022\030/cccc\022\025\032Bcccc\030\0328ccccc/Bcccccccccccccccccccccccccccccccccccccc"
	.size	STD_QC, 64

	.type	DC_L_BITS,%object               @ @DC_L_BITS
DC_L_BITS:
	.asciz	"\000\000\001\005\001\001\001\001\001\001\000\000\000\000\000\000"
	.size	DC_L_BITS, 17

	.type	DC_VALS,%object                 @ @DC_VALS
DC_VALS:
	.ascii	"\000\001\002\003\004\005\006\007\b\t\n\013"
	.size	DC_VALS, 12

	.type	AC_L_BITS,%object               @ @AC_L_BITS
AC_L_BITS:
	.ascii	"\000\000\002\001\003\003\002\004\003\005\005\004\004\000\000\001}"
	.size	AC_L_BITS, 17

	.type	AC_L_VALS,%object               @ @AC_L_VALS
AC_L_VALS:
	.ascii	"\001\002\003\000\004\021\005\022!1A\006\023Qa\007\"q\0242\201\221\241\b#B\261\301\025R\321\360$3br\202\t\n\026\027\030\031\032%&'()*456789:CDEFGHIJSTUVWXYZcdefghijstuvwxyz\203\204\205\206\207\210\211\212\222\223\224\225\226\227\230\231\232\242\243\244\245\246\247\250\251\252\262\263\264\265\266\267\270\271\272\302\303\304\305\306\307\310\311\312\322\323\324\325\326\327\330\331\332\341\342\343\344\345\346\347\350\351\352\361\362\363\364\365\366\367\370\371\372"
	.size	AC_L_VALS, 162

	.type	DC_C_BITS,%object               @ @DC_C_BITS
DC_C_BITS:
	.asciz	"\000\000\003\001\001\001\001\001\001\001\001\001\000\000\000\000"
	.size	DC_C_BITS, 17

	.type	AC_C_BITS,%object               @ @AC_C_BITS
AC_C_BITS:
	.ascii	"\000\000\002\001\002\004\004\003\004\007\005\004\004\000\001\002w"
	.size	AC_C_BITS, 17

	.type	AC_C_VALS,%object               @ @AC_C_VALS
AC_C_VALS:
	.ascii	"\000\001\002\003\021\004\005!1\006\022AQ\007aq\023\"2\201\b\024B\221\241\261\301\t#3R\360\025br\321\n\026$4\341%\361\027\030\031\032&'()*56789:CDEFGHIJSTUVWXYZcdefghijstuvwxyz\202\203\204\205\206\207\210\211\212\222\223\224\225\226\227\230\231\232\242\243\244\245\246\247\250\251\252\262\263\264\265\266\267\270\271\272\302\303\304\305\306\307\310\311\312\322\323\324\325\326\327\330\331\332\342\343\344\345\346\347\350\351\352\362\363\364\365\366\367\370\371\372"
	.size	AC_C_VALS, 162

	.type	write_headers.JFIF,%object      @ @write_headers.JFIF
write_headers.JFIF:
	.asciz	"JFIF\000\001\001\000\000\001\000\001\000"
	.size	write_headers.JFIF, 14

	.type	ZZ422,%object                   @ @ZZ422
ZZ422:
	.ascii	"\000\001\b\020\t\002\003\n\021\030 \031\022\013\004\005\f\023\032!(0)\"\033\024\r\006\007\016\025\034#*1892+$\035\026\017\027\036%,3:;4-&\037'.5<=6/7>?"
	.size	ZZ422, 64

