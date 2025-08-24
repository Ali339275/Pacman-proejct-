#include "button.h"
#include "LPC17xx.h"
#include "RIT/RIT.h"
#include "GLCD.h" 
#include "AsciiLib.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int countIRQ = 0;
extern int directionFlag;
extern int labyrinth[34][40];
int previousState;

void EINT0_IRQHandler (void)	  	/* INT0														 */
{		
	// pause the game
	if(countIRQ == 0){
			previousState = directionFlag;
			directionFlag = -1;
			countIRQ =1;
		  char buffer[50];  // Buffer to hold the final string
			sprintf(buffer, "Pause.");  // Create the final string
			GUI_Text(100, 132, (uint8_t *)buffer, Green, Black);  // Pass the string to GUI_Text
			//checkToMove(directionFlag);
			
	}
	//unpause the game
	else if(countIRQ == 1){
		directionFlag = previousState;
		countIRQ=0;
		  char buffer[50];  // Buffer to hold the final string
			sprintf(buffer, "Pause.");  // Create the final string
			GUI_Text(100, 132, (uint8_t *)buffer, Black, Black);  // Pass the string to GUI_Text
		//checkToMove(directionFlag);
		 
	}

	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */

}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
	NVIC_DisableIRQ(EINT1_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4    &= ~(1 << 22);     /* GPIO pin selection */

	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{
	
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}
