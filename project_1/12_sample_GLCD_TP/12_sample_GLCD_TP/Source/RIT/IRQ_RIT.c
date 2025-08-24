/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../led/led.h"
#include <stdio.h>
#include "../GLCD/GLCD.h"
#include "../TouchPanel/TouchPanel.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void checkToMove(uint32_t);
void terminateP();
void checkState(int, int, int);
void printStatements(int , int );
int checkTeleport(int, int);
volatile int down=0;
extern ball_x;
extern ball_y;
extern labyrinth[34][40];
int directionFlag;
extern lives;
int score=0,threshold=1000, countPills=240;
void printTimer(int);
extern countTimer;
int countStat = 0;

void RIT_IRQHandler (void)
{
	
			//if the function is paused I stop the motion untill it is unpaused
			if(directionFlag == -1){
				directionFlag = -1;
				
			}
			else{
				//define flags for the joystick direction
						if ((LPC_GPIO1->FIOPIN & (1 << 29)) == 0) {
					// Joystick is pressed "Up"
					directionFlag = 0;
			}

			else if ((LPC_GPIO1->FIOPIN & (1 << 28)) == 0) {
					// Joystick is pressed "Right"
				directionFlag = 1;
			}

			else if ((LPC_GPIO1->FIOPIN & (1 << 27)) == 0) {
					// Joystick is pressed "Left"
				directionFlag = 2;
			}

			else if ((LPC_GPIO1->FIOPIN & (1 << 26)) == 0) {
					// Joystick is pressed "Down"
				directionFlag = 3;
			}
			//call checkToMove which according to the flag it moves the pacman
			checkToMove(directionFlag);
			}

			
}
#define BLACK 0x0000

