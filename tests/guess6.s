	.data
L_66:
	.asciiz "Losses: "
L_64:
	.asciiz ""
L_63:
	.asciiz ""
L_60:
	.asciiz "N"
L_76:
	.asciiz "Losses: "
L_59:
	.asciiz "Y"
L_7:
	.asciiz "(I'm quietly choosing the number "
L_3:
	.asciiz "True"
L_15:
	.asciiz "-"
L_43:
	.asciiz "Good job! That was my number."
L_12:
	.asciiz "*"
L_45:
	.asciiz "."
L_75:
	.asciiz "Wins: "
L_6:
	.asciiz "12345678901234567890123456789012345678901234567890123456789012345678901234567890"
L_8:
	.asciiz ".)"
L_4:
	.asciiz "False"
L_14:
	.asciiz "*"
L_0:
	.asciiz ""
L_70:
	.asciiz " "
L_2:
	.asciiz "\n"
L_27:
	.asciiz "You have "
L_13:
	.asciiz "GUESSING GAME"
L_1:
	.asciiz " "
L_46:
	.asciiz "That's too bad. Maybe you'll do better next time you play!"
L_37:
	.asciiz "Enter your "
L_17:
	.asciiz "See if you can guess it!"
L_5:
	.asciiz "None"
L_47:
	.asciiz "Play again [Y/N]? "
L_18:
	.asciiz "Enter your first guess: "
L_25:
	.asciiz "Too low! Guess again."
L_61:
	.asciiz "Y"
L_26:
	.asciiz "Too high! Guess again."
L_74:
	.asciiz " "
L_62:
	.asciiz "Thanks for playing!"
L_51:
	.asciiz "Please enter Y or N: "
L_16:
	.asciiz "I'm going to pick a number between 1 and 100."
L_28:
	.asciiz " left."
L_32:
	.asciiz "next"
L_65:
	.asciiz "Wins: "
L_44:
	.asciiz "Oh darn. My number was "
L_36:
	.asciiz "last"
L_38:
	.asciiz " guess: "
	.text
	.globl main
main:
	sw $ra,-584($sp)
	sw $fp,-588($sp)
	move $fp, $sp
	addi $sp,$sp,-608
	li $t0,1
	sw $t0,-4($fp)
	li $t0,0
	sw $t0,-8($fp)
	li $t0,0
	sw $t0,-12($fp)
	j L_11
L_9:
	jal random
	sw $v0,-16($fp)
	la $t0,L_12
	sw $t0,-80($fp)
	li $t0,8
	sw $t0,-84($fp)
	lw $a1,-80($fp)
	lw $a0,-84($fp)
	jal str_repeat
	sw $v0,-72($fp)
	la $t0,L_13
	sw $t0,-76($fp)
	lw $a0,-72($fp)
	lw $a1,-76($fp)
	jal str_concat
	sw $v0,-64($fp)
	li $t0,8
	sw $t0,-88($fp)
	la $t0,L_14
	sw $t0,-92($fp)
	lw $a0,-88($fp)
	lw $a1,-92($fp)
	jal str_repeat
	sw $v0,-68($fp)
	lw $a0,-64($fp)
	lw $a1,-68($fp)
	jal str_concat
	sw $v0,-60($fp)
	li $v0,4
	lw $a0,-60($fp)
	syscall
	la $t0,L_2
	sw $t0,-56($fp)
	li $v0,4
	lw $a0,-56($fp)
	syscall
	la $t0,L_15
	sw $t0,-104($fp)
	li $t0,8
	sw $t0,-120($fp)
	li $t0,13
	sw $t0,-124($fp)
	lw $t1,-120($fp)
	lw $t2,-124($fp)
	add $t0,$t1,$t2
	sw $t0,-112($fp)
	li $t0,8
	sw $t0,-116($fp)
	lw $t1,-112($fp)
	lw $t2,-116($fp)
	add $t0,$t1,$t2
	sw $t0,-108($fp)
	lw $a1,-104($fp)
	lw $a0,-108($fp)
	jal str_repeat
	sw $v0,-100($fp)
	li $v0,4
	lw $a0,-100($fp)
	syscall
	la $t0,L_2
	sw $t0,-96($fp)
	li $v0,4
	lw $a0,-96($fp)
	syscall
	la $t0,L_2
	sw $t0,-128($fp)
	li $v0,4
	lw $a0,-128($fp)
	syscall
	la $t0,L_16
	sw $t0,-136($fp)
	li $v0,4
	lw $a0,-136($fp)
	syscall
	la $t0,L_2
	sw $t0,-132($fp)
	li $v0,4
	lw $a0,-132($fp)
	syscall
	la $t0,L_17
	sw $t0,-144($fp)
	li $v0,4
	lw $a0,-144($fp)
	syscall
	la $t0,L_2
	sw $t0,-140($fp)
	li $v0,4
	lw $a0,-140($fp)
	syscall
	la $t0,L_18
	sw $t0,-148($fp)
	li $v0,4
	lw $a0,-148($fp)
	syscall
	la $t0,L_6
	sw $t0,-20($fp)
	li $v0,5
	syscall
	sw $v0,-20($fp)
	li $t0,5
	sw $t0,-24($fp)
	j L_21
