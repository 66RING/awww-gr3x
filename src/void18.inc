@ 由 tools/build_c18.py 从 src/void18.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	rec_ent_ok                      @ -- Begin function rec_ent_ok
	.p2align	2
	.type	rec_ent_ok,%function
rec_ent_ok:                             @ @rec_ent_ok
@ %bb.0:
	ubfx	r12, r0, #16, #8
	mvn	r3, #99
	cmp	r0, #67108864
	mov	r2, #0
	add	r3, r3, r12, lsl #2
	movwlo	r2, #1
	cmp	r3, #900
	mov	r3, #0
	bfc	r0, #14, #18
	movwlo	r3, #1
	and	r2, r2, r3
	cmp	r0, #0
	mov	r3, r0
	mov	r1, #0
	movwne	r3, #1
	and	r2, r3, r2
	movw	r3, #10000
	cmp	r0, r3
	movwlo	r1, #1
	and	r0, r2, r1
	bx	lr
.Lv18func_end0:
	.size	rec_ent_ok, .Lv18func_end0-rec_ent_ok
                                        @ -- End function
	.globl	rec_ok                          @ -- Begin function rec_ok
	.p2align	2
	.type	rec_ok,%function
rec_ok:                                 @ @rec_ok
@ %bb.0:
	mov	r2, r0
	mov	r0, #0
	cmp	r2, #0
	bxeq	lr
.Lv18BB1_1:
	ands	r3, r2, #3
	ldreq	r3, [r2]
	cmpeq	r3, r1
	beq	.Lv18BB1_3
.Lv18BB1_2:
	bx	lr
