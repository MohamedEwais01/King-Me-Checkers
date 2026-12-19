//
//  Checkers.cpp
//  emptyExample
//
//  Created by Mohamed Rafi Ewais on 12/11/26.
//

#include "Checkers.hpp"

//--------------------------------------------------------------
int Checkers::sample(int x[], int min, int max, int step)
{
	int n;
	n = (max - min)/step + 1;
	
	for (int i = 0; i < n; i++)
	{
		x[i] = min + step * i;
	}
	
	return(n);
}

//--------------------------------------------------------------
void Checkers::setup()
{
	/*--------- background settings & Circle resolution ---------*/
	ofSetWindowShape(1000, 800);
	ofBackground(0);
	ofSetCircleResolution(200);
	
	/*---------- 2D-Sampling/Designing the checkerboard's grid coordinates ---------*/
	nx = sample(x_r, 0, 700, 100);
	ny = sample(y_r, 0, 700, 100);
	
	for(int i = 0; i < ny; i++)
	{
		for(int j = 0; j < nx; j++)
		{
			r[i][j].set(x_r[j], y_r[i], 100, 100);
		}
	}
}

//--------------------------------------------------------------
void Checkers::update()
{
	if (game_over == false && must_jump_again == false)
	{
		// Reset both variables before checking the entire board.
		player_has_legal_move = false;
		opponent_has_legal_move = false;

		for (int i = 0; i < ny; i++)
		{
			for (int j = 0; j < nx; j++)
			{
				/*-------------------- Player --------------------*/

				if (board[i][j] == 1 || board[i][j] == 3)
				{
					/*------------------------------------------------
					 Check whether the player's checker can move
					 diagonally forward into an empty square.
					 Kings can also move diagonally backward.
					------------------------------------------------*/

					if ((i >= 1 && j >= 1 &&
						 board[i - 1][j - 1] == 0) ||

						(i >= 1 && j <= 6 &&
						 board[i - 1][j + 1] == 0) ||

						(board[i][j] == 3 &&
						((i <= 6 && j >= 1 &&
						  board[i + 1][j - 1] == 0) ||

						 (i <= 6 && j <= 6 &&
						  board[i + 1][j + 1] == 0))))
					{
						player_has_legal_move = true;
					}

					/*------------------------------------------------
					 Check whether the player's checker or king
					 can capture an opponent's checker or king.
					------------------------------------------------*/

					if ((i >= 2 && j >= 2 &&
						 board[i - 1][j - 1] != 0 &&
						 board[i - 1][j - 1] % 2 == 0 &&
						 board[i - 2][j - 2] == 0) ||

						(i >= 2 && j <= 5 &&
						 board[i - 1][j + 1] != 0 &&
						 board[i - 1][j + 1] % 2 == 0 &&
						 board[i - 2][j + 2] == 0) ||

						(board[i][j] == 3 &&
						((i <= 5 && j >= 2 &&
						  board[i + 1][j - 1] != 0 &&
						  board[i + 1][j - 1] % 2 == 0 &&
						  board[i + 2][j - 2] == 0) ||

						 (i <= 5 && j <= 5 &&
						  board[i + 1][j + 1] != 0 &&
						  board[i + 1][j + 1] % 2 == 0 &&
						  board[i + 2][j + 2] == 0))))
					{
						player_has_legal_move = true;
					}
				}

				/*------------------- Opponent -------------------*/

				if (board[i][j] == 2 || board[i][j] == 4)
				{
					/*------------------------------------------------
					 Check whether the opponent's checker can move
					 diagonally downward into an empty square.
					 Kings can also move diagonally upward.
					------------------------------------------------*/

					if ((i <= 6 && j >= 1 &&
						 board[i + 1][j - 1] == 0) ||

						(i <= 6 && j <= 6 &&
						 board[i + 1][j + 1] == 0) ||

						(board[i][j] == 4 &&
						((i >= 1 && j >= 1 &&
						  board[i - 1][j - 1] == 0) ||

						 (i >= 1 && j <= 6 &&
						  board[i - 1][j + 1] == 0))))
					{
						opponent_has_legal_move = true;
					}

					/*------------------------------------------------
					 Check whether the opponent's checker or king
					 can capture a player's checker or king.
					------------------------------------------------*/

					if ((i <= 5 && j >= 2 &&
						 board[i + 1][j - 1] % 2 == 1 &&
						 board[i + 2][j - 2] == 0) ||

						(i <= 5 && j <= 5 &&
						 board[i + 1][j + 1] % 2 == 1 &&
						 board[i + 2][j + 2] == 0) ||

						(board[i][j] == 4 &&
						((i >= 2 && j >= 2 &&
						  board[i - 1][j - 1] % 2 == 1 &&
						  board[i - 2][j - 2] == 0) ||

						 (i >= 2 && j <= 5 &&
						  board[i - 1][j + 1] % 2 == 1 &&
						  board[i - 2][j + 2] == 0))))
					{
						opponent_has_legal_move = true;
					}
				}
			}
		}

		/*---------------- Determine the Winner ----------------*/

		// The player wins if the opponent has no remaining
		// pieces or cannot make a legal move during their turn.

		if (pieces_captured_by_player == 12 ||
			(count_plays % 2 == 1 &&
			 opponent_has_legal_move == false))
		{
			player_wins = true;
			game_over = true;
		}

		// The opponent wins if the player has no remaining
		// pieces or cannot make a legal move during their turn.

		else if (pieces_captured_by_opponent == 12 ||
				 (count_plays % 2 == 0 &&
				  player_has_legal_move == false))
		{
			opponent_wins = true;
			game_over = true;
		}
	}
}