L_19:
	lw $t1,-20($fp)
	sw $t1,-152($fp)
	lw $t1,-16($fp)
	sw $t1,-156($fp)
	lw $t1,-152($fp)
	lw $t2,-156($fp)
	blt $t1,$t2,L_22
	j L_23
L_22:
	la $t0,L_25
	sw $t0,-164($fp)
	li $v0,4
	lw $a0,-164($fp)
	syscall
	la $t0,L_2
	sw $t0,-160($fp)
	li $v0,4
	lw $a0,-160($fp)
	syscall
	j L_24
L_23:
	la $t0,L_26
	sw $t0,-172($fp)
	li $v0,4
	lw $a0,-172($fp)
	syscall
	la $t0,L_2
	sw $t0,-168($fp)
	li $v0,4
	lw $a0,-168($fp)
	syscall
L_24:
	la $t0,L_27
	sw $t0,-192($fp)
	lw $t1,-24($fp)
	sw $t1,-200($fp)
	lw $a0,-200($fp)
	jal int_to_str
	sw $v0,-196($fp)
	lw $a0,-192($fp)
	lw $a1,-196($fp)
	jal str_concat
	sw $v0,-184($fp)
	la $t0,L_28
	sw $t0,-188($fp)
	lw $a0,-184($fp)
	lw $a1,-188($fp)
	jal str_concat
	sw $v0,-180($fp)
	li $v0,4
	lw $a0,-180($fp)
	syscall
	la $t0,L_2
	sw $t0,-176($fp)
	li $v0,4
	lw $a0,-176($fp)
	syscall
	li $t0,0
	sw $t0,-28($fp)
	lw $t1,-24($fp)
	sw $t1,-204($fp)
	li $t0,1
	sw $t0,-208($fp)
	lw $t1,-204($fp)
	lw $t2,-208($fp)
	beq $t1,$t2,L_29
	j L_30
L_29:
	li $t0,1
	sw $t0,-28($fp)
	j L_31
L_30:
	nop
L_31:
	la $t0,L_32
	sw $t0,-32($fp)
	lw $t1,-28($fp)
	sw $t1,-212($fp)
	lw $t1,-212($fp)
	beq $t1,$zero,L_34
	j L_33
L_33:
	la $t0,L_36
	sw $t0,-32($fp)
	j L_35
L_34:
	nop
L_35:
	la $t0,L_37
	sw $t0,-228($fp)
	lw $t1,-32($fp)
	sw $t1,-232($fp)
	lw $a0,-228($fp)
	lw $a1,-232($fp)
	jal str_concat
	sw $v0,-220($fp)
	la $t0,L_38
	sw $t0,-224($fp)
	lw $a0,-220($fp)
	lw $a1,-224($fp)
	jal str_concat
	sw $v0,-216($fp)
	li $v0,4
	lw $a0,-216($fp)
	syscall
	la $t0,L_6
	sw $t0,-20($fp)
	li $v0,5
	syscall
	sw $v0,-20($fp)
	li $t0,1
	sw $t0,-236($fp)
	lw $t1,-24($fp)
	lw $t2,-236($fp)
	sub $t0,$t1,$t2
	sw $t0,-24($fp)
