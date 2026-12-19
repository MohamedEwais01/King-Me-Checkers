//
//  Checkers.hpp
//  emptyExample
//
//  Created by Mohamed Rafi Ewais on 12/11/26.
//

#pragma once

#include "ofMain.h"

class Checkers
{
public:
	//---------------- Object Declarations & Initialization
	
	/*-------------------------------------------------------------------
								User Interface
	 --------------------------------------------------------------------*/
	int count_plays = 0;		//useful for alternating plays between both users
	int selected_row_i = -1;		//useful for alternating between mouse clicks
	int selected_column_j = -1;		// and stores the indices of the selected checker
	bool must_jump_again = false;  // True when the same checker must make another jump before the turn ends.

	/*------- useful for storing the state of each square on the checkerboard -------*/
	int board[8][8] = {{0, 2, 0, 2, 0, 2, 0, 2},
					   {2, 0, 2, 0, 2, 0, 2, 0},
					   {0, 2, 0, 2, 0, 2, 0, 2},
					   {0, 0, 0, 0, 0, 0, 0, 0},
					   {0, 0, 0, 0, 0, 0, 0, 0},
					   {1, 0, 1, 0, 1, 0, 1, 0},
					   {0, 1, 0, 1, 0, 1, 0, 1},
					   {1, 0, 1, 0, 1, 0, 1, 0}};
	/* Each square stores 0 if empty,
	 1 for the player's checker,
	 2 for the opponent's checker.
	 3 for the player's king.
	 4 for the opponent's king. */

	/*---------------- Game Ending Conditions -----------------*/
	int pieces_captured_by_player = 0;
	int pieces_captured_by_opponent = 0;

	bool player_has_legal_move = false;
	bool opponent_has_legal_move = false;

	bool player_wins = false;
	bool opponent_wins = false;
	bool game_over = false;

	/*------------------ Rectangle (Board Game) -------------------*/
	ofRectangle r[8][8];
		// Grid coordinates in pixels
		int x_r[8];  // x-coordinate of each column's left edge
		int y_r[8];  // y-coordinate of each row's top edge

		//------------- Number of coordinates for each (x,y)
		int nx;
		int ny;

	//---------------- Method Declarations

	void setup();
	void update();
	void draw();

	void keyReleased(int key);
	void mouseReleased(int x, int y, int button);

	//---------------- Added Methods

	int sample(int x[], int min, int max, int step);
};
