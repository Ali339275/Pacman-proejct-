#include <stdio.h>
#include "../GLCD/GLCD.h"
#include "../TouchPanel/TouchPanel.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int ball_x, ball_y;
int lives = 1;


int totalReplacements = 0;

//function to generate random 6 points each time to represent them as power pills
static void replaceRandomTwosWithThrees(int labyrinth[34][40], int maxReplacements) {
				srand(time(NULL)); 
    int maxAttempts = 1000; // Limit attempts to avoid infinite loops

    while (totalReplacements < maxReplacements && maxAttempts > 0) {
        int row = rand() % (34 - 7) + 7;  // Random row between 7 and 33
        int column = rand() % (40 - 1) + 1;  // Random column between 1 and 39

        // Check if the position is `2` and replace it with `3`
        if (labyrinth[row][column] == 2) {
            labyrinth[row][column] = 3;
            totalReplacements++;
        }
        maxAttempts--;  // Prevent infinite loop
    }
}

//function to delay between prints to have correct schema
static void DelayUS(uint32_t cnt)
{
  uint32_t i;
  for(i = 0;i<cnt;i++)
  {
     uint8_t us = 12; /* 设置值为12，大约延1微秒 */    
     while (us--)     /* 延1微秒	*/
     {
       ;   
     }
  }
}
//maze matrix
    int labyrinth[34][40] = {
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
{1,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,1,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,1}, 
{1,0,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,2,1},
{1,2,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,0,1},
{1,0,2,0,2,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,2,0,2,1},
{1,0,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,0,1},
{1,2,0,2,0,2,2,1,1,0,2,0,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,0,2,0,1,1,2,2,0,2,0,2,1},
{1,1,1,1,1,1,2,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,1,1,2,1,1,1,1,1,1},
{2,0,2,0,2,0,2,0,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,2,0,2,0,2,0,2},
{1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,2,1,1,1,1,1,1},
{1,1,1,1,1,1,2,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,2,1,1,1,1,1,1},
{1,2,0,2,0,2,2,2,0,2,0,2,0,2,0,2,0,2,0,1,1,0,2,0,2,0,2,0,2,0,2,0,2,2,2,0,2,0,2,1},
{1,0,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,0,1,1,0,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,0,1},
{1,2,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,0,1,1,0,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,2,1},
{1,0,1,1,1,1,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,2,1,1,1,1,0,1},
{1,2,0,2,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,2,1,1,0,0,2,1},
{1,1,1,0,1,1,2,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,2,1,1,0,1,1,1},
{1,2,0,2,0,2,0,1,1,2,0,2,0,2,0,2,0,2,0,1,1,2,0,2,0,2,0,2,0,2,0,1,1,2,0,2,0,2,0,1},
{1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1},
{1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
{1,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,0,2,1},
{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

		
int i, j, count = 0;

//function to draw the maze
void drawing() {
		srand(time(NULL)); 
    replaceRandomTwosWithThrees(labyrinth,6);
    LCD_Clear(Black);

    for (i = 0; i < 34; i++) {
        for (j = 0; j < 40; j++) {
            uint16_t x = j * 6; // X-coordinate (scaled)
            uint16_t y = i * 8; // Y-coordinate (scaled)

            if (labyrinth[i][j] == 1) {
                // Draw a single line for the wall
                #ifndef SIMULATOR
                DelayUS(10 * 5);
                #else
                DelayUS(10 * 5);
                #endif
                LCD_DrawLine(x, y, x + 4, y, Blue); // Draw a horizontal line
								int line_x;
                // Update labyrinth matrix along the drawn line
                for (line_x = j; line_x < j + 1; line_x++) {
                    if (i < 34 && line_x < 40 && labyrinth[i][line_x] == 0) {
                        labyrinth[i][line_x] = 4; // Change value from 0 to 4
                    }
                }
            } else if (labyrinth[i][j] == 0) {
                // Black point for empty space
                #ifndef SIMULATOR
                DelayUS(10 * 5);
                #else
                DelayUS(10 * 5);
                #endif
                LCD_SetPoint(x, y, Black);
            } else if (labyrinth[i][j] == 2) {
                // Red point for specific marker
                #ifndef SIMULATOR
                DelayUS(10 * 5);
                #else
                DelayUS(10 * 5);
                #endif
                LCD_SetPoint(x, y, Red);
                count++;
            } else if (labyrinth[i][j] == 3) {
                // Orange dense ball for random replacements
                #ifndef SIMULATOR
                DelayUS(10 * 5);
                #else
                DelayUS(10 * 5);
                #endif
                DrawOrangeDenseBall(x, y);
                count++;
            }

            if (i == 10 && j == 18) {
                // Yellow dense ball for the player's position
                DrawYellowDenseBall(x, y);
                ball_x = y; // Store the player's ball Y-coordinate
                ball_y = x; // Store the player's ball X-coordinate
            }
        }
    }
}
		