L_21:
	li $t0,0
	sw $t0,-248($fp)
	lw $t1,-24($fp)
	sw $t1,-252($fp)
	lw $t1,-248($fp)
	lw $t2,-252($fp)
	slt $t0,$t1,$t2
	sw $t0,-244($fp)
	lw $t1,-244($fp)
	beq $t1,$zero,L_20
	j L_39
L_39:
	lw $t1,-20($fp)
	sw $t1,-264($fp)
	lw $t1,-16($fp)
	sw $t1,-268($fp)
	lw $t1,-264($fp)
	lw $t2,-268($fp)
	seq $t0,$t1,$t2
	sw $t0,-260($fp)
	lw $t1,-260($fp)
	seq $t0,$t1,$zero
	sw $t0,-256($fp)
	lw $t1,-244($fp)
	lw $t2,-256($fp)
	and $t0,$t1,$t2
	sw $t0,-240($fp)
	lw $t1,-240($fp)
	beq $t1,$zero,L_20
	j L_19
L_20:
	lw $t1,-20($fp)
	sw $t1,-272($fp)
	lw $t1,-16($fp)
	sw $t1,-276($fp)
	lw $t1,-272($fp)
	lw $t2,-276($fp)
	beq $t1,$t2,L_40
	j L_41
L_40:
	la $t0,L_43
	sw $t0,-284($fp)
	li $v0,4
	lw $a0,-284($fp)
	syscall
	la $t0,L_2
	sw $t0,-280($fp)
	li $v0,4
	lw $a0,-280($fp)
	syscall
	li $t0,1
	sw $t0,-288($fp)
	lw $t1,-288($fp)
	lw $t2,-8($fp)
	add $t0,$t1,$t2
	sw $t0,-8($fp)
	j L_42
L_41:
	la $t0,L_44
	sw $t0,-308($fp)
	lw $t1,-16($fp)
	sw $t1,-316($fp)
	lw $a0,-316($fp)
	jal int_to_str
	sw $v0,-312($fp)
	lw $a0,-308($fp)
	lw $a1,-312($fp)
	jal str_concat
	sw $v0,-300($fp)
	la $t0,L_45
	sw $t0,-304($fp)
	lw $a0,-300($fp)
	lw $a1,-304($fp)
	jal str_concat
	sw $v0,-296($fp)
	li $v0,4
	lw $a0,-296($fp)
	syscall
	la $t0,L_2
	sw $t0,-292($fp)
	li $v0,4
	lw $a0,-292($fp)
	syscall
	la $t0,L_46
	sw $t0,-324($fp)
	li $v0,4
	lw $a0,-324($fp)
	syscall
	la $t0,L_2
	sw $t0,-320($fp)
	li $v0,4
	lw $a0,-320($fp)
	syscall
	li $t0,1
	sw $t0,-328($fp)
	lw $t1,-328($fp)
	lw $t2,-12($fp)
	add $t0,$t1,$t2
	sw $t0,-12($fp)
L_42:
	la $t0,L_47
	sw $t0,-336($fp)
	li $v0,4
	lw $a0,-336($fp)
	syscall
	la $t0,L_6
	sw $t0,-332($fp)
	li $v0,8
	lw $a0,-332($fp)
	li $a1,80
	syscall
	lw $a0,-332($fp)
	jal str_eolncp
	sw $v0,-36($fp)
	j L_50
L_48:
	la $t0,L_51
	sw $t0,-344($fp)
	li $v0,4
	lw $a0,-344($fp)
	syscall
	la $t0,L_6
	sw $t0,-340($fp)
	li $v0,8
	lw $a0,-340($fp)
	li $a1,80
	syscall
	lw $a0,-340($fp)
	jal str_eolncp
	sw $v0,-36($fp)
L_50:
	li $t0,0
	sw $t0,-364($fp)
	lw $t1,-36($fp)
	sw $t1,-372($fp)
	lw $a0,-372($fp)
	jal str_length
	sw $v0,-368($fp)
	lw $t1,-364($fp)
	lw $t2,-368($fp)
	seq $t0,$t1,$t2
	sw $t0,-356($fp)
	lw $t1,-356($fp)
	beq $t1,$zero,L_53
	j L_55