//--------------------------------------------------------------
void Checkers::draw()
{
	for (int i = 0; i < ny; i++)
	{
		for (int j = 0; j < nx; j++)
		{
			/*---------- Light/Olive green (Both i & j even or odd) ---------*/
			if ((i % 2 == 0 && j % 2 == 0)
				|| (i % 2 == 1 && j % 2 == 1))
			{
				ofSetColor(96, 108, 56);
				ofFill();
			}
			
			/*---------- Dark/Forest green (one index is even while the other is odd) ---------*/
			if ((i % 2 == 0 && j % 2 == 1)
				|| (i % 2 == 1 && j % 2 == 0))
			{
				ofSetColor(40, 54, 24);
				ofFill();
			}
			
			ofDrawRectangle(r[i][j]);
			
			/*---------- Drawing the Player's Checkers ---------*/
			if (board[i][j] == 1)
			{
				ofSetColor(221, 161, 94); // Golden Tan Checkers
				ofFill();
				ofDrawCircle(x_r[j] + 50, y_r[i] + 50 , 50);
			}
			
			/*---------- Drawing the Opponent's Checkers  ---------*/
			if (board[i][j] == 2)
			{
				ofSetColor(188, 108, 37); // Copper
				ofFill();
				ofDrawCircle(x_r[j] + 50, y_r[i] + 50 , 50);
			}
			
			/*---------- Drawing the Player's King  ---------*/
			if (board[i][j] == 3)
			{
				ofSetColor(255, 162, 161); // Soft Salmon Pink
				ofFill();
				ofDrawCircle(x_r[j] + 50, y_r[i] + 50 , 50);
			}
			
			/*---------- Drawing the Opponent's King  ---------*/
			if (board[i][j] == 4)
			{
				ofSetColor(220, 85, 85);   // Soft Crimson Red
				ofFill();
				ofDrawCircle(x_r[j] + 50, y_r[i] + 50 , 50);
			}
			
			/*---------- Draw black outlines around the board squares and checker pieces  ---------*/
			ofSetColor(0);
			ofSetLineWidth(2);
			ofNoFill();

			ofDrawRectangle(r[i][j]);

			if (board[i][j] != 0)
			{
				ofDrawCircle(x_r[j] + 50, y_r[i] + 50, 50);
			}
		}
	}
	
	/*---------------- Display Game Results ----------------*/

	ofSetColor(255);

	if (player_wins == true)
	{
		ofDrawBitmapString("PLAYER WINS!", 830, 350);
	}

	if (opponent_wins == true)
	{
		ofDrawBitmapString("OPPONENT WINS!", 830, 350);
	}

	if (game_over == true)
	{
		ofDrawBitmapString("GAME OVER", 830, 400);
		ofDrawBitmapString("Press SPACE", 830, 450);
		ofDrawBitmapString("to restart", 830, 470);
	}
}

//--------------------------------------------------------------
void Checkers::keyReleased(int key)
{
	int reset_board_game[8][8] = {{0, 2, 0, 2, 0, 2, 0, 2},
								  {2, 0, 2, 0, 2, 0, 2, 0},
								  {0, 2, 0, 2, 0, 2, 0, 2},
								  {0, 0, 0, 0, 0, 0, 0, 0},
								  {0, 0, 0, 0, 0, 0, 0, 0},
								  {1, 0, 1, 0, 1, 0, 1, 0},
								  {0, 1, 0, 1, 0, 1, 0, 1},
								  {1, 0, 1, 0, 1, 0, 1, 0}};
	
	if (key == ' ')
	{
		for (int i = 0; i < ny; i++)
		{
			for (int j = 0; j < nx; j++)
			{
				board[i][j] = reset_board_game[i][j];
			}
		}
		
		// Reset the turn, selection variables, and multiple jumps.
		count_plays = 0;
		selected_row_i = -1;
		selected_column_j = -1;
		must_jump_again = false;
		
		// Reset the captured pieces and game-ending conditions.
		pieces_captured_by_player = 0;
		pieces_captured_by_opponent = 0;

		player_has_legal_move = false;
		opponent_has_legal_move = false;

		player_wins = false;
		opponent_wins = false;
		game_over = false;
	}
}

