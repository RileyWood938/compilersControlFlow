	.data
L_41:
	.asciiz "1 > 0"
L_36:
	.asciiz "0 > 1"
L_30:
	.asciiz "0 <= 0"
L_35:
	.asciiz "0 <= 1"
L_26:
	.asciiz "0 >= 1"
L_25:
	.asciiz "0 < 1"
L_3:
	.asciiz "True"
L_40:
	.asciiz "1 <= 0"
L_1:
	.asciiz " "
L_2:
	.asciiz "\n"
L_0:
	.asciiz ""
L_4:
	.asciiz "False"
L_5:
	.asciiz "None"
L_6:
	.asciiz "12345678901234567890123456789012345678901234567890123456789012345678901234567890"
L_11:
	.asciiz "0 != 0"
L_16:
	.asciiz "0 != 1"
L_10:
	.asciiz "0 == 0"
L_31:
	.asciiz "0 > 0"
L_15:
	.asciiz "0 == 1"
L_20:
	.asciiz "0 < 0"
L_21:
	.asciiz "0 >= 0"
	.text
	.globl main
main:
	sw $ra,-172($sp)
	sw $fp,-176($sp)
	move $fp, $sp
	addi $sp,$sp,-192
	li $t0,0
	sw $t0,-4($fp)
	li $t0,0
	sw $t0,-8($fp)
	lw $t1,-4($fp)
	lw $t2,-8($fp)
	beq $t1,$t2,L_7
	j L_8
L_7:
	la $t0,L_10
	sw $t0,-16($fp)
	li $v0,4
	lw $a0,-16($fp)
	syscall
	la $t0,L_2
	sw $t0,-12($fp)
	li $v0,4
	lw $a0,-12($fp)
	syscall
	j L_9
L_8:
	la $t0,L_11
	sw $t0,-24($fp)
	li $v0,4
	lw $a0,-24($fp)
	syscall
	la $t0,L_2
	sw $t0,-20($fp)
	li $v0,4
	lw $a0,-20($fp)
	syscall
L_9:
	li $t0,0
	sw $t0,-28($fp)
	li $t0,1
	sw $t0,-32($fp)
	lw $t1,-28($fp)
	lw $t2,-32($fp)
	beq $t1,$t2,L_12
	j L_13
L_12:
	la $t0,L_15
	sw $t0,-40($fp)
	li $v0,4
	lw $a0,-40($fp)
	syscall
	la $t0,L_2
	sw $t0,-36($fp)
	li $v0,4
	lw $a0,-36($fp)
	syscall
	j L_14
L_13:
	la $t0,L_16
	sw $t0,-48($fp)
	li $v0,4
	lw $a0,-48($fp)
	syscall
	la $t0,L_2
	sw $t0,-44($fp)
	li $v0,4
	lw $a0,-44($fp)
	syscall
L_14:
	li $t0,0
	sw $t0,-52($fp)
	li $t0,0
	sw $t0,-56($fp)
	lw $t1,-52($fp)
	lw $t2,-56($fp)
	blt $t1,$t2,L_17
	j L_18
L_17:
	la $t0,L_20
	sw $t0,-64($fp)
	li $v0,4
	lw $a0,-64($fp)
	syscall
	la $t0,L_2
	sw $t0,-60($fp)
	li $v0,4
	lw $a0,-60($fp)
	syscall
	j L_19
L_18:
	la $t0,L_21
	sw $t0,-72($fp)
	li $v0,4
	lw $a0,-72($fp)
	syscall
	la $t0,L_2
	sw $t0,-68($fp)
	li $v0,4
	lw $a0,-68($fp)
	syscall
L_19:
	li $t0,0
	sw $t0,-76($fp)
	li $t0,1
	sw $t0,-80($fp)
	lw $t1,-76($fp)
	lw $t2,-80($fp)
	blt $t1,$t2,L_22
	j L_23