L_53:
	li $t0,1
	sw $t0,-376($fp)
	lw $t1,-36($fp)
	sw $t1,-384($fp)
	lw $a0,-384($fp)
	jal str_length
	sw $v0,-380($fp)
	lw $t1,-376($fp)
	lw $t2,-380($fp)
	slt $t0,$t1,$t2
	sw $t0,-360($fp)
	lw $t1,-356($fp)
	lw $t2,-360($fp)
	or $t0,$t1,$t2
	sw $t0,-352($fp)
	j L_54
L_55:
	lw $t1,-356($fp)
	sw $t1,-352($fp)
L_54:
	lw $t1,-352($fp)
	beq $t1,$zero,L_52
	j L_48
L_52:
	lw $t1,-36($fp)
	sw $t1,-404($fp)
	la $t0,L_59
	sw $t0,-408($fp)
	lw $a1,-404($fp)
	lw $a0,-408($fp)
	jal str_compar
	sw $v0,-396($fp)
	lw $t1,-396($fp)
	seq $t0,$t1,$zero
	sw $t0,-396($fp)
	lw $t1,-396($fp)
	beq $t1,$zero,L_56
	j L_58
L_56:
	lw $t1,-36($fp)
	sw $t1,-412($fp)
	la $t0,L_60
	sw $t0,-416($fp)
	lw $a1,-412($fp)
	lw $a0,-416($fp)
	jal str_compar
	sw $v0,-400($fp)
	lw $t1,-400($fp)
	seq $t0,$t1,$zero
	sw $t0,-400($fp)
	lw $t1,-396($fp)
	lw $t2,-400($fp)
	or $t0,$t1,$t2
	sw $t0,-392($fp)
	j L_57
L_58:
	lw $t1,-396($fp)
	sw $t1,-392($fp)
L_57:
	lw $t1,-392($fp)
	seq $t0,$t1,$zero
	sw $t0,-388($fp)
	lw $t1,-352($fp)
	lw $t2,-388($fp)
	or $t0,$t1,$t2
	sw $t0,-348($fp)
	lw $t1,-348($fp)
	beq $t1,$zero,L_49
	j L_48
L_49:
	lw $t1,-36($fp)
	sw $t1,-420($fp)
	la $t0,L_61
	sw $t0,-424($fp)
	lw $a1,-420($fp)
	lw $a0,-424($fp)
	jal str_compar
	sw $v0,-4($fp)
	lw $t1,-4($fp)
	seq $t0,$t1,$zero
	sw $t0,-4($fp)
L_11:
	lw $t1,-4($fp)
	sw $t1,-428($fp)
	lw $t1,-428($fp)
	beq $t1,$zero,L_10
	j L_9
L_10:
	la $t0,L_62
	sw $t0,-436($fp)
	li $v0,4
	lw $a0,-436($fp)
	syscall
	la $t0,L_2
	sw $t0,-432($fp)
	li $v0,4
	lw $a0,-432($fp)
	syscall
	la $t0,L_63
	sw $t0,-40($fp)
	la $t0,L_64
	sw $t0,-44($fp)
	la $t0,L_65
	sw $t0,-448($fp)
	lw $a0,-448($fp)
	jal str_length
	sw $v0,-440($fp)
	lw $t1,-8($fp)
	sw $t1,-456($fp)
	lw $a0,-456($fp)
	jal int_to_str
	sw $v0,-452($fp)
	lw $a0,-452($fp)
	jal str_length
	sw $v0,-444($fp)
	lw $t1,-440($fp)
	lw $t2,-444($fp)
	add $t0,$t1,$t2
	sw $t0,-48($fp)
	la $t0,L_66
	sw $t0,-468($fp)
	lw $a0,-468($fp)
	jal str_length
	sw $v0,-460($fp)
	lw $t1,-12($fp)
	sw $t1,-476($fp)
	lw $a0,-476($fp)
	jal int_to_str
	sw $v0,-472($fp)
	lw $a0,-472($fp)
	jal str_length
	sw $v0,-464($fp)
	lw $t1,-460($fp)
	lw $t2,-464($fp)
	add $t0,$t1,$t2
	sw $t0,-52($fp)
	lw $t1,-52($fp)
	sw $t1,-480($fp)
	lw $t1,-48($fp)
	sw $t1,-484($fp)
	lw $t1,-480($fp)
	lw $t2,-484($fp)
	blt $t1,$t2,L_67
	j L_68