//--------------------------------------------------------------
void Checkers::mouseReleased(int x, int y, int button)
{
	for (int i = 0; i < ny; i++)
	{
		for (int j = 0; j < nx; j++)
		{
			// Allow board clicks only while the game is active.
			if (r[i][j].inside(x, y) == true && game_over == false)
			{
				/*------------------- Player -------------------*/
				if (count_plays % 2 == 0)
				{
					if (selected_row_i == -1)
					{
						// First click: save the player's checker or king.
						if (board[i][j] == 1 || board[i][j] == 3)
						{
							selected_row_i = i;
							selected_column_j = j;
						}
					}
					
					else
					{
						// Store the selected piece's value to distinguish between a regular checker and a king.
						// Helps in organizing and identifying the difference between previous and current code.
						int piece = board[selected_row_i][selected_column_j];
						
						/* --------------------------------------------------------------------
						 On the second click, allow the selected checker to move one square
						 diagonally forward into an empty square if no follow-up jump is required.
						 ----------------------------------------------------------------------*/
						if (must_jump_again == false &&
							board[i][j] == 0 &&
							(i == selected_row_i - 1 || (piece == 3 && i == selected_row_i + 1)) &&
							(j == selected_column_j - 1 || j == selected_column_j + 1))
						{
							board[i][j] = piece;
							board[selected_row_i][selected_column_j] = 0;
							
							// (King Me!) Promote the player's checker upon reaching the top row.
							if (i == 0)
							{
								board[i][j] = 3;
							}
							
							count_plays = count_plays + 1; // Ends playr's turn
							
							// After a destination click, clear the selection.
							selected_row_i = -1;
							selected_column_j = -1;
						}
						
						/* --------------------------------------------------------------------
						 On the second click, check whether the player chose an empty square
						 two diagonal steps forward with an opponent's checker in between.
						 ----------------------------------------------------------------------*/
						
						// Average the starting and destination rows and columns
						// why? In order to find the square the checker jumps over.
						int middle_row = (selected_row_i + i) / 2;
						int middle_column = (selected_column_j + j) / 2;
						
						// The player can jump two squares diagonally forward over an opponent into an empty square.
						if (board[i][j] == 0 &&
							(i == selected_row_i - 2 || (piece == 3 && i == selected_row_i + 2)) &&
							(j == selected_column_j - 2 || j == selected_column_j + 2) &&
							(board[middle_row][middle_column] == 2 || board[middle_row][middle_column] == 4))
						{
							board[i][j] = piece;
							board[selected_row_i][selected_column_j] = 0;
							board[middle_row][middle_column] = 0; // Opponent's Checker's Captured
							pieces_captured_by_player = pieces_captured_by_player + 1;
							
							// (King Me!) Promote the player's checker upon reaching the top row.
							if (i == 0)
							{
								board[i][j] = 3;
							}
							
							/* --------------------------------------------------------------------
							 After a jump, check whether the same checker can jump again from its new square.
							 If it can, keep it selected for the next jump. Otherwise, end the player's turn.
							 ----------------------------------------------------------------------*/
							if (((i >= 2 && j >= 2 && (board[i - 1][j - 1] != 0 &&
													   board[i - 1][j - 1] % 2 == 0) && board[i - 2][j - 2] == 0) ||
								 
								 (i >= 2 && j <= 5 && (board[i - 1][j + 1] != 0 &&
													   board[i - 1][j + 1] % 2 == 0) && board[i - 2][j + 2] == 0)) ||
								/*----------------------*/
								(piece == 3 &&
								 ((i <= 5 && j >= 2 && (board[i + 1][j - 1] != 0 &&
														board[i + 1][j - 1] % 2 == 0) && board[i + 2][j - 2] == 0) ||
								  
								  (i <= 5 && j <= 5 && (board[i + 1][j + 1] != 0 &&
														board[i + 1][j + 1] % 2 == 0) && board[i + 2][j + 2] == 0))))
							{
								// Keep the same checker selected for the next jump.
								must_jump_again = true;
								selected_row_i = i;
								selected_column_j = j;
							}
							
							else
							{
								count_plays = count_plays + 1; // End player's turn
								must_jump_again = false;
								
								// After a destination click, clear the selection.
								selected_row_i = -1;
								selected_column_j = -1;
							}
						}
						
						else if (must_jump_again == false)
						{
							/* --------------------------------------------------------------------
							 Clear the selection after an invalid board click
							 if no follow-up jump is required.
							 ----------------------------------------------------------------------*/
							selected_row_i = -1;
							selected_column_j = -1;
						}
					}
				}
				/*------------------- Opponent -------------------*/
				if (count_plays % 2 == 1)
				{
					if (selected_row_i == -1)
					{
						// First click: save the Opponent's checker or king.
						if (board[i][j] == 2 || board[i][j] == 4)
						{
							selected_row_i = i;
							selected_column_j = j;
						}
					}
					
					else
					{
						// Store the selected piece's value to distinguish between a regular checker and a king.
						// Helps in organizing and identifying the difference between previous and current code.
						int piece = board[selected_row_i][selected_column_j];
						
						/* --------------------------------------------------------------------
						 On the second click, allow the selected checker to move one square
						 diagonally donward into an empty square if no follow-up jump is required.
						 ----------------------------------------------------------------------*/
						if (must_jump_again == false &&
							board[i][j] == 0 &&
							(i == selected_row_i + 1 || (piece == 4 && i == selected_row_i - 1)) &&
							(j == selected_column_j - 1 || j == selected_column_j + 1))
						{
							board[i][j] = piece;
							board[selected_row_i][selected_column_j] = 0;
							
							// (King Me!) Promote the opponent's checker upon reaching the bottom row.
							if (i == 7)
							{
								board[i][j] = 4;
							}
							
							count_plays = count_plays + 1; // End opponent's turn
							
							// After a destination click, clear the selection.
							selected_row_i = -1;
							selected_column_j = -1;
						}
						
						/* --------------------------------------------------------------------
						 On the second click, check whether the opponent chose an empty square
						 two diagonal steps downward with an player's checker in between.
						 ----------------------------------------------------------------------*/
						
						// Average the starting and destination rows and columns
						// why? In order to find the square the checker jumps over.
						int middle_row = (selected_row_i + i) / 2;
						int middle_column = (selected_column_j + j) / 2;
						
						// The opponent can jump two squares diagonally downward over an player into an empty square.
						if (board[i][j] == 0 &&
							(i == selected_row_i + 2 || (piece == 4 && i == selected_row_i - 2)) &&
							(j == selected_column_j - 2 || j == selected_column_j + 2) &&
							(board[middle_row][middle_column] == 1 || board[middle_row][middle_column] == 3))
						{
							board[i][j] = piece;
							board[selected_row_i][selected_column_j] = 0;
							board[middle_row][middle_column] = 0; // Player's Checker's Captured
							pieces_captured_by_opponent = pieces_captured_by_opponent + 1;
							
							// (King Me!) Promote the opponent's checker upon reaching the bottom row.
							if (i == 7)
							{
								board[i][j] = 4;
							}
							
							/* --------------------------------------------------------------------
							 After a jump, check whether the same checker can jump again from its new square.
							 If it can, keep it selected for the next jump. Otherwise, end the opponet's turn.
							 ----------------------------------------------------------------------*/
							if (((i <= 5 && j >= 2 &&
								  board[i + 1][j - 1] % 2 == 1  && board[i + 2][j - 2] == 0) ||
								 
								 (i <= 5 && j <= 5 &&
								  board[i + 1][j + 1] % 2 == 1 && board[i + 2][j + 2] == 0)) ||
								/*----------------------*/
								(piece == 4 &&
								 ((i >= 2 && j >= 2 &&
								   board[i - 1][j - 1] % 2 == 1 && board[i - 2][j - 2] == 0) ||
								  
								  (i >= 2 && j <= 5 &&
								   board[i - 1][j + 1] % 2 == 1 && board[i - 2][j + 2] == 0))))
							{
								// Keep the same checker selected for the next jump.
								must_jump_again = true;
								selected_row_i = i;
								selected_column_j = j;
							}
							
							else
							{
								count_plays = count_plays + 1; // End opponent's turn
								must_jump_again = false;
								
								// After a destination click, clear the selection.
								selected_row_i = -1;
								selected_column_j = -1;
							}
						}
						
						else if (must_jump_again == false)
						{
							/* --------------------------------------------------------------------
							 Clear the selection after an invalid board click
							 if no follow-up jump is required.
							 ----------------------------------------------------------------------*/
							selected_row_i = -1;
							selected_column_j = -1;
						}
					}
				}
			}
		}
	}
}
