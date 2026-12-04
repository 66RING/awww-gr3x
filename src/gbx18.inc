@ 由 tools/build_c13.py 从 src/gbx18.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	gbx_bytes                       @ -- Begin function gbx_bytes
	.p2align	2
	.type	gbx_bytes,%function
gbx_bytes:                              @ @gbx_bytes
@ %bb.0:
	movw	r0, #1212
	bx	lr
.Lx12func_end0:
	.size	gbx_bytes, .Lx12func_end0-gbx_bytes
                                        @ -- End function
	.globl	gbx_is_jpg                      @ -- Begin function gbx_is_jpg
	.p2align	2
	.type	gbx_is_jpg,%function
gbx_is_jpg:                             @ @gbx_is_jpg
@ %bb.0:
	cmp	r1, #0
	beq	.Lx12BB1_4
@ %bb.1:
	mov	r2, #0
.Lx12BB1_2:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r3, [r0, r2]
	cmp	r3, #0
	beq	.Lx12BB1_6
@ %bb.3:                                @   in Loop: Header=BB1_2 Depth=1
	add	r2, r2, #1
	cmp	r1, r2
	bne	.Lx12BB1_2
.Lx12BB1_4:
	mov	r0, #0
.Lx12BB1_5:
	bx	lr
.Lx12BB1_6:
	mov	r3, r0
	mov	r0, #0
	cmp	r2, #5
	blo	.Lx12BB1_5
@ %bb.7:
	cmp	r2, r1
	bhs	.Lx12BB1_5
@ %bb.8:
	ldrb	r1, [r3]
	cmp	r1, #46
	beq	.Lx12BB1_5