L_67:
	la $t0,L_70
	sw $t0,-488($fp)
	lw $t1,-48($fp)
	sw $t1,-496($fp)
	lw $t1,-52($fp)
	sw $t1,-500($fp)
	lw $t1,-496($fp)
	lw $t2,-500($fp)
	sub $t0,$t1,$t2
	sw $t0,-492($fp)
	lw $a1,-488($fp)
	lw $a0,-492($fp)
	jal str_repeat
	sw $v0,-44($fp)
	j L_69
L_68:
	lw $t1,-48($fp)
	sw $t1,-504($fp)
	lw $t1,-52($fp)
	sw $t1,-508($fp)
	lw $t1,-504($fp)
	lw $t2,-508($fp)
	blt $t1,$t2,L_71
	j L_72
L_71:
	la $t0,L_74
	sw $t0,-512($fp)
	lw $t1,-52($fp)
	sw $t1,-520($fp)
	lw $t1,-48($fp)
	sw $t1,-524($fp)
	lw $t1,-520($fp)
	lw $t2,-524($fp)
	sub $t0,$t1,$t2
	sw $t0,-516($fp)
	lw $a1,-512($fp)
	lw $a0,-516($fp)
	jal str_repeat
	sw $v0,-40($fp)
	j L_73
L_72:
	nop
L_73:
L_69:
	la $t0,L_75
	sw $t0,-544($fp)
	lw $t1,-40($fp)
	sw $t1,-548($fp)
	lw $a0,-544($fp)
	lw $a1,-548($fp)
	jal str_concat
	sw $v0,-536($fp)
	lw $t1,-8($fp)
	sw $t1,-552($fp)
	lw $a0,-552($fp)
	jal int_to_str
	sw $v0,-540($fp)
	lw $a0,-536($fp)
	lw $a1,-540($fp)
	jal str_concat
	sw $v0,-532($fp)
	li $v0,4
	lw $a0,-532($fp)
	syscall
	la $t0,L_2
	sw $t0,-528($fp)
	li $v0,4
	lw $a0,-528($fp)
	syscall
	la $t0,L_76
	sw $t0,-572($fp)
	lw $t1,-44($fp)
	sw $t1,-576($fp)
	lw $a0,-572($fp)
	lw $a1,-576($fp)
	jal str_concat
	sw $v0,-564($fp)
	lw $t1,-12($fp)
	sw $t1,-580($fp)
	lw $a0,-580($fp)
	jal int_to_str
	sw $v0,-568($fp)
	lw $a0,-564($fp)
	lw $a1,-568($fp)
	jal str_concat
	sw $v0,-560($fp)
	li $v0,4
	lw $a0,-560($fp)
	syscall
	la $t0,L_2
	sw $t0,-556($fp)
	li $v0,4
	lw $a0,-556($fp)
	syscall
main_done:
	lw $ra,-584($fp)
	lw $fp,-588($fp)
	addi $sp,$sp,608
	jr $ra
random:
	sw $ra,-40($sp)
	sw $fp,-44($sp)
	move $fp, $sp
	addi $sp,$sp,-64
	li $t0,42
	sw $t0,-4($fp)
	la $t0,L_7
	sw $t0,-24($fp)
	lw $t1,-4($fp)
	sw $t1,-32($fp)
	lw $a0,-32($fp)
	jal int_to_str
	sw $v0,-28($fp)
	lw $a0,-24($fp)
	lw $a1,-28($fp)
	jal str_concat
	sw $v0,-16($fp)
	la $t0,L_8
	sw $t0,-20($fp)
	lw $a0,-16($fp)
	lw $a1,-20($fp)
	jal str_concat
	sw $v0,-12($fp)
	li $v0,4
	lw $a0,-12($fp)
	syscall
	la $t0,L_2
	sw $t0,-8($fp)
	li $v0,4
	lw $a0,-8($fp)
	syscall
	lw $t1,-4($fp)
	sw $t1,-36($fp)
	lw $v0,-36($fp)
	j random_done
random_done:
	lw $ra,-40($fp)
	lw $fp,-44($fp)
	addi $sp,$sp,64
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