L_22:
	la $t0,L_25
	sw $t0,-88($fp)
	li $v0,4
	lw $a0,-88($fp)
	syscall
	la $t0,L_2
	sw $t0,-84($fp)
	li $v0,4
	lw $a0,-84($fp)
	syscall
	j L_24
L_23:
	la $t0,L_26
	sw $t0,-96($fp)
	li $v0,4
	lw $a0,-96($fp)
	syscall
	la $t0,L_2
	sw $t0,-92($fp)
	li $v0,4
	lw $a0,-92($fp)
	syscall
L_24:
	li $t0,0
	sw $t0,-100($fp)
	li $t0,0
	sw $t0,-104($fp)
	lw $t1,-100($fp)
	lw $t2,-104($fp)
	ble $t1,$t2,L_27
	j L_28
L_27:
	la $t0,L_30
	sw $t0,-112($fp)
	li $v0,4
	lw $a0,-112($fp)
	syscall
	la $t0,L_2
	sw $t0,-108($fp)
	li $v0,4
	lw $a0,-108($fp)
	syscall
	j L_29
L_28:
	la $t0,L_31
	sw $t0,-120($fp)
	li $v0,4
	lw $a0,-120($fp)
	syscall
	la $t0,L_2
	sw $t0,-116($fp)
	li $v0,4
	lw $a0,-116($fp)
	syscall
L_29:
	li $t0,0
	sw $t0,-124($fp)
	li $t0,1
	sw $t0,-128($fp)
	lw $t1,-124($fp)
	lw $t2,-128($fp)
	ble $t1,$t2,L_32
	j L_33
L_32:
	la $t0,L_35
	sw $t0,-136($fp)
	li $v0,4
	lw $a0,-136($fp)
	syscall
	la $t0,L_2
	sw $t0,-132($fp)
	li $v0,4
	lw $a0,-132($fp)
	syscall
	j L_34
L_33:
	la $t0,L_36
	sw $t0,-144($fp)
	li $v0,4
	lw $a0,-144($fp)
	syscall
	la $t0,L_2
	sw $t0,-140($fp)
	li $v0,4
	lw $a0,-140($fp)
	syscall
L_34:
	li $t0,1
	sw $t0,-148($fp)
	li $t0,0
	sw $t0,-152($fp)
	lw $t1,-148($fp)
	lw $t2,-152($fp)
	ble $t1,$t2,L_37
	j L_38
L_37:
	la $t0,L_40
	sw $t0,-160($fp)
	li $v0,4
	lw $a0,-160($fp)
	syscall
	la $t0,L_2
	sw $t0,-156($fp)
	li $v0,4
	lw $a0,-156($fp)
	syscall
	j L_39
L_38:
	la $t0,L_41
	sw $t0,-168($fp)
	li $v0,4
	lw $a0,-168($fp)
	syscall
	la $t0,L_2
	sw $t0,-164($fp)
	li $v0,4
	lw $a0,-164($fp)
	syscall
L_39:
main_done:
	lw $ra,-172($fp)
	lw $fp,-176($fp)
	addi $sp,$sp,192
	jr $ra
#
# string library
#

# This file is a result of taking strlib.c and cross-compiling it on patty 
# with the command:
#    clang -S -target mips -mcpu=mips32 -O0 strlib.c -o strlib.s
# The resulting MIPS source is stripped of extra assembler directives. 
# Use of register $t1 is replaced by $t1.
# Finally, str_malloc is replaced with a simple SPIM system call.
#

str_malloc:                             # @str_malloc
    addiu   $a0, $a0, 1
    li      $v0, 9
    syscall
    j       $ra

str_length:                             # @str_length
# %bb.0:
	addiu	$sp, $sp, -16
	sw	$ra, 12($sp)                    # 4-byte Folded Spill
	sw	$fp, 8($sp)                     # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 4($fp)
	sw	$zero, 0($fp)
	j	$BB1_1
	nop
$BB1_1:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 4($fp)
	lw	$2, 0($fp)
	addu	$t1, $t1, $2
	lb	$t1, 0($t1)
	beqz	$t1, $BB1_4
	nop