void checkToMove(uint32_t directionFlag){
	if(directionFlag == 0){
		//pacman up
		int coord=0;
			
		if(((ball_x/8)-1)>=0 && (labyrinth[(ball_x/8)-1][ball_y/6] == 0 || labyrinth[(ball_x/8)-1][ball_y/6] == 2 || labyrinth[(ball_x/8)-1][ball_y/6] == 3)){
					//call updatePoint
			
			if(labyrinth[(ball_x/8)-1][ball_y/6] == 2){ //check if the pill is normal pill
					LCD_SetPoint(ball_y,ball_x, BLACK);
					
					labyrinth[(ball_x/8)-1][ball_y/6] = 0; //update pill coord to 0 inorder to remove it
					countPills--;
					score+=10;
			}
			
			if(labyrinth[(ball_x/8)-1][ball_y/6] == 3){//check if the pill is power pill
					LCD_DeleteDenseBall(ball_y,ball_x);
					labyrinth[(ball_x/8)-1][ball_y/6] = 0;	//update pill coord to 0 inorder to remove it
					countPills--;
					score+=50;
			}
			
			
			//call DrawBall
			LCD_DeleteDenseBall(ball_y,ball_x);
			coord = (ball_x/8)-1;
			ball_x = coord*8;
			DrawYellowDenseBall(ball_y,ball_x);
			
			//check program State;
			checkState(countPills,lives,score);
			if(score >= threshold){ //increase the lives if score increased by 1000 each time
				lives+=1;
				threshold+=1000;
			}			
			
		}
	}
	if(directionFlag == 1){
		//Right
		int coord=0;
			
		if(((ball_y/6)+1)<40 &&labyrinth[ball_x/8][(ball_y/6)+1] == 0 || labyrinth[ball_x/8][(ball_y/6)+1] == 2 || labyrinth[ball_x/8][(ball_y/6)+1] == 3){
						//call updatePoint
			if(labyrinth[ball_x/8][(ball_y/6)+1] == 2){
				LCD_SetPoint(ball_y,ball_x, BLACK);
				labyrinth[ball_x/8][(ball_y/6)+1] = 0;
					countPills--;
					score+=10;
			}
			if(labyrinth[ball_x/8][(ball_y/6)+1] == 3){
				LCD_DeleteDenseBall(ball_y,ball_x);
				labyrinth[ball_x/8][(ball_y/6)+1] = 0;
					countPills--;
					score+=50;
			}			
			//call DrawBall
			LCD_DeleteDenseBall(ball_y,ball_x);
			
			
			if(checkTeleport(ball_x/8,(ball_y/6)+1) == 1){  //check teleport on right 
					ball_y = 0;
					DrawYellowDenseBall(ball_y,ball_x);
			}
			else if(checkTeleport(ball_x/8,(ball_y/6)+1) == 2){ 
					ball_y = 39*6;
					coord = (ball_y/6);
					ball_y = coord*6;
				
					DrawYellowDenseBall(ball_y,ball_x);
			}
			else if(checkTeleport(ball_x/8,(ball_y/6)+1) == 0){
				coord = (ball_y/6)+1;
				ball_y = coord*6;

				DrawYellowDenseBall(ball_y,ball_x);
			}
			
					//check program State;
			checkState(countPills,lives,score);
			if(score >= threshold){
				lives+=1;
				threshold+=1000;
			}					

			
		}
		
	}
	if(directionFlag == 2){
		//left
		int coord=0;
		if(((ball_y/6)-1)>0 &&labyrinth[ball_x/8][(ball_y/6)-1] == 0 || labyrinth[ball_x/8][(ball_y/6)-1]== 2 || labyrinth[ball_x/8][(ball_y/6)-1]== 3){
								//call updatePoint
			if(labyrinth[ball_x/8][(ball_y/6)-1] == 2){
				LCD_SetPoint(ball_y,ball_x, BLACK);
				labyrinth[ball_x/8][(ball_y/6)-1] = 0;
					countPills--;
					score+=10;
			}
			if(labyrinth[ball_x/8][(ball_y/6)-1] == 3){
				LCD_DeleteDenseBall(ball_y,ball_x);
				labyrinth[ball_x/8][(ball_y/6)-1] = 0;
					countPills--;
					score+=50;
			}			
			//call DrawBall
			LCD_DeleteDenseBall(ball_y,ball_x);
			if(checkTeleport(ball_x/8,(ball_y/6)-1) == 1){ //check teleport on left
					ball_y = 0;
					DrawYellowDenseBall(ball_y,ball_x);
			}
			else if(checkTeleport(ball_x/8,(ball_y/6)-1) == 2){
					ball_y = 39*6;
					coord = (ball_y/6);
					ball_y = coord*6;
				
					DrawYellowDenseBall(ball_y,ball_x);
			}
			else if(checkTeleport(ball_x/8,(ball_y/6)-1) == 0){
				coord = (ball_y/6)-1;
				ball_y = coord*6;

				DrawYellowDenseBall(ball_y,ball_x);
			}
			//check program State;
			checkState(countPills,lives,score);
			if(score >= threshold){
				lives+=1;
				threshold+=1000;
			}					
		
		}
		
	}
	if(directionFlag == 3){
		//down
			int coord=0;
		if(((ball_x/8)+1)<40 &&labyrinth[(ball_x/8)+1][(ball_y/6)] == 0 || labyrinth[(ball_x/8)+1][(ball_y/6)] == 2 || labyrinth[(ball_x/8)+1][(ball_y/6)] == 3){
				//call updatePoint
			if( labyrinth[(ball_x/8)+1][(ball_y/6)]== 2){
				LCD_SetPoint(ball_y,ball_x, BLACK);
				labyrinth[(ball_x/8)+1][ball_y/6] = 0;
					countPills--;
					score+=10;
			}
			if( labyrinth[(ball_x/8)+1][(ball_y/6)]== 3){
				LCD_DeleteDenseBall(ball_y,ball_x);
				labyrinth[(ball_x/8)+1][ball_y/6] = 0;
					countPills--;
					score+=10;
			}	
			
			//call DrawBall
			LCD_DeleteDenseBall(ball_y,ball_x);
			coord = (ball_x/8) +1 ;
			ball_x = coord*8;
			DrawYellowDenseBall(ball_y,ball_x);
			
			//check program State;
			checkState(countPills,lives,score);
		
			if(score >= threshold){
				lives+=1;
				threshold+=1000;
			}			
			
		}
	}
	if(directionFlag == -1){ //game paused
		int i,countE=0;
		for(i=0;i<60*60*60;i++){
			countE++;
		}
	}
	else if(directionFlag == -2 && countPills > 0){ //when  timer 0 is zero
			char buffer[50];  // Buffer to hold the final string
			LCD_Clear(Black);
			sprintf(buffer, "Game Over.");  // Create the final string
			GUI_Text(100, 132, (uint8_t *)buffer, Red, Black);  // Pass the string to GUI_Text
			__ASM("wfi");
	}
	
	if(countStat == 10000){
		printStatements(lives,score);
		countStat = 0;
	}
	countStat++;
	

	//printStatements(lives,score);
	//printTimer(LPC_TIM0->TC);
	
}

void checkState(int countPills, int lives, int score){
	if(countPills == 0 && lives > 0){
			char buffer[50];  // Buffer to hold the final string
			LCD_Clear(Black);
			sprintf(buffer, "Victory!");  // Create the final string
			GUI_Text(100, 132, (uint8_t *)buffer, Green, Black);  // Pass the string to GUI_Text
			__ASM("wfi");
	}
	else if(lives == 0){
			char buffer[50];  // Buffer to hold the final string
			LCD_Clear(Black);
			sprintf(buffer, "Game Over.");  // Create the final string
			GUI_Text(100, 132, (uint8_t *)buffer, Red, Black);  // Pass the string to GUI_Text
			__ASM("wfi");
	}
}

void terminateP(){
	 LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	return;
}

void printStatements(int lives, int score){
	int score_x = 2;
	int score_y = 20;
	int live_x = 2;
	int live_y = 300;
	PrintScore(score_x,score_y,score, White, Black	);
	PrintLives(live_x,live_y, lives);
}

int checkTeleport(int x, int y){
	
	if(x == 18 && y == 0){
		return 2;
	}
	else if(x == 18 && y == 39){
		return 1;
	}
	else{
		return 0;
	}

}
void printTimer(int time){
			char buffertim[100];  // Buffer to hold the final string
			sprintf(buffertim, "Game Over in %d", time);  // Create the final string
			GUI_Text(2, 35, (uint8_t *)buffertim, White, Black);  // Pass the string to GUI_Text
}


/******************************************************************************
**                            End Of File
******************************************************************************/
