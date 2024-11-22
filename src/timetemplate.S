# timetemplate.S
# Written 2015 by F Lundevall
# Ported 2024/06 by W Szczerek (from MIPS to RISC-V)
# Copyright abandonded - this file is in the public domain.

#############################################################
# Choose the macro syntax for RARS or DTEK-V board.         #
# The syntax for RARS is probably due to its MIPS heritage. #
#############################################################
###################
# Macros for RARS #
###################
#.macro	PUSH (%reg)
#	addi	sp,sp,-4
#	sw	%reg,0(sp) 
#.end_macro
#
#.macro	POP (%reg)
#	lw	%reg,0(sp)
#	addi	sp,sp,4
#.end_macro
###################
# Macros for DTEK #
###################
.macro	PUSH reg
	addi sp,sp,-4
	sw \reg,0(sp) 
.endm

.macro	POP reg
	lw	\reg,0(sp)
	addi	sp,sp,4
.endm
#############################################################

	.data
	.align 2
mytime:	.word 	0x5957
timstr:	.asciz 	"text more text lots of text\0"
	.text
	.globl timetemplate, tick, time2string, delay, display_string

# Function for displaying a string with a newline at the end	
display_string:	
	li a7,4
	ecall
	li a0, 10
	li a7,11
	ecall
	jr ra
	
timetemplate:
	la	a0, timstr
	jal     display_string
	
	# wait a little
	li	a0, 1000	# ms
	jal	delay
	
	# call tick
	la 	a0, mytime
	jal	tick
	
	# call your function time2string
	la	a0, timstr
	la	t0, mytime
	lw	a1, 0(t0)
	jal	time2string
	
	# go back and do it all again
	j	timetemplate

	
# tick: update time pointed to by $a0
tick:	lw	t0, 0(a0)	# get time
	addi	t0, t0, 1	# increase
	andi	t1, t0, 0xf	# check lowest digit
	sltiu	t2, t1, 0xa	# if digit < a, okay
	bnez	t2, tiend
	addi	t0, t0, 0x6	# adjust lowest digit
	
	andi	t1, t0, 0xf0	# check next digit
	sltiu	t2, t1, 0x60	# if digit < 6, okay
	bnez	t2, tiend
	addi	t0, t0, 0xa0	# adjust digit
	
	li	t3, 0xF
	slli	t3, t3, 0x8
	and	t1, t0, t3	# check minute digit
	addi	t3, x0, 0xA
	slli	t3, t3, 0x8
	slt	t2, t1, t3	# if digit < a, okay
	bnez	t2, tiend
	addi	t0, t0, 0x600	# adjust digit - this one's okay, it's lower than 0x7FF 
	
	li	t3, 0xF
	slli	t3, t3, 0xC
	and	t1, t0, t3	# check last digit
	addi	t3, x0, 0x6
	slli	t3, t3, 0xC
	slt	t2, t1, t3	# if digit < 6, okay
	bnez	t2, tiend
	
	li	t3, 0xA
	slli	t3, t3, 0xC
	add	t0, t0, t3	# adjust last digit
tiend:	sw	t0,0(a0)	# save updated result
	jr	ra		# return

#########################################################
# Place for your functions: time2string, hex2asc, delay.#
#########################################################


hexasc:
	li t0, 10   # Set t0 to 10 to compare in the next line
	
	li t1, 0x0000000F  # Bitmasking everything except the last 4 bits
	
	and a0, a0, t1

	blt a0, t0, L1   #  Compares if a0 is less than 10
	
	addi a0, a0, 7    #  For 0-9 you need to add 48 to get the right ascII code, for 10-15 it is 48 + 7 = 55 since they are represented by letters, here we add 7 if it is 10 or more
	
L1:			# Skips here if a0 is less than 10
			
	addi a0, a0, 48  #  Adds 48 either way which gives 0-9 +48 and 10-15 a total of 7 + 48 = 55
	
	jr ra   # return to original function



delay:

	ble a0, zero, SKIP

LOOP1:
	addi a0, a0, -1
	
	li t0, 525
	
	LOOP2:
		addi t0, t0, -1
		
		bnez t0, LOOP2
		
	bnez a0, LOOP1

SKIP:

	jr ra


time2string:
	
	PUSH ra
	
	PUSH s0
	
    	mv s0, a0
    	
    	srli a0, a1, 12 #a1 not changed

    	jal hexasc

  	sb a0, 0(s0) # Set at address s0 index 0 the minute
  	
    	srli a0, a1, 8

    	jal hexasc

    	sb a0, 1(s0)

    	li a0, 58 #:

    	sb a0, 2(s0)

    	srli a0, a1, 4
    	
    	jal hexasc

    	sb a0, 3(s0)

    	mv a0, a1

    	jal hexasc

    	sb a0, 4(s0)

    	li a0, 0 #nul

    	sb a0, 5(s0)

	mv a0, s0

	POP s0

    	POP ra
    	
    	jr ra