# %bb.2:                                #   in Loop: Header=BB1_1 Depth=1
	j	$BB1_3
	nop
$BB1_3:                                 #   in Loop: Header=BB1_1 Depth=1
	lw	$t1, 0($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 0($fp)
	j	$BB1_1
	nop
$BB1_4:
	lw	$2, 0($fp)
	move	$sp, $fp
	lw	$fp, 8($sp)                     # 4-byte Folded Reload
	lw	$ra, 12($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 16
	jr	$ra
	nop

str_compar:                             # @str_compar
# %bb.0:
	addiu	$sp, $sp, -32
	sw	$ra, 28($sp)                    # 4-byte Folded Spill
	sw	$fp, 24($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 16($fp)
	sw	$5, 12($fp)
	sw	$zero, 8($fp)
	j	$BB2_1
	nop
$BB2_1:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 16($fp)
	lb	$t1, 0($t1)
	addiu	$2, $zero, 0
	sw	$2, 4($fp)                      # 4-byte Folded Spill
	beqz	$t1, $BB2_6
	nop
# %bb.2:                                #   in Loop: Header=BB2_1 Depth=1
	j	$BB2_3
	nop
$BB2_3:                                 #   in Loop: Header=BB2_1 Depth=1
	lw	$t1, 12($fp)
	lb	$t1, 0($t1)
	addiu	$2, $zero, 0
	sw	$2, 4($fp)                      # 4-byte Folded Spill
	beqz	$t1, $BB2_6
	nop
# %bb.4:                                #   in Loop: Header=BB2_1 Depth=1
	j	$BB2_5
	nop
$BB2_5:                                 #   in Loop: Header=BB2_1 Depth=1
	lw	$t1, 16($fp)
	lb	$t1, 0($t1)
	lw	$2, 12($fp)
	lb	$2, 0($2)
	xor	$t1, $t1, $2
	sltiu	$t1, $t1, 1
	sw	$t1, 4($fp)                      # 4-byte Folded Spill
	j	$BB2_6
	nop
$BB2_6:                                 #   in Loop: Header=BB2_1 Depth=1
	lw	$t1, 4($fp)                      # 4-byte Folded Reload
	andi	$t1, $t1, 1
	beqz	$t1, $BB2_9
	nop
# %bb.7:                                #   in Loop: Header=BB2_1 Depth=1
	j	$BB2_8
	nop
$BB2_8:                                 #   in Loop: Header=BB2_1 Depth=1
	lw	$t1, 16($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 16($fp)
	lw	$t1, 12($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 12($fp)
	j	$BB2_1
	nop
$BB2_9:
	lw	$t1, 16($fp)
	lb	$t1, 0($t1)
	lw	$2, 12($fp)
	lb	$2, 0($2)
	slt	$t1, $t1, $2
	beqz	$t1, $BB2_12
	nop
# %bb.10:
	j	$BB2_11
	nop
$BB2_11:
	addiu	$t1, $zero, -1
	sw	$t1, 20($fp)
	j	$BB2_16
	nop
$BB2_12:
	lw	$t1, 16($fp)
	lb	$t1, 0($t1)
	lw	$2, 12($fp)
	lb	$2, 0($2)
	bne	$t1, $2, $BB2_15
	nop
# %bb.13:
	j	$BB2_14
	nop
$BB2_14:
	sw	$zero, 20($fp)
	j	$BB2_16
	nop
$BB2_15:
	addiu	$t1, $zero, 1
	sw	$t1, 20($fp)
	j	$BB2_16
	nop
$BB2_16:
	lw	$2, 20($fp)
	move	$sp, $fp
	lw	$fp, 24($sp)                    # 4-byte Folded Reload
	lw	$ra, 28($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 32
	jr	$ra
	nop

str_eolncp:                             # @str_eolncp
# %bb.0:
	addiu	$sp, $sp, -40
	sw	$ra, 36($sp)                    # 4-byte Folded Spill
	sw	$fp, 32($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 28($fp)
	lw	$4, 28($fp)
	jal	str_length
	nop
	sw	$2, 24($fp)
	lw	$t1, 24($fp)
	addiu	$4, $t1, -1
	jal	str_malloc
	nop
	sw	$2, 20($fp)
	sw	$zero, 16($fp)
	j	$BB3_1
	nop
$BB3_1:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 16($fp)
	lw	$2, 24($fp)
	addiu	$2, $2, -1
	slt	$t1, $t1, $2
	beqz	$t1, $BB3_4
	nop
# %bb.2:                                #   in Loop: Header=BB3_1 Depth=1
	j	$BB3_3
	nop
$BB3_3:                                 #   in Loop: Header=BB3_1 Depth=1
	lw	$t1, 28($fp)
	lw	$3, 16($fp)
	addu	$t1, $t1, $3
	lbu	$t1, 0($t1)
	lw	$2, 20($fp)
	addu	$2, $2, $3
	sb	$t1, 0($2)
	lw	$t1, 16($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 16($fp)
	j	$BB3_1
	nop
$BB3_4:
	lw	$t1, 20($fp)
	lw	$2, 16($fp)
	addu	$t1, $t1, $2
	addiu	$2, $zero, 0
	sb	$zero, 0($t1)
	lw	$2, 20($fp)
	move	$sp, $fp
	lw	$fp, 32($sp)                    # 4-byte Folded Reload
	lw	$ra, 36($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 40
	jr	$ra
	nop

str_concat:                             # @str_concat
# %bb.0:
	addiu	$sp, $sp, -48
	sw	$ra, 44($sp)                    # 4-byte Folded Spill
	sw	$fp, 40($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 36($fp)
	sw	$5, 32($fp)
	lw	$4, 36($fp)
	jal	str_length
	nop
	sw	$2, 28($fp)
	lw	$4, 32($fp)
	jal	str_length
	nop
	sw	$2, 24($fp)
	lw	$t1, 28($fp)
	lw	$2, 24($fp)
	addu	$4, $t1, $2
	jal	str_malloc
	nop
	sw	$2, 20($fp)
	sw	$zero, 16($fp)
	j	$BB4_1
	nop
$BB4_1:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 16($fp)
	lw	$2, 28($fp)
	slt	$t1, $t1, $2
	beqz	$t1, $BB4_4
	nop
# %bb.2:                                #   in Loop: Header=BB4_1 Depth=1
	j	$BB4_3
	nop
$BB4_3:                                 #   in Loop: Header=BB4_1 Depth=1
	lw	$t1, 36($fp)
	lw	$3, 16($fp)
	addu	$t1, $t1, $3
	lbu	$t1, 0($t1)
	lw	$2, 20($fp)
	addu	$2, $2, $3
	sb	$t1, 0($2)
	lw	$t1, 16($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 16($fp)
	j	$BB4_1
	nop
$BB4_4:
	j	$BB4_5
	nop
$BB4_5:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 16($fp)
	lw	$2, 28($fp)
	lw	$3, 24($fp)
	addu	$2, $2, $3
	slt	$t1, $t1, $2
	beqz	$t1, $BB4_8
	nop
# %bb.6:                                #   in Loop: Header=BB4_5 Depth=1
	j	$BB4_7
	nop
$BB4_7:                                 #   in Loop: Header=BB4_5 Depth=1
	lw	$t1, 32($fp)
	lw	$3, 16($fp)
	lw	$2, 28($fp)
	subu	$2, $3, $2
	addu	$t1, $t1, $2
	lbu	$t1, 0($t1)
	lw	$2, 20($fp)
	addu	$2, $2, $3
	sb	$t1, 0($2)
	lw	$t1, 16($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 16($fp)
	j	$BB4_5
	nop
$BB4_8:
	lw	$t1, 20($fp)
	lw	$2, 28($fp)
	lw	$3, 24($fp)
	addu	$2, $2, $3
	addu	$t1, $t1, $2
	addiu	$2, $zero, 0
	sb	$zero, 0($t1)
	lw	$2, 20($fp)
	move	$sp, $fp
	lw	$fp, 40($sp)                    # 4-byte Folded Reload
	lw	$ra, 44($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 48
	jr	$ra
	nop

str_repeat:                             # @str_repeat
# %bb.0:
	addiu	$sp, $sp, -48
	sw	$ra, 44($sp)                    # 4-byte Folded Spill
	sw	$fp, 40($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 36($fp)
	sw	$5, 32($fp)
	lw	$4, 32($fp)
	jal	str_length
	nop
	sw	$2, 28($fp)
	lw	$t1, 28($fp)
	lw	$2, 36($fp)
	mul	$4, $t1, $2
	jal	str_malloc
	nop
	sw	$2, 24($fp)
	sw	$zero, 20($fp)
	j	$BB5_1
	nop
$BB5_1:                                 # =>This Loop Header: Depth=1
                                        #     Child Loop BB5_4 Depth 2
	lw	$t1, 20($fp)
	lw	$2, 36($fp)
	slt	$t1, $t1, $2
	beqz	$t1, $BB5_8
	nop
# %bb.2:                                #   in Loop: Header=BB5_1 Depth=1
	j	$BB5_3
	nop
$BB5_3:                                 #   in Loop: Header=BB5_1 Depth=1
	sw	$zero, 16($fp)
	j	$BB5_4
	nop
$BB5_4:                                 #   Parent Loop BB5_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	$t1, 16($fp)
	lw	$2, 28($fp)
	slt	$t1, $t1, $2
	beqz	$t1, $BB5_7
	nop
# %bb.5:                                #   in Loop: Header=BB5_4 Depth=2
	j	$BB5_6
	nop
$BB5_6:                                 #   in Loop: Header=BB5_4 Depth=2
	lw	$t1, 32($fp)
	lw	$4, 16($fp)
	addu	$t1, $t1, $4
	lbu	$t1, 0($t1)
	lw	$2, 24($fp)
	lw	$3, 20($fp)
	lw	$5, 28($fp)
	mul	$3, $3, $5
	addu	$3, $3, $4
	addu	$2, $2, $3
	sb	$t1, 0($2)
	lw	$t1, 16($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 16($fp)
	j	$BB5_4
	nop
$BB5_7:                                 #   in Loop: Header=BB5_1 Depth=1
	lw	$t1, 20($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 20($fp)
	j	$BB5_1
	nop
$BB5_8:
	lw	$t1, 24($fp)
	lw	$2, 28($fp)
	lw	$3, 36($fp)
	mul	$2, $2, $3
	addu	$t1, $t1, $2
	addiu	$2, $zero, 0
	sb	$zero, 0($t1)
	lw	$2, 24($fp)
	move	$sp, $fp
	lw	$fp, 40($sp)                    # 4-byte Folded Reload
	lw	$ra, 44($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 48
	jr	$ra
	nop

str_to_int:                             # @str_to_int
# %bb.0:
	addiu	$sp, $sp, -32
	sw	$ra, 28($sp)                    # 4-byte Folded Spill
	sw	$fp, 24($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 16($fp)
	sw	$zero, 12($fp)
	j	$BB6_1
	nop
$BB6_1:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 16($fp)
	lw	$2, 12($fp)
	addu	$t1, $t1, $2
	lb	$t1, 0($t1)
	beqz	$t1, $BB6_14
	nop
# %bb.2:                                #   in Loop: Header=BB6_1 Depth=1
	j	$BB6_3
	nop
$BB6_3:                                 #   in Loop: Header=BB6_1 Depth=1
	lw	$t1, 12($fp)
	bgtz	$t1, $BB6_7
	nop
# %bb.4:                                #   in Loop: Header=BB6_1 Depth=1
	j	$BB6_5
	nop
$BB6_5:                                 #   in Loop: Header=BB6_1 Depth=1
	lw	$t1, 16($fp)
	lw	$2, 12($fp)
	addu	$t1, $t1, $2
	lb	$t1, 0($t1)
	addiu	$2, $zero, 45
	beq	$t1, $2, $BB6_13
	nop
# %bb.6:                                #   in Loop: Header=BB6_1 Depth=1
	j	$BB6_7
	nop
$BB6_7:                                 #   in Loop: Header=BB6_1 Depth=1
	lw	$t1, 16($fp)
	lw	$2, 12($fp)
	addu	$t1, $t1, $2
	lb	$t1, 0($t1)
	slti	$t1, $t1, 48
	bnez	$t1, $BB6_11
	nop
# %bb.8:                                #   in Loop: Header=BB6_1 Depth=1
	j	$BB6_9
	nop
$BB6_9:                                 #   in Loop: Header=BB6_1 Depth=1
	lw	$t1, 16($fp)
	lw	$2, 12($fp)
	addu	$t1, $t1, $2
	lb	$t1, 0($t1)
	slti	$t1, $t1, 58
	bnez	$t1, $BB6_12
	nop
# %bb.10:
	j	$BB6_11
	nop
$BB6_11:
	sw	$zero, 20($fp)
	j	$BB6_25
	nop
$BB6_12:                                #   in Loop: Header=BB6_1 Depth=1
	j	$BB6_13
	nop
$BB6_13:                                #   in Loop: Header=BB6_1 Depth=1
	lw	$t1, 12($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 12($fp)
	j	$BB6_1
	nop
$BB6_14:
	lw	$t1, 12($fp)
	bnez	$t1, $BB6_17
	nop
# %bb.15:
	j	$BB6_16
	nop
$BB6_16:
	sw	$zero, 20($fp)
	j	$BB6_25
	nop
$BB6_17:
	addiu	$t1, $zero, 1
	sw	$t1, 8($fp)
	sw	$zero, 4($fp)
	lw	$t1, 16($fp)
	lb	$t1, 0($t1)
	addiu	$2, $zero, 45
	bne	$t1, $2, $BB6_20
	nop
# %bb.18:
	j	$BB6_19
	nop
$BB6_19:
	addiu	$t1, $zero, -1
	sw	$t1, 8($fp)
	lw	$t1, 4($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 4($fp)
	j	$BB6_20
	nop
$BB6_20:
	sw	$zero, 0($fp)
	j	$BB6_21
	nop
$BB6_21:                                # =>This Inner Loop Header: Depth=1
	lw	$t1, 4($fp)
	lw	$2, 12($fp)
	slt	$t1, $t1, $2
	beqz	$t1, $BB6_24
	nop
# %bb.22:                               #   in Loop: Header=BB6_21 Depth=1
	j	$BB6_23
	nop
$BB6_23:                                #   in Loop: Header=BB6_21 Depth=1
	lw	$t1, 0($fp)
	sll	$2, $t1, 1
	sll	$t1, $t1, 3
	addu	$2, $t1, $2
	lw	$t1, 16($fp)
	lw	$3, 4($fp)
	addu	$t1, $t1, $3
	lb	$t1, 0($t1)
	addu	$t1, $t1, $2
	addiu	$t1, $t1, -48
	sw	$t1, 0($fp)
	lw	$t1, 4($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 4($fp)
	j	$BB6_21
	nop
$BB6_24:
	lw	$t1, 8($fp)
	lw	$2, 0($fp)
	mul	$t1, $t1, $2
	sw	$t1, 20($fp)
	j	$BB6_25
	nop
$BB6_25:
	lw	$2, 20($fp)
	move	$sp, $fp
	lw	$fp, 24($sp)                    # 4-byte Folded Reload
	lw	$ra, 28($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 32
	jr	$ra
	nop

int_to_str:                             # @int_to_str
# %bb.0:
	addiu	$sp, $sp, -48
	sw	$ra, 44($sp)                    # 4-byte Folded Spill
	sw	$fp, 40($sp)                    # 4-byte Folded Spill
	move	$fp, $sp
	sw	$4, 36($fp)
	sw	$zero, 32($fp)
	lw	$t1, 36($fp)
	bgez	$t1, $BB7_3
	nop
# %bb.1:
	j	$BB7_2
	nop
$BB7_2:
	lw	$t1, 36($fp)
	addiu	$2, $zero, 0
	negu	$t1, $t1
	sw	$t1, 36($fp)
	addiu	$t1, $zero, 1
	sw	$t1, 32($fp)
	j	$BB7_3
	nop
$BB7_3:
	sw	$zero, 28($fp)
	lw	$t1, 36($fp)
	sw	$t1, 24($fp)
	j	$BB7_4
	nop
$BB7_4:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 24($fp)
	slti	$t1, $t1, 10
	bnez	$t1, $BB7_7
	nop
# %bb.5:                                #   in Loop: Header=BB7_4 Depth=1
	j	$BB7_6
	nop
$BB7_6:                                 #   in Loop: Header=BB7_4 Depth=1
	lw	$t1, 24($fp)
	lui	$2, 26214
	ori	$2, $2, 26215
	mult	$t1, $2
	mfhi	$t1
	srl	$2, $t1, 31
	sra	$t1, $t1, 2
	addu	$t1, $t1, $2
	sw	$t1, 24($fp)
	lw	$t1, 28($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 28($fp)
	j	$BB7_4
	nop
$BB7_7:
	lw	$t1, 28($fp)
	addiu	$t1, $t1, 1
	sw	$t1, 28($fp)
	lw	$t1, 28($fp)
	lw	$2, 32($fp)
	addu	$4, $t1, $2
	jal	str_malloc
	nop
	sw	$2, 20($fp)
	lw	$t1, 20($fp)
	lw	$2, 28($fp)
	lw	$3, 32($fp)
	addu	$2, $2, $3
	addu	$t1, $t1, $2
	addiu	$2, $zero, 0
	sb	$zero, 0($t1)
	lw	$t1, 28($fp)
	lw	$2, 32($fp)
	addu	$t1, $t1, $2
	addiu	$t1, $t1, -1
	sw	$t1, 16($fp)
	lw	$t1, 36($fp)
	sw	$t1, 24($fp)
	j	$BB7_8
	nop
$BB7_8:                                 # =>This Inner Loop Header: Depth=1
	lw	$t1, 24($fp)
	lui	$2, 26214
	ori	$2, $2, 26215
	mult	$t1, $2
	mfhi	$3
	srl	$4, $3, 31
	sra	$3, $3, 2
	addu	$3, $3, $4
	sll	$4, $3, 1
	sll	$3, $3, 3
	addu	$3, $3, $4
	subu	$t1, $t1, $3
	addiu	$t1, $t1, 48
	lw	$3, 20($fp)
	lw	$4, 16($fp)
	addu	$3, $3, $4
	sb	$t1, 0($3)
	lw	$t1, 24($fp)
	mult	$t1, $2
	mfhi	$t1
	srl	$2, $t1, 31
	sra	$t1, $t1, 2
	addu	$t1, $t1, $2
	sw	$t1, 24($fp)
	lw	$t1, 16($fp)
	addiu	$t1, $t1, -1
	sw	$t1, 16($fp)
	j	$BB7_9
	nop
$BB7_9:                                 #   in Loop: Header=BB7_8 Depth=1
	lw	$t1, 16($fp)
	lw	$2, 32($fp)
	slt	$t1, $t1, $2
	beqz	$t1, $BB7_8
	nop
# %bb.10:
	j	$BB7_11
	nop
$BB7_11:
	lw	$t1, 32($fp)
	beqz	$t1, $BB7_14
	nop
# %bb.12:
	j	$BB7_13
	nop
$BB7_13:
	lw	$2, 20($fp)
	addiu	$t1, $zero, 45
	sb	$t1, 0($2)
	j	$BB7_14
	nop
$BB7_14:
	lw	$2, 20($fp)
	move	$sp, $fp
	lw	$fp, 40($sp)                    # 4-byte Folded Reload
	lw	$ra, 44($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 48
	jr	$ra
	nop