@ %bb.9:
	add	r12, r3, r2
	ldrb	r3, [r12, #-4]
	sub	r0, r3, #65
	cmp	r0, #26
	addlo	r3, r3, #32
	cmp	r3, #46
	bne	.Lx12BB1_13
@ %bb.10:
	ldrb	r0, [r12, #-3]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	cmp	r0, #106
	bne	.Lx12BB1_13
@ %bb.11:
	ldrb	r0, [r12, #-2]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	cmp	r0, #112
	bne	.Lx12BB1_13
@ %bb.12:
	ldrb	r0, [r12, #-1]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	orr	r1, r0, #2
	mov	r0, #1
	cmp	r1, #103
	bxeq	lr
.Lx12BB1_13:
	cmp	r2, #5
	beq	.Lx12BB1_4
@ %bb.14:
	ldrb	r0, [r12, #-5]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	cmp	r3, #106
	cmpeq	r0, #46
	bne	.Lx12BB1_4
@ %bb.15:
	ldrb	r0, [r12, #-3]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	cmp	r0, #112
	bne	.Lx12BB1_4
@ %bb.16:
	ldrb	r0, [r12, #-2]
	sub	r1, r0, #65
	cmp	r1, #26
	addlo	r0, r0, #32
	cmp	r0, #101
	bne	.Lx12BB1_4
@ %bb.17:
	ldrb	r1, [r12, #-1]
	sub	r0, r1, #65
	cmp	r0, #26
	mov	r0, #1
	addlo	r1, r1, #32
	cmp	r1, #103
	movne	r0, #0
	bx	lr
.Lx12func_end1:
	.size	gbx_is_jpg, .Lx12func_end1-gbx_is_jpg
                                        @ -- End function
	.globl	gbx_is_dir                      @ -- Begin function gbx_is_dir
	.p2align	2
	.type	gbx_is_dir,%function
gbx_is_dir:                             @ @gbx_is_dir
@ %bb.0:
	cmp	r1, #0
	beq	.Lx12BB2_21
@ %bb.1:
	mov	r2, #0
.Lx12BB2_2:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r3, [r0, r2]
	cmp	r3, #0
	beq	.Lx12BB2_5
@ %bb.3:                                @   in Loop: Header=BB2_2 Depth=1
	add	r2, r2, #1
	cmp	r1, r2
	bne	.Lx12BB2_2
@ %bb.4:
	mov	r2, r1
.Lx12BB2_5:
	cmp	r2, #8
	bne	.Lx12BB2_21
@ %bb.6:
	ldrb	r1, [r0]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #97
	bne	.Lx12BB2_21
@ %bb.7:
	ldrb	r1, [r0, #1]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_14
@ %bb.8:
	ldrb	r1, [r0, #2]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_14
@ %bb.9:
	ldrb	r1, [r0, #3]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_14
@ %bb.10:
	ldrb	r1, [r0, #4]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #95
	bne	.Lx12BB2_14
@ %bb.11:
	ldrb	r1, [r0, #5]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #115
	bne	.Lx12BB2_14
@ %bb.12:
	ldrb	r1, [r0, #6]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #126
	bne	.Lx12BB2_14
@ %bb.13:
	ldrb	r1, [r0, #7]
	sub	r2, r1, #49
	mov	r1, #1
	cmp	r2, #9
	blo	.Lx12BB2_22
.Lx12BB2_14:
	ldrb	r1, [r0, #1]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_21
@ %bb.15:
	ldrb	r1, [r0, #2]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_21
@ %bb.16:
	ldrb	r1, [r0, #3]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #119
	bne	.Lx12BB2_21
@ %bb.17:
	ldrb	r1, [r0, #4]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #115
	bne	.Lx12BB2_21
@ %bb.18:
	ldrb	r1, [r0, #5]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #104
	bne	.Lx12BB2_21
@ %bb.19:
	ldrb	r1, [r0, #6]
	sub	r2, r1, #65
	cmp	r2, #26
	addlo	r1, r1, #32
	cmp	r1, #117
	bne	.Lx12BB2_21
@ %bb.20:
	ldrb	r0, [r0, #7]
	sub	r1, r0, #65
	cmp	r1, #26
	mov	r1, #1
	addlo	r0, r0, #32
	cmp	r0, #116
	movne	r1, #0
	mov	r0, r1
	bx	lr
.Lx12BB2_21:
	mov	r1, #0
.Lx12BB2_22:
	mov	r0, r1
	bx	lr
.Lx12func_end2:
	.size	gbx_is_dir, .Lx12func_end2-gbx_is_dir
                                        @ -- End function
	.globl	gbx_clear                       @ -- Begin function gbx_clear
	.p2align	2
	.type	gbx_clear,%function
gbx_clear:                              @ @gbx_clear
@ %bb.0:
	movw	r1, #64324
	mov	r2, #0
	movt	r1, #65535
.Lx12BB3_1:                                @ =>This Inner Loop Header: Depth=1
	add	r3, r0, r1
	adds	r1, r1, #1
	strb	r2, [r3, #1212]
	blo	.Lx12BB3_1
@ %bb.2:
	movw	r1, #16967
	movt	r1, #12617
	str	r1, [r0]
	bx	lr
.Lx12func_end3:
	.size	gbx_clear, .Lx12func_end3-gbx_clear
                                        @ -- End function
	.globl	gbx_valid                       @ -- Begin function gbx_valid
	.p2align	2
	.type	gbx_valid,%function
gbx_valid:                              @ @gbx_valid
@ %bb.0:
	mov	r2, r0
	movw	r3, #1212
	mov	r0, #0
	cmp	r1, r3
	bxne	lr
.Lx12BB4_1:
	ldr	r1, [r2]
	movw	r3, #16967
	movt	r3, #12617
	cmp	r1, r3
	bne	.Lx12BB4_4
@ %bb.2:
	push	{r11, lr}
	ldr	lr, [r2, #4]
	cmp	lr, #20
	ldrls	r3, [r2, #8]
	cmpls	r3, #20
	bls	.Lx12BB4_5
.Lx12BB4_3:
	pop	{r11, lr}
.Lx12BB4_4:
	bx	lr
.Lx12BB4_5:
	cmp	lr, #0
	beq	.Lx12BB4_13
@ %bb.6:
	add	r2, r2, #63
	mov	r12, #1
	mov	r3, #0
.Lx12BB4_7:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r0, [r2, #5]
	sub	r1, r0, #21
	cmn	r1, #20
	blo	.Lx12BB4_12
@ %bb.8:                                @   in Loop: Header=BB4_7 Depth=1
	tst	r3, r12, lsl r0
	bne	.Lx12BB4_12
@ %bb.9:                                @   in Loop: Header=BB4_7 Depth=1
	ldrb	r1, [r2]
	cmp	r1, #0
	bne	.Lx12BB4_12
@ %bb.10:                               @   in Loop: Header=BB4_7 Depth=1
	ldrb	r1, [r2, #6]
	cmp	r1, #1
	bhi	.Lx12BB4_12
@ %bb.11:                               @   in Loop: Header=BB4_7 Depth=1
	lsl	r0, r12, r0
	orr	r3, r0, r3
	add	r2, r2, #60
	subs	lr, lr, #1
	mov	r0, #1
	bne	.Lx12BB4_7
	b	.Lx12BB4_3
.Lx12BB4_12:
	mov	r0, #0
	b	.Lx12BB4_3
.Lx12BB4_13:
	mov	r0, #1
	b	.Lx12BB4_3
.Lx12func_end4:
	.size	gbx_valid, .Lx12func_end4-gbx_valid
                                        @ -- End function
	.globl	gbx_insert                      @ -- Begin function gbx_insert
	.p2align	2
	.type	gbx_insert,%function
gbx_insert:                             @ @gbx_insert
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, lr}
	sub	sp, sp, #64
	mov	r12, #0
	mov	lr, #0
	cmp	r2, #0
	beq	.Lx12BB5_4
.Lx12BB5_1:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r4, [r1, lr]
	cmp	r4, #0
	beq	.Lx12BB5_4
@ %bb.2:                                @   in Loop: Header=BB5_1 Depth=1
	add	lr, lr, #1
	cmp	r2, lr
	bne	.Lx12BB5_1
@ %bb.3:
	mov	lr, r2
.Lx12BB5_4:
	cmp	lr, #51
	mov	r10, sp
	movhs	lr, #51
	b	.Lx12BB5_6
.Lx12BB5_5:                                @   in Loop: Header=BB5_6 Depth=1
	strb	r4, [r10, r12]
	add	r12, r12, #1
	cmp	r12, #52
	beq	.Lx12BB5_8
.Lx12BB5_6:                                @ =>This Inner Loop Header: Depth=1
	mov	r4, #0
	cmp	r12, lr
	bhs	.Lx12BB5_5
@ %bb.7:                                @   in Loop: Header=BB5_6 Depth=1
	ldrb	r4, [r1, r12]
	sub	r5, r4, #97
	uxtb	r5, r5
	cmp	r5, #26
	sublo	r4, r4, #32
	b	.Lx12BB5_5
.Lx12BB5_8:
	ldr	lr, [r0, #4]
	mov	r8, #0
	str	r3, [sp, #52]
	cmp	lr, #0
	str	r8, [sp, #56]
	beq	.Lx12BB5_18
@ %bb.9:
	add	r1, r0, #12
	b	.Lx12BB5_12
.Lx12BB5_10:                               @   in Loop: Header=BB5_12 Depth=1
	bhs	.Lx12BB5_17
.Lx12BB5_11:                               @   in Loop: Header=BB5_12 Depth=1
	add	r8, r8, #1
	add	r1, r1, #60
	cmp	r8, lr
	beq	.Lx12BB5_16
.Lx12BB5_12:                               @ =>This Loop Header: Depth=1
                                        @     Child Loop BB5_13 Depth 2
	mov	r3, #0
.Lx12BB5_13:                               @   Parent Loop BB5_12 Depth=1
                                        @ =>  This Inner Loop Header: Depth=2
	ldrb	r5, [r10, -r3]
	sub	r4, r5, #65
	cmp	r4, #26
	ldrb	r4, [r1, -r3]
	addlo	r5, r5, #32
	sub	r6, r4, #65
	cmp	r6, #26
	addlo	r4, r4, #32
	cmp	r4, r5
	bne	.Lx12BB5_10
@ %bb.14:                               @   in Loop: Header=BB5_13 Depth=2
	cmp	r4, #0
	beq	.Lx12BB5_11
@ %bb.15:                               @   in Loop: Header=BB5_13 Depth=2
	sub	r6, r3, #1
	cmn	r3, #51
	mov	r3, r6
	bne	.Lx12BB5_13
	b	.Lx12BB5_11
.Lx12BB5_16:
	mov	r8, lr
.Lx12BB5_17:
	mov	r12, #0
	cmp	r8, #19
	bhi	.Lx12BB5_22
.Lx12BB5_18:
	cmp	lr, #20
	mov	r9, lr
	movhs	r9, #19
	cmp	r9, r8
	bls	.Lx12BB5_21
@ %bb.19:
	rsb	r3, r9, r9, lsl #4
	add	r3, r0, r3, lsl #2
	add	r3, r3, #12
.Lx12BB5_20:                               @ =>This Inner Loop Header: Depth=1
	sub	r12, r3, #60
	sub	r9, r9, #1
	cmp	r9, r8
	mov	r6, r12
	ldm	r6!, {r1, r2, r4, r5, r7}
	stm	r3!, {r1, r2, r4, r5, r7}
	ldm	r6!, {r1, r2, r4, r5, r7}
	stm	r3!, {r1, r2, r4, r5, r7}
	ldm	r6, {r1, r2, r4, r5, r7}
	stm	r3, {r1, r2, r4, r5, r7}
	mov	r3, r12
	bhi	.Lx12BB5_20
.Lx12BB5_21:
	rsb	r1, r8, r8, lsl #4
	ldm	r10!, {r3, r4, r5, r6, r7}
	mov	r12, #1
	add	r1, r0, r1, lsl #2
	add	r1, r1, #12
	cmp	lr, #20
	stm	r1!, {r3, r4, r5, r6, r7}
	ldm	r10!, {r3, r4, r5, r6, r7}
	stm	r1!, {r3, r4, r5, r6, r7}
	ldm	r10, {r3, r4, r5, r6, r7}
	stm	r1, {r3, r4, r5, r6, r7}
	addlo	r1, lr, #1
	strlo	r1, [r0, #4]
.Lx12BB5_22:
	mov	r0, r12
	add	sp, sp, #64
	pop	{r4, r5, r6, r7, r8, r9, r10, pc}
.Lx12func_end5:
	.size	gbx_insert, .Lx12func_end5-gbx_insert
                                        @ -- End function
	.globl	gbx_merge                       @ -- Begin function gbx_merge
	.p2align	2
	.type	gbx_merge,%function
gbx_merge:                              @ @gbx_merge
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #28
	ldr	r4, [r0, #4]
	mov	r6, #0
	ldr	r9, [r1, #4]
	cmp	r4, #0
	sub	r3, r9, r4
	clz	r3, r3
	beq	.Lx12BB6_32
@ %bb.1:
	str	r1, [sp, #8]                    @ 4-byte Spill
	add	r7, r0, #12
	add	r1, r1, #12
	str	r0, [sp, #4]                    @ 4-byte Spill
	mov	r0, #0
	lsr	r10, r3, #5
	mov	r11, #0
	str	r2, [sp]                        @ 4-byte Spill
	str	r7, [sp, #20]                   @ 4-byte Spill
	str	r0, [sp, #24]                   @ 4-byte Spill
	str	r4, [sp, #12]                   @ 4-byte Spill
	b	.Lx12BB6_4
.Lx12BB6_2:                                @   in Loop: Header=BB6_4 Depth=1
	mov	r10, #0
.Lx12BB6_3:                                @   in Loop: Header=BB6_4 Depth=1
	add	r11, r11, #1
	add	r7, r7, #60
	cmp	r11, r4
	beq	.Lx12BB6_16
.Lx12BB6_4:                                @ =>This Loop Header: Depth=1
                                        @     Child Loop BB6_8 Depth 2
                                        @       Child Loop BB6_10 Depth 3
	rsb	r0, r11, r11, lsl #4
	ldr	r2, [sp, #20]                   @ 4-byte Reload
	cmp	r9, #0
	add	r12, r2, r0, lsl #2
	mov	r0, #0
	strb	r0, [r12, #56]
	beq	.Lx12BB6_2
@ %bb.5:                                @   in Loop: Header=BB6_4 Depth=1
	ldr	r2, [r12, #52]
	mov	lr, #0
	mov	r6, r1
	str	r10, [sp, #16]                  @ 4-byte Spill
	b	.Lx12BB6_8
.Lx12BB6_6:                                @   in Loop: Header=BB6_8 Depth=2
	ldrb	r5, [r0, #56]
	mov	r4, #1
	ldr	r3, [sp, #24]                   @ 4-byte Reload
	tst	r4, r3, lsr r5
	beq	.Lx12BB6_15
.Lx12BB6_7:                                @   in Loop: Header=BB6_8 Depth=2
	add	lr, lr, #1
	add	r6, r6, #60
	cmp	lr, r9
	beq	.Lx12BB6_13
.Lx12BB6_8:                                @   Parent Loop BB6_4 Depth=1
                                        @ =>  This Loop Header: Depth=2
                                        @       Child Loop BB6_10 Depth 3
	rsb	r0, lr, lr, lsl #4
	add	r0, r1, r0, lsl #2
	ldr	r5, [r0, #52]
	cmp	r5, r2
	bne	.Lx12BB6_7
@ %bb.9:                                @   in Loop: Header=BB6_8 Depth=2
	mov	r8, #0
.Lx12BB6_10:                               @   Parent Loop BB6_4 Depth=1
                                        @     Parent Loop BB6_8 Depth=2
                                        @ =>    This Inner Loop Header: Depth=3
	ldrb	r5, [r6, -r8]
	ldrb	r3, [r7, -r8]
	sub	r10, r5, #65
	cmp	r10, #26
	sub	r4, r3, #65
	addlo	r5, r5, #32
	cmp	r4, #26
	addlo	r3, r3, #32
	cmp	r5, r3
	bne	.Lx12BB6_7
@ %bb.11:                               @   in Loop: Header=BB6_10 Depth=3
	cmp	r5, #0
	beq	.Lx12BB6_6
@ %bb.12:                               @   in Loop: Header=BB6_10 Depth=3
	sub	r3, r8, #1
	cmn	r8, #51
	mov	r8, r3
	bne	.Lx12BB6_10
	b	.Lx12BB6_6
.Lx12BB6_13:                               @   in Loop: Header=BB6_4 Depth=1
	mov	r10, #0
.Lx12BB6_14:                               @   in Loop: Header=BB6_4 Depth=1
	ldr	r4, [sp, #12]                   @ 4-byte Reload
	b	.Lx12BB6_3
.Lx12BB6_15:                               @   in Loop: Header=BB6_4 Depth=1
	strb	r5, [r12, #56]
	mov	r3, #1
	ldrb	r2, [r0, #57]
	cmp	lr, r11
	ldrb	r0, [r0, #56]
	strb	r2, [r12, #57]
	ldr	r2, [sp, #24]                   @ 4-byte Reload
	ldr	r10, [sp, #16]                  @ 4-byte Reload
	orr	r2, r2, r3, lsl r0
	mov	r0, #0
	movne	r10, r0
	cmp	r5, #0
	str	r2, [sp, #24]                   @ 4-byte Spill
	moveq	r10, r5
	b	.Lx12BB6_14
.Lx12BB6_16:
	ldr	r0, [sp, #4]                    @ 4-byte Reload
	cmp	r10, #0
	ldr	r1, [sp, #8]                    @ 4-byte Reload
	movwne	r10, #1
	ldr	r5, [sp, #24]                   @ 4-byte Reload
	add	r6, r0, #68
	ldr	r9, [sp]                        @ 4-byte Reload
	mov	r8, #0
	mov	r12, #1
	mov	r7, #0
	mov	lr, #0
	b	.Lx12BB6_19
.Lx12BB6_17:                               @   in Loop: Header=BB6_19 Depth=1
	strb	r8, [r6, #1]
	orr	r5, r5, r12, lsl r3
	strb	r3, [r6]
	strb	r7, [r9, lr]
	add	lr, lr, #1
	ldr	r4, [r0, #4]
.Lx12BB6_18:                               @   in Loop: Header=BB6_19 Depth=1
	add	r7, r7, #1
	add	r6, r6, #60
	cmp	r7, r4
	bhs	.Lx12BB6_31
.Lx12BB6_19:                               @ =>This Inner Loop Header: Depth=1
	ldrb	r2, [r6]
	cmp	r2, #0
	bne	.Lx12BB6_18
@ %bb.20:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #1
	tst	r5, #2
	beq	.Lx12BB6_17
@ %bb.21:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #2
	tst	r5, #4
	movne	r3, #3
	tstne	r5, #8
	beq	.Lx12BB6_17
@ %bb.22:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #4
	tst	r5, #16
	movne	r3, #5
	tstne	r5, #32
	beq	.Lx12BB6_17
@ %bb.23:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #6
	tst	r5, #64
	movne	r3, #7
	tstne	r5, #128
	beq	.Lx12BB6_17
@ %bb.24:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #8
	tst	r5, #256
	movne	r3, #9
	tstne	r5, #512
	beq	.Lx12BB6_17
@ %bb.25:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #10
	tst	r5, #1024
	movne	r3, #11
	tstne	r5, #2048
	beq	.Lx12BB6_17
@ %bb.26:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #12
	tst	r5, #4096
	movne	r3, #13
	tstne	r5, #8192
	beq	.Lx12BB6_17
@ %bb.27:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #14
	tst	r5, #16384
	movne	r3, #15
	tstne	r5, #32768
	beq	.Lx12BB6_17
@ %bb.28:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #16
	tst	r5, #65536
	movne	r3, #17
	tstne	r5, #131072
	beq	.Lx12BB6_17
@ %bb.29:                               @   in Loop: Header=BB6_19 Depth=1
	mov	r3, #18
	tst	r5, #262144
	movne	r3, #19
	tstne	r5, #524288
	beq	.Lx12BB6_17
@ %bb.30:                               @   in Loop: Header=BB6_19 Depth=1
	tst	r5, #1048576
	mov	r3, #21
	movweq	r3, #20
	b	.Lx12BB6_17
.Lx12BB6_31:
	mov	r6, #0
	b	.Lx12BB6_33
.Lx12BB6_32:
	lsr	r10, r3, #5
	mov	lr, #0
	mov	r5, #0
	mov	r4, #0
.Lx12BB6_33:
	str	r6, [r0, #8]
	ldr	r3, [r1, #8]
	cmp	r3, #0
	beq	.Lx12BB6_40
@ %bb.34:
	mov	r2, #1
	tst	r2, r5, lsr r3
	mov	r6, #256
	cmpne	r4, #0
	beq	.Lx12BB6_40
@ %bb.35:
	add	r6, r0, #69
	mov	r7, #0
	b	.Lx12BB6_37
.Lx12BB6_36:                               @   in Loop: Header=BB6_37 Depth=1
	add	r6, r6, #60
	subs	r4, r4, #1
	beq	.Lx12BB6_39
.Lx12BB6_37:                               @ =>This Inner Loop Header: Depth=1
	ldrb	r2, [r6, #-1]
	ldr	r3, [r1, #8]
	cmp	r3, r2
	bne	.Lx12BB6_36
@ %bb.38:                               @   in Loop: Header=BB6_37 Depth=1
	ldrb	r3, [r6]
	cmp	r3, #0
	movne	r7, r2
	strne	r2, [r0, #8]
	b	.Lx12BB6_36
.Lx12BB6_39:
	mov	r6, #0
	cmp	r7, #0
	movweq	r6, #256
.Lx12BB6_40:
	cmp	lr, #0
	mov	r0, r6
	orreq	r0, r0, #512
	cmp	r10, #0
	moveq	r0, r6
	orr	r0, r0, lr
	add	sp, sp, #28
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lx12func_end6:
	.size	gbx_merge, .Lx12func_end6-gbx_merge
                                        @ -- End function
	.globl	gbx_count                       @ -- Begin function gbx_count
	.p2align	2
	.type	gbx_count,%function
gbx_count:                              @ @gbx_count
@ %bb.0:
	ldr	r2, [r0, #4]
	cmp	r2, #20
	mov	r1, r2
	movhs	r1, #20
	cmp	r2, #0
	beq	.Lx12BB7_4
@ %bb.1:
	add	r2, r0, #69
	mov	r0, #0
.Lx12BB7_2:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r3, [r2], #60
	subs	r1, r1, #1
	add	r0, r0, r3
	bne	.Lx12BB7_2
@ %bb.3:
	bx	lr
.Lx12BB7_4:
	mov	r0, #0
	bx	lr
.Lx12func_end7:
	.size	gbx_count, .Lx12func_end7-gbx_count
                                        @ -- End function
	.globl	gbx_at                          @ -- Begin function gbx_at
	.p2align	2
	.type	gbx_at,%function
gbx_at:                                 @ @gbx_at
@ %bb.0:
	ldr	r3, [r0, #4]
	mov	r2, r0
	mov	r0, #20
	cmp	r3, #0
	bxeq	lr
.Lx12BB8_1:
	push	{r11, lr}
	sub	r3, r3, #1
	add	lr, r2, #69
	cmp	r3, #19
	mov	r2, #0
	movhs	r3, #19
	add	r12, r3, #1
	b	.Lx12BB8_3
.Lx12BB8_2:                                @   in Loop: Header=BB8_3 Depth=1
	add	r2, r2, #1
	cmp	r12, r2
	beq	.Lx12BB8_6
.Lx12BB8_3:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r3, [lr], #60
	cmp	r3, #0
	beq	.Lx12BB8_2
@ %bb.4:                                @   in Loop: Header=BB8_3 Depth=1
	subs	r1, r1, #1
	bne	.Lx12BB8_2
@ %bb.5:
	mov	r0, r2
.Lx12BB8_6:
	pop	{r11, lr}
	bx	lr
.Lx12func_end8:
	.size	gbx_at, .Lx12func_end8-gbx_at
                                        @ -- End function
	.globl	gbx_pos_of_slot                 @ -- Begin function gbx_pos_of_slot
	.p2align	2
	.type	gbx_pos_of_slot,%function
gbx_pos_of_slot:                        @ @gbx_pos_of_slot
@ %bb.0:
	ldr	r2, [r0, #4]
	cmp	r2, #0
	beq	.Lx12BB9_5
@ %bb.1:
	sub	r2, r2, #1
	add	r3, r0, #68
	cmp	r2, #19
	mov	r0, #0
	movhs	r2, #19
	add	r12, r2, #1
	b	.Lx12BB9_4
.Lx12BB9_2:                                @   in Loop: Header=BB9_4 Depth=1
	ldrb	r2, [r3]
	add	r0, r0, #1
	cmp	r1, r2
	bxeq	lr
.Lx12BB9_3:                                @   in Loop: Header=BB9_4 Depth=1
	add	r3, r3, #60
	subs	r12, r12, #1
	beq	.Lx12BB9_5
.Lx12BB9_4:                                @ =>This Inner Loop Header: Depth=1
	ldrb	r2, [r3, #1]
	cmp	r2, #0
	bne	.Lx12BB9_2
	b	.Lx12BB9_3
.Lx12BB9_5:
	mov	r0, #0
	bx	lr
.Lx12func_end9:
	.size	gbx_pos_of_slot, .Lx12func_end9-gbx_pos_of_slot
                                        @ -- End function