.Lv18BB1_3:
	ldr	r1, [r2, #8]
	cmp	r1, #36
	ldrls	r3, [r2, #16]
	cmpls	r3, r1
	bhi	.Lv18BB1_2
@ %bb.4:
	push	{r4, r5, r11, lr}
	ldr	r12, [r2, #164]
	movw	r0, #24
	movw	lr, #403
	movt	r0, #16727
	mov	r3, #0
	movt	lr, #256
.Lv18BB1_5:                                @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r2, r3, lsl #2]
	eor	r4, r4, r0
	mla	r0, r4, lr, r3
	add	r3, r3, #1
	cmp	r3, #41
	bne	.Lv18BB1_5
@ %bb.6:
	movw	r0, #65133
	movt	r0, #65279
	mla	r0, r4, r0, r12
	add	r5, r0, #1
	mov	r0, #0
	cmp	r5, r3
	bne	.Lv18BB1_16
@ %bb.7:
	cmp	r1, #0
	beq	.Lv18BB1_15
@ %bb.8:
	movw	r12, #64536
	add	r2, r2, #20
	movt	r12, #65535
	movw	lr, #10000
.Lv18BB1_9:                                @ =>This Inner Loop Header: Depth=1
	ldr	r5, [r2], #4
	mov	r3, r5
	ubfx	r4, r5, #16, #8
	bfc	r3, #14, #18
	cmp	r3, #0
	beq	.Lv18BB1_16
@ %bb.10:                               @   in Loop: Header=BB1_9 Depth=1
	cmn	r5, #-67108863
	bhi	.Lv18BB1_16
@ %bb.11:                               @   in Loop: Header=BB1_9 Depth=1
	add	r4, r12, r4, lsl #2
	cmn	r4, #900
	blo	.Lv18BB1_16
@ %bb.12:                               @   in Loop: Header=BB1_9 Depth=1
	cmp	r3, lr
	bhs	.Lv18BB1_16
@ %bb.13:                               @   in Loop: Header=BB1_9 Depth=1
	subs	r1, r1, #1
	bne	.Lv18BB1_9
@ %bb.14:
	mov	r0, #1
	pop	{r4, r5, r11, lr}
	bx	lr
.Lv18BB1_15:
	mov	r0, #1
.Lv18BB1_16:
	pop	{r4, r5, r11, lr}
	bx	lr
.Lv18func_end1:
	.size	rec_ok, .Lv18func_end1-rec_ok
                                        @ -- End function
	.globl	rec_seal                        @ -- Begin function rec_seal
	.p2align	2
	.type	rec_seal,%function
rec_seal:                               @ @rec_seal
@ %bb.0:
	movw	r3, #24
	movw	r12, #403
	movt	r3, #16727
	mov	r1, #0
	movt	r12, #256
.Lv18BB2_1:                                @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r0, r1, lsl #2]
	eor	r2, r2, r3
	mla	r3, r2, r12, r1
	add	r1, r1, #1
	cmp	r1, #41
	bne	.Lv18BB2_1
@ %bb.2:
	mla	r1, r2, r12, r1
	sub	r1, r1, #1
	str	r1, [r0, #164]
	bx	lr
.Lv18func_end2:
	.size	rec_seal, .Lv18func_end2-rec_seal
                                        @ -- End function
	.globl	rec_init                        @ -- Begin function rec_init
	.p2align	2
	.type	rec_init,%function
rec_init:                               @ @rec_init
@ %bb.0:
	push	{r11, lr}
	str	r1, [r0, #4]
	movw	r1, #18515
	mov	r12, r2
	movt	r1, #14385
	mov	r3, #0
	str	r1, [r0]
	bfc	r12, #14, #18
	movw	r1, #9999
	str	r3, [r0, #164]
	cmp	r12, r1
	str	r3, [r0, #160]
	bic	lr, r2, #-67108864
	str	r3, [r0, #156]
	movwhi	lr, #0
	str	r3, [r0, #152]
	str	r3, [r0, #148]
	str	r3, [r0, #144]
	str	r3, [r0, #140]
	str	r3, [r0, #136]
	str	r3, [r0, #132]
	str	r3, [r0, #128]
	str	r3, [r0, #124]
	str	r3, [r0, #120]
	str	r3, [r0, #116]
	str	r3, [r0, #112]
	str	r3, [r0, #108]
	str	r3, [r0, #104]
	str	r3, [r0, #100]
	str	r3, [r0, #96]
	str	r3, [r0, #92]
	str	r3, [r0, #88]
	str	r3, [r0, #84]
	str	r3, [r0, #80]
	str	r3, [r0, #76]
	str	r3, [r0, #72]
	str	r3, [r0, #68]
	str	r3, [r0, #64]
	str	r3, [r0, #60]
	str	r3, [r0, #56]
	str	r3, [r0, #52]
	str	r3, [r0, #48]
	str	r3, [r0, #44]
	str	r3, [r0, #40]
	str	r3, [r0, #36]
	str	r3, [r0, #32]
	str	r3, [r0, #28]
	str	r3, [r0, #24]
	str	r3, [r0, #20]
	str	r3, [r0, #16]
	str	r3, [r0, #8]
	ubfx	r1, r2, #16, #8
	movw	r2, #64536
	movt	r2, #65535
	add	r1, r2, r1, lsl #2
	cmn	r1, #900
	movw	r2, #24
	movwlo	lr, #0
	cmp	r12, #0
	moveq	lr, r12
	movw	r12, #403
	movt	r2, #16727
	movt	r12, #256
	str	lr, [r0, #12]
.Lv18BB3_1:                                @ =>This Inner Loop Header: Depth=1
	ldr	r1, [r0, r3, lsl #2]
	eor	r1, r1, r2
	mla	r2, r1, r12, r3
	add	r3, r3, #1
	cmp	r3, #41
	bne	.Lv18BB3_1
@ %bb.2:
	mla	r1, r1, r12, r3
	sub	r1, r1, #1
	str	r1, [r0, #164]
	pop	{r11, pc}
.Lv18func_end3:
	.size	rec_init, .Lv18func_end3-rec_init
                                        @ -- End function
	.globl	rec_add                         @ -- Begin function rec_add
	.p2align	2
	.type	rec_add,%function
rec_add:                                @ @rec_add
@ %bb.0:
	mov	r2, #0
	cmp	r0, #0
	beq	.Lv18BB4_5
@ %bb.1:
	ands	r3, r0, #3
	bne	.Lv18BB4_5
@ %bb.2:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #4
	ldr	r3, [r0]
	movw	r7, #18515
	movt	r7, #14385
	cmp	r3, r7
	bne	.Lv18BB4_4
@ %bb.3:
	ldr	lr, [r0, #8]
	cmp	lr, #36
	ldrls	r3, [r0, #16]
	cmpls	r3, lr
	bls	.Lv18BB4_6
.Lv18BB4_4:
	add	sp, sp, #4
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
.Lv18BB4_5:
	mov	r0, r2
	bx	lr
.Lv18BB4_6:
	movw	r12, #24
	ldr	r2, [r0, #164]
	movw	r3, #403
	movt	r12, #16727
	mov	r4, #0
	movt	r3, #256
	mov	r5, r12
.Lv18BB4_7:                                @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r0, r4, lsl #2]
	eor	r6, r6, r5
	mla	r5, r6, r3, r4
	add	r4, r4, #1
	cmp	r4, #41
	bne	.Lv18BB4_7
@ %bb.8:
	movw	r5, #65133
	movt	r5, #65279
	mla	r2, r6, r5, r2
	add	r5, r2, #1
	mov	r2, #0
	cmp	r5, r4
	bne	.Lv18BB4_4
@ %bb.9:
	movw	r9, #64636
	add	r4, r0, #20
	movt	r9, #65535
	cmp	lr, #0
	str	r4, [sp]                        @ 4-byte Spill
	beq	.Lv18BB4_16
@ %bb.10:
	movw	r10, #64536
	movw	r11, #9999
	movt	r10, #65535
	ldr	r4, [sp]                        @ 4-byte Reload
	mov	r5, lr
.Lv18BB4_11:                               @ =>This Inner Loop Header: Depth=1
	ldr	r8, [r4], #4
	mov	r6, r8
	ubfx	r7, r8, #16, #8
	bfc	r6, #14, #18
	cmp	r6, #0
	beq	.Lv18BB4_4
@ %bb.12:                               @   in Loop: Header=BB4_11 Depth=1
	cmn	r8, #-67108863
	bhi	.Lv18BB4_4
@ %bb.13:                               @   in Loop: Header=BB4_11 Depth=1
	add	r7, r10, r7, lsl #2
	cmp	r7, r9
	blo	.Lv18BB4_4
@ %bb.14:                               @   in Loop: Header=BB4_11 Depth=1
	cmp	r6, r11
	bhi	.Lv18BB4_4
@ %bb.15:                               @   in Loop: Header=BB4_11 Depth=1
	subs	r5, r5, #1
	bne	.Lv18BB4_11
.Lv18BB4_16:
	mov	r4, r1
	ubfx	r5, r1, #16, #8
	bfc	r4, #14, #18
	cmp	r4, #0
	beq	.Lv18BB4_4
@ %bb.17:
	movw	r6, #64536
	movt	r6, #65535
	add	r5, r6, r5, lsl #2
	cmp	r5, r9
	blo	.Lv18BB4_4
@ %bb.18:
	movw	r5, #9999
	cmp	r4, r5
	bhi	.Lv18BB4_4
@ %bb.19:
	ldr	r4, [r0, #12]
	cmp	r4, #0
	beq	.Lv18BB4_21
@ %bb.20:
	bic	r4, r4, #-16777216
	bic	r5, r1, #-16777216
	cmp	r5, r4
	bls	.Lv18BB4_4
.Lv18BB4_21:
	bic	r1, r1, #-67108864
	cmp	lr, #0
	beq	.Lv18BB4_26
@ %bb.22:
	mov	r2, #0
	mov	r4, #0
	ldr	r6, [sp]                        @ 4-byte Reload
.Lv18BB4_23:                               @ =>This Inner Loop Header: Depth=1
	ldr	r5, [r6, r4, lsl #2]
	cmp	r5, r1
	beq	.Lv18BB4_4
@ %bb.24:                               @   in Loop: Header=BB4_23 Depth=1
	add	r4, r4, #1
	cmp	lr, r4
	bne	.Lv18BB4_23
@ %bb.25:
	cmp	lr, #36
	beq	.Lv18BB4_4
.Lv18BB4_26:
	add	r2, lr, #1
	str	r2, [r0, #8]
	add	r2, r0, lr, lsl #2
	str	r1, [r2, #20]
	mov	r1, #0
.Lv18BB4_27:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r0, r1, lsl #2]
	eor	r2, r2, r12
	mla	r12, r2, r3, r1
	add	r1, r1, #1
	cmp	r1, #41
	bne	.Lv18BB4_27
@ %bb.28:
	mla	r1, r2, r3, r1
	mov	r2, #1
	sub	r1, r1, #1
	str	r1, [r0, #164]
	b	.Lv18BB4_4
.Lv18func_end4:
	.size	rec_add, .Lv18func_end4-rec_add
                                        @ -- End function
	.globl	rec_to_void                     @ -- Begin function rec_to_void
	.p2align	2
	.type	rec_to_void,%function
rec_to_void:                            @ @rec_to_void
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r11, lr}
	mov	lr, #0
	cmp	r0, #0
	beq	.Lv18BB5_4
@ %bb.1:
	ands	r2, r0, #3
	bne	.Lv18BB5_4
@ %bb.2:
	ldr	r2, [r0]
	movw	r3, #18515
	movt	r3, #14385
	cmp	r2, r3
	bne	.Lv18BB5_4
@ %bb.3:
	ldr	r2, [r0, #8]
	cmp	r2, #36
	ldrls	r3, [r0, #16]
	cmpls	r3, r2
	bls	.Lv18BB5_5
.Lv18BB5_4:
	mov	r0, lr
	pop	{r4, r5, r6, r7, r8, r9, r11, pc}
.Lv18BB5_5:
	movw	r7, #24
	ldr	r6, [r0, #164]
	movw	r12, #403
	movt	r7, #16727
	mov	r4, #0
	movt	r12, #256
	mov	r3, r7
.Lv18BB5_6:                                @ =>This Inner Loop Header: Depth=1
	ldr	r5, [r0, r4, lsl #2]
	eor	r5, r5, r3
	mla	r3, r5, r12, r4
	add	r4, r4, #1
	cmp	r4, #41
	bne	.Lv18BB5_6
@ %bb.7:
	movw	r3, #65133
	mov	lr, #0
	movt	r3, #65279
	mla	r3, r5, r3, r6
	add	r3, r3, #1
	cmp	r3, r4
	bne	.Lv18BB5_4
@ %bb.8:
	cmp	r2, #0
	beq	.Lv18BB5_15
@ %bb.9:
	movw	r8, #64536
	add	r4, r0, #20
	movt	r8, #65535
	movw	r9, #9999
.Lv18BB5_10:                               @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r4], #4
	mov	r3, r6
	ubfx	r5, r6, #16, #8
	bfc	r3, #14, #18
	cmp	r3, #0
	beq	.Lv18BB5_4
@ %bb.11:                               @   in Loop: Header=BB5_10 Depth=1
	cmn	r6, #-67108863
	bhi	.Lv18BB5_4
@ %bb.12:                               @   in Loop: Header=BB5_10 Depth=1
	add	r5, r8, r5, lsl #2
	cmn	r5, #900
	blo	.Lv18BB5_4
@ %bb.13:                               @   in Loop: Header=BB5_10 Depth=1
	cmp	r3, r9
	bhi	.Lv18BB5_4
@ %bb.14:                               @   in Loop: Header=BB5_10 Depth=1
	subs	r2, r2, #1
	bne	.Lv18BB5_10
.Lv18BB5_15:
	str	r1, [r0, #12]
	movw	r1, #17494
	mov	r2, #0
	movt	r1, #14385
	str	r2, [r0, #16]
	str	r1, [r0]
.Lv18BB5_16:                               @ =>This Inner Loop Header: Depth=1
	ldr	r1, [r0, r2, lsl #2]
	eor	r1, r1, r7
	mla	r7, r1, r12, r2
	add	r2, r2, #1
	cmp	r2, #41
	bne	.Lv18BB5_16
@ %bb.17:
	mla	r1, r1, r12, r2
	mov	lr, #1
	sub	r1, r1, #1
	str	r1, [r0, #164]
	mov	r0, lr
	pop	{r4, r5, r6, r7, r8, r9, r11, pc}
.Lv18func_end5:
	.size	rec_to_void, .Lv18func_end5-rec_to_void
                                        @ -- End function
	.globl	rec_next                        @ -- Begin function rec_next
	.p2align	2
	.type	rec_next,%function
rec_next:                               @ @rec_next
@ %bb.0:
	mov	r1, r0
	mov	r0, #0
	cmp	r1, #0
	beq	.Lv18BB6_5
@ %bb.1:
	ands	r2, r1, #3
	bxne	lr
.Lv18BB6_2:
	ldr	r2, [r1]
	movw	r3, #17494
	movt	r3, #14385
	cmp	r2, r3
	bne	.Lv18BB6_5
@ %bb.3:
	push	{r4, r5, r6, r7, r8, r9, r10, lr}
	ldr	lr, [r1, #8]
	cmp	lr, #36
	ldrls	r12, [r1, #16]
	cmpls	r12, lr
	bls	.Lv18BB6_6
.Lv18BB6_4:
	pop	{r4, r5, r6, r7, r8, r9, r10, lr}
.Lv18BB6_5:
	bx	lr
.Lv18BB6_6:
	movw	r3, #24
	ldr	r0, [r1, #164]
	movw	r10, #403
	movt	r3, #16727
	mov	r4, #0
	movt	r10, #256
	mov	r5, r3
.Lv18BB6_7:                                @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r1, r4, lsl #2]
	eor	r6, r2, r5
	mla	r5, r6, r10, r4
	add	r4, r4, #1
	cmp	r4, #41
	bne	.Lv18BB6_7
@ %bb.8:
	movw	r2, #65133
	movt	r2, #65279
	mla	r0, r6, r2, r0
	add	r2, r0, #1
	mov	r0, #0
	cmp	r2, r4
	bne	.Lv18BB6_4
@ %bb.9:
	cmp	lr, #0
	beq	.Lv18BB6_16
@ %bb.10:
	movw	r8, #64536
	add	r4, r1, #20
	movt	r8, #65535
	movw	r9, #9999
	mov	r7, lr
.Lv18BB6_11:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r4], #4
	mov	r5, r2
	ubfx	r6, r2, #16, #8
	bfc	r5, #14, #18
	cmp	r5, #0
	beq	.Lv18BB6_4
@ %bb.12:                               @   in Loop: Header=BB6_11 Depth=1
	cmn	r2, #-67108863
	bhi	.Lv18BB6_4
@ %bb.13:                               @   in Loop: Header=BB6_11 Depth=1
	add	r2, r8, r6, lsl #2
	cmn	r2, #900
	blo	.Lv18BB6_4
@ %bb.14:                               @   in Loop: Header=BB6_11 Depth=1
	cmp	r5, r9
	bhi	.Lv18BB6_4
@ %bb.15:                               @   in Loop: Header=BB6_11 Depth=1
	subs	r7, r7, #1
	bne	.Lv18BB6_11
.Lv18BB6_16:
	cmp	r12, lr
	bhs	.Lv18BB6_4
@ %bb.17:
	add	r0, r1, r12, lsl #2
	mov	r7, #0
	add	r2, r12, #1
	ldr	r0, [r0, #20]
	str	r2, [r1, #16]
.Lv18BB6_18:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r1, r7, lsl #2]
	eor	r6, r2, r3
	mla	r3, r6, r10, r7
	add	r7, r7, #1
	cmp	r7, #41
	bne	.Lv18BB6_18
@ %bb.19:
	mla	r2, r6, r10, r7
	sub	r2, r2, #1
	str	r2, [r1, #164]
	b	.Lv18BB6_4
.Lv18func_end6:
	.size	rec_next, .Lv18func_end6-rec_next
                                        @ -- End function
	.globl	rec_finish                      @ -- Begin function rec_finish
	.p2align	2
	.type	rec_finish,%function
rec_finish:                             @ @rec_finish
@ %bb.0:
	cmp	r0, #0
	beq	.Lv18BB7_4
@ %bb.1:
	ands	r1, r0, #3
	bxne	lr
.Lv18BB7_2:
	ldr	r1, [r0]
	movw	r2, #17494
	movt	r2, #14385
	cmp	r1, r2
	bne	.Lv18BB7_4
@ %bb.3:
	ldr	r12, [r0, #8]
	cmp	r12, #36
	ldrls	r1, [r0, #16]
	cmpls	r1, r12
	bls	.Lv18BB7_5
.Lv18BB7_4:
	bx	lr
.Lv18BB7_5:
	push	{r4, r5, r6, r7, r8, lr}
	movw	r7, #24
	ldr	r5, [r0, #164]
	movw	r1, #403
	movt	r7, #16727
	mov	r3, #0
	movt	r1, #256
	mov	r2, r7
.Lv18BB7_6:                                @ =>This Inner Loop Header: Depth=1
	ldr	r6, [r0, r3, lsl #2]
	eor	r6, r6, r2
	mla	r2, r6, r1, r3
	add	r3, r3, #1
	cmp	r3, #41
	bne	.Lv18BB7_6
@ %bb.7:
	movw	r2, #65133
	movt	r2, #65279
	mla	r2, r6, r2, r5
	add	r2, r2, #1
	cmp	r2, r3
	bne	.Lv18BB7_18
@ %bb.8:
	cmp	r12, #0
	beq	.Lv18BB7_15
@ %bb.9:
	movw	lr, #64536
	add	r3, r0, #20
	movt	lr, #65535
	movw	r8, #9999
	mov	r5, r12
.Lv18BB7_10:                               @ =>This Inner Loop Header: Depth=1
	ldr	r4, [r3], #4
	mov	r6, r4
	ubfx	r2, r4, #16, #8
	bfc	r6, #14, #18
	cmp	r6, #0
	beq	.Lv18BB7_18
@ %bb.11:                               @   in Loop: Header=BB7_10 Depth=1
	cmn	r4, #-67108863
	bhi	.Lv18BB7_18
@ %bb.12:                               @   in Loop: Header=BB7_10 Depth=1
	add	r2, lr, r2, lsl #2
	cmn	r2, #900
	blo	.Lv18BB7_18
@ %bb.13:                               @   in Loop: Header=BB7_10 Depth=1
	cmp	r6, r8
	bhi	.Lv18BB7_18
@ %bb.14:                               @   in Loop: Header=BB7_10 Depth=1
	subs	r5, r5, #1
	bne	.Lv18BB7_10
.Lv18BB7_15:
	mov	r3, #0
	str	r12, [r0, #16]
.Lv18BB7_16:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [r0, r3, lsl #2]
	eor	r2, r2, r7
	mla	r7, r2, r1, r3
	add	r3, r3, #1
	cmp	r3, #41
	bne	.Lv18BB7_16
@ %bb.17:
	mla	r1, r2, r1, r3
	sub	r1, r1, #1
	str	r1, [r0, #164]
.Lv18BB7_18:
	pop	{r4, r5, r6, r7, r8, lr}
	bx	lr
.Lv18func_end7:
	.size	rec_finish, .Lv18func_end7-rec_finish
                                        @ -- End function
	.globl	rec_serial                      @ -- Begin function rec_serial
	.p2align	2
	.type	rec_serial,%function
rec_serial:                             @ @rec_serial
@ %bb.0:
	movw	r2, #31153
	movw	r3, #15469
	movt	r2, #40503
	movt	r3, #11291
	mul	r2, r0, r2
	movw	r0, #31765
	movt	r0, #32586
	add	r1, r1, r0
	eor	r0, r1, r2
	cmp	r2, r1
	eor	r0, r0, r0, lsr #15
	mul	r0, r0, r3
	movw	r3, #11577
	movt	r3, #10618
	eor	r0, r0, r0, lsr #12
	mul	r0, r0, r3
	eor	r0, r0, r0, lsr #15
	movweq	r0, #1
	bx	lr
.Lv18func_end8:
	.size	rec_serial, .Lv18func_end8-rec_serial
                                        @ -- End function
