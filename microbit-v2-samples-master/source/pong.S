.global update_ball_position_assembly
update_ball_position_assembly:
	
	@ Might have to create arrays here as a sample in _start: then branch and link to update_ball_position_assembly:
	
	@ r0 has address of ball
	@ r1 has address of ball_direction
	@ r2 has address of paddleX
    @ r3 has address of gamePause
	
	@ r4 has ball[1]
	@ r5 has ball_direction[1]
	@ r6 has paddleX[1] (not yet) & temporary
	
	@ r7 has a 0 or 1 or temporary
	
	@ If I get an error maybe I have to reload the [1] every time I check its value, to make sure it's the newest one
	
	@ I think I have a lot of mistakes, not using [] for value of (r0,r1,r2,r3 mostly)

	push {r4, r5, r6, r7}
	ldr r4, [r0, #4] @ load ball[1] into r4
	cmp r4, #4
	blt lessthan

	@ if greater than, then go to lost (cannot bge lost: too far)
	ldr r7, =lost
	bx r7


	lessthan:
	ldr r7, [r0] @ load ball[0] to r7
	cmp r7, #0 @ compare ball[0] with 0
	bne elif1
	cmp r4, #3 @ compare ball[1] with 3
	bne elif1
	
	ldr r7, [r2] @ load paddleX[0] to r7
	cmp r7, #0 @ compare paddleX[0] with 0
	beq eq1
	cmp r7, #1 @ compare paddleX[0] with 1 
	bne elif1
	eq1:
		mov r7, #1
		str r7, [r1] @ ball_direction[0] = 1
        mov r7, #0
		str r7, [r1, #4] @ ball_direction[1] = 0

		ldr r7, [r3] @ load gamePause's value to r7
		sub r7, #50 @ subtract 50 from gamePause's value
		str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
		b END
	
	
	elif1:
		ldr r7, [r0] @ load ball[0] into r7
		cmp r7, #4 @ compare ball[0] with 4
		bne elif2
		cmp r4, #3 @ compare ball[1] with 3
		bne elif2

		ldr r7, [r2] @ load paddleX[0] into r7
		cmp r7, #3 @ compare paddleX[0] with 3
		beq eq2
		cmp r7, #2 @ compare paddleX[0] with 2
		bne elif2
		eq2:
			mov r7, #0
			str r7, [r1] @ ball_direction[0] = 0
			str r7, [r1, #4] @ ball_direction[1] = 0

			ldr r7, [r3] @ load gamePause's value to r7
			sub r7, #50 @ subtract 50 from gamePause's value
			str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
			b END
	
	elif2:
		ldr r7, [r0] @ load ball[0] into r7
		cmp r7, #4 @ compare ball[0] with 4
		bne elif3
		cmp r4, #0 @ compare ball[1] with 0
		bne elif3
		mov r7, #0
		str r7, [r1] @ ball_direction[0] = 0
		mov r7, #1
		str r7, [r1, #4] @ ball_direction[1] = 1
		b END
	
	elif3:
		ldr r7, [r0] @ load ball[0] into r7
		cmp r7, #0 @ compare ball[0] with 0
		bne else
		cmp r4, #0 @ compare ball[1] with 0
		bne else
		mov r7, #1
		str r7, [r1] @ ball_direction[0] = 1
		str r7, [r1, #4] @ ball_direction[1] = 1
		b END
	
	else:
		ldr r7, [r1] @ load ball_direction[0] into r7
		cmp r7, #1 @ compare ball_direction[0] with 1
		bne elif4
		ldr r7, [r0] @ load ball[0] into r7
		cmp r7, #4 @ compare ball[0] with 4
		bne elif4
		mov r7, #0
		str r7, [r1] @ ball_direction[0] = 0
		b END
		
		elif4:
			ldr r5, [r1, #4] @ load ball_direction[1] to r5
			cmp r5, #0
			bne elif5
			cmp r4, #0 @ compare ball[1] with 0
			bne elif5
			mov r7, #1
			str r7, [r1, #4] @ ball_direction[1] = 1
			b END
			
		elif5:
			ldr r7, [r1] @ load ball[0] into r7
			cmp r7, #0 @ compare ball_direction[0] with 0
			bne elif6
			ldr r7, [r0] @ load ball[0] into r7
			cmp r7, #0 @ compare ball[0] with 0
			bne elif6
			mov r7, #1
			str r7, [r1] @ ball_direction[0] = 1
			b END
			
		elif6: @ stopped double check here (If I get an error good luck lmao :))
			ldr r7, [r2] @ load the value of paddleX[0]
			sub r7, #1
			ldr r6, [r0] @ load ball[0] to r6
			cmp r7, r6 @ compare paddleX[0] - 1 with ball[0]
			bne elif7
			cmp r4, #3 @ compare ball[1] with 3
			bne elif7
			cmp r5, #1 @ compare ball_direction[1] with 1
			bne elif7
			ldr r7, [r1] @ load ball_direction[0] into r7
			cmp r7, #1 @ compare ball_direction[0] with 1
			bne elif7

			mov r7, #0
			str r7, [r1] @ ball_direction[0] = 0
			str r7, [r1, #4] @ ball_direction[1] = 0
			ldr r7, [r3] @ load gamePause's value to r7
			sub r7, #50 @ subtract 50 from gamePause's value
			str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
			b END


		elif7:
			ldr r6, [r2, #4] @ load the value of paddleX[1]
			add r6, #1
			ldr r7, [r0] @ load ball[0] to r7
			cmp r6, r7 @ compare paddleX[1] + 1 with ball[0]
			bne elif8
			cmp r4, #3 @ compare ball[1] with 3
			bne elif8
			cmp r5, #1 @ compare ball_direction[1] with 1
			bne elif8
			ldr r7, [r1] @ load ball_direction[0] into r7
			cmp r7, #0 @ compare ball_direction[0] with 0
			bne elif8

			mov r7, #1
			str r7, [r1] @ ball_direction[0] = 1
			mov r7, #0
			str r7, [r1, #4] @ ball_direction[1] = 0
			ldr r7, [r3] @ load gamePause's value to r7
			sub r7, #50 @ subtract 50 from gamePause's value
			str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
			b END			
			
		elif8:
			ldr r7, [r1] @ load ball_direction[0] into r7
			cmp r7, #1
			bne elif9
			ldr r7, [r0] @ load ball[0] into r7
			add r7, #1
			ldr r6, [r2, #4] @ load paddleX[1] into r6 (again since we might've changed it (added 1))
			cmp r6, r7 @ compare paddleX[1] with ball[0] + 1
			bne elif9
			cmp r4, #3 @ compare ball[1] with 3
			bne elif9

			mov r7, #0
			str r7, [r1, #4] @ ball_direction[1] = 0
			ldr r7, [r3] @ load gamePause's value to r7
			sub r7, #50 @ subtract 50 from gamePause's value
			str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
			b END


		elif9:
			ldr r7, [r1] @ load ball_direction[0] into r7
			cmp r7, #0
			bne END
			ldr r7, [r0] @ load ball[0] into r7
			sub r7, #1
			ldr r6, [r2] @ load paddleX[0] into r6
			cmp r6, r7 @ compare paddleX[0] with ball[0] - 1
			bne END
			cmp r4, #3 @ compare ball[1] with 3
			bne END

			mov r7, #0
			str r7, [r1, #4] @ ball_direction[1] = 0
			ldr r7, [r3] @ load gamePause's value to r7
			sub r7, #50 @ subtract 50 from gamePause's value
			str r7, [r3] @ store the subtracted value back to gamePause (memory location of gamePause)
			b END


	
	lost:
	mov r0, #1 @ store return value as 1 (r0 is return register)
	b END @ might be unnecessary if nothing under here (just add b end above lost then)
	
	mov r0, #0

	END:
		@ Change ball position
		ldr r4, [r1] @ load ball_direction[0] into r4
		cmp r4, #0
		beq equals1

		@ ball[0]++
		ldr r6, [r0] @ load ball[0] to r6
		add r6, #1
		str r6, [r0] @ store ball[0]++
		b branch

	equals1:
		@ ball[0]--  {equals}
		ldr r6, [r0] @ load ball[0] to r6
		sub r6, #1
		str r6, [r0] @ store ball[0]--

	branch:
		ldr r5, [r1, #4] @ load ball_direction[1] into r5
		cmp r5, #0
		beq equals2

		@ ball[1]++
		ldr r6, [r0, #4] @ load ball[1] to r6
		add r6, #1
		str r6, [r0, #4] @ store ball[1]++
		b return

	equals2:
		@ ball[1]-- {equals}
		ldr r6, [r0, #4] @ load ball[1] to r6
		sub r6, #1
		str r6, [r0, #4] @ store ball[1]--
	
	return:
		pop {r4, r5, r6, r7}
		bx lr @ or mov pc, lr