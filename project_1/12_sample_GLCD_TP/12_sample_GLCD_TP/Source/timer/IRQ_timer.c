/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include "../TouchPanel/TouchPanel.h"
#include <stdio.h> /*for sprintf*/

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
extern directionFlag;
extern int lives,score;
extern void printTimer(int);
extern void printStatements(int lives, int score);
int countTimer = 60;
void TIMER0_IRQHandler (void)
{
	
	//each time it executes it checks if the countTimer > 0 which represent the 60 sec
	if(countTimer > 0){
	
		printTimer(countTimer);
		
		if(directionFlag != -1){ //check if the game paused do not decrease the timer
			countTimer--;
		}
	}
	if(countTimer == 0){ //if the game reaches 0 sec it modify the flag to -2 the we check the game state 
		directionFlag = -2;
		checkToMove(directionFlag);
	}

  LPC_TIM0->IR = 1;			/* clear interrupt flag */

}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
	
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
