#include <iostream>
#include <GL/freeglut.h>
#include "chessboard.h"

using namespace std;

// global object for the game state
Chessboard game;
// menu state
bool inMenu = true;
// global variables for window width and height
int width = 640;
int height = 480;

// global variables for board drawing parameters
double board_x = 0.5 * (width - height);
double board_y = 0;
double board_size = height;

double square_size = board_size * 0.9 * 0.125;
double square_x = board_x + board_size * 0.05;
double square_y = board_y + board_size * 0.05;

// global variables to keep track of the selected square
int select_x = -1;
int select_y = -1;

// global varibales to keep track of promotions
int promote_x = -1;
int promote_y = -1;

// stack of previous moves
Move moveStack[1000];
int moveIndex = 0;

// game over state
bool gameOver = false;
string gameResult = "";

// function to draw a chess piece
void drawPiece(int x, int y, int size, int piece)
{
	glBegin(GL_POLYGON);
	glColor3f(1, 1, 1);

	size = abs(size);

	switch (piece)
	{
	case BLACK_PAWN:
		glColor3f(0, 0, 0);
		[[fallthrough]];
	case WHITE_PAWN:
		glVertex2i(x - size / 16, y);
		glVertex2i(x - size / 6, y + size / 3);
		glVertex2i(x + size / 6, y + size / 3);
		glVertex2i(x + size / 16, y);
		glVertex2i(x + size / 8, y - size / 16);
		glVertex2i(x + size / 8, y - size / 6);
		glVertex2i(x + size / 16, y - size / 4);
		glVertex2i(x - size / 16, y - size / 4);
		glVertex2i(x - size / 8, y - size / 6);
		glVertex2i(x - size / 8, y - size / 16);
		break;
	case BLACK_KNIGHT:
		glColor3f(0, 0, 0);
		[[fallthrough]];

	case WHITE_KNIGHT:
		glVertex2i(x + size / 8, y);
		glVertex2i(x + size / 8, y + size / 3);
		glVertex2i(x - size / 4, y + size / 3);
		glVertex2i(x - size / 8, y - size / 3);
		glVertex2i(x - size / 16, y - size / 4);
		glVertex2i(x + size / 12, y - size / 4);
		glVertex2i(x + size / 3, y - size / 5);
		glVertex2i(x + size / 3, y);
		break;
	case BLACK_BISHOP:
		glColor3f(0, 0, 0);
		[[fallthrough]];

	case WHITE_BISHOP:
		glVertex2i(x - size / 6, y + size / 3);
		glVertex2i(x - size / 8, y + size / 3.5);
		glVertex2i(x - size / 5, y + size / 6);
		glVertex2i(x - size / 5, y);
		glVertex2i(x - size / 32, y - size / 3);
		glVertex2i(x - size / 24, y - size / 3);
		glVertex2i(x - size / 24, y - size / 2.7);
		glVertex2i(x + size / 24, y - size / 2.7);
		glVertex2i(x + size / 24, y - size / 3);
		glVertex2i(x + size / 32, y - size / 3);
		glVertex2i(x + size / 5, y - size / 32);
		glVertex2i(x - size / 8, y + size / 4);
		glVertex2i(x + size / 5, y + size / 16);
		glVertex2i(x + size / 5, y + size / 6);
		glVertex2i(x + size / 8, y + size / 3.5);
		glVertex2i(x + size / 6, y + size / 3);
		break;
	case BLACK_ROOK:
		glColor3f(0, 0, 0);
		[[fallthrough]];

	case WHITE_ROOK:
		glVertex2i(x, y + size / 3);
		glVertex2i(x - size / 4, y + size / 3);
		glVertex2i(x - size / 4, y + size / 4);
		glVertex2i(x - size / 6, y + size / 4);
		glVertex2i(x - size / 6, y);
		glVertex2i(x - size / 5, y);
		glVertex2i(x - size / 5, y - size / 5);
		glVertex2i(x - size / 8, y - size / 5);
		glVertex2i(x - size / 8, y - size / 10);
		glVertex2i(x - size / 24, y - size / 10);
		glVertex2i(x - size / 24, y - size / 5);
		glVertex2i(x + size / 24, y - size / 5);
		glVertex2i(x + size / 24, y - size / 10);
		glVertex2i(x + size / 8, y - size / 10);
		glVertex2i(x + size / 8, y - size / 5);
		glVertex2i(x + size / 5, y - size / 5);
		glVertex2i(x + size / 5, y);
		glVertex2i(x + size / 6, y);
		glVertex2i(x + size / 6, y + size / 4);
		glVertex2i(x + size / 4, y + size / 4);
		glVertex2i(x + size / 4, y + size / 3);
		break;
	case BLACK_KING:
		glColor3f(0, 0, 0);
		[[fallthrough]];

	case WHITE_KING:
		glEnd();
		glBegin(GL_QUADS);
		glVertex2i(x - size / 16, y - size / 2.5);
		glVertex2i(x + size / 16, y - size / 2.5);
		glVertex2i(x + size / 16, y);
		glVertex2i(x - size / 16, y);
		glVertex2i(x - size / 8, y - size / 3.5);
		glVertex2i(x + size / 8, y - size / 3.5);
		glVertex2i(x + size / 8, y - size / 3);
		glVertex2i(x - size / 8, y - size / 3);
		glEnd();
		glBegin(GL_POLYGON);
		goto continue_draw;
	case BLACK_QUEEN:
		glColor3f(0, 0, 0);
		[[fallthrough]];

	case WHITE_QUEEN:
	continue_draw:
		glVertex2i(x - size / 4, y + size / 3);
		glVertex2i(x - size / 3, y - size / 6);
		glVertex2i(x - size / 5, y - size / 7);
		glVertex2i(x - size / 16, y - size / 5);
		glVertex2i(x - size / 16, y - size / 3.5);
		glVertex2i(x + size / 16, y - size / 3.5);
		glVertex2i(x + size / 15, y - size / 5);
		glVertex2i(x + size / 5, y - size / 7);
		glVertex2i(x + size / 3, y - size / 6);
		glVertex2i(x + size / 4, y + size / 3);
		break;
	default:
		break;
	}
	glEnd();
}

// function to check for checkmate or stalemate
void checkGameOver()
{
	Move moves[218];
	int numMoves;
	game.pseudoMoves(moves, numMoves);

	bool anyLegal = false;
	for (int i = 0; i < numMoves && !anyLegal; ++i)
		if (game.isLegal(moves[i])) anyLegal = true;

	if (!anyLegal)
	{
		gameOver = true;
		bool inCheck = (game.turn() == WHITE)
			? game.isAttacked(game.whiteKingSquare(), BLACK)
			: game.isAttacked(game.blackKingSquare(), WHITE);

		if (inCheck)
		{
			gameResult = (game.turn() == WHITE) ? "Checkmate! Black wins." : "Checkmate! White wins.";
		}
		else
		{
			gameResult = "Stalemate! Draw.";
		}
		cout << "\n*** " << gameResult << " ***\n";
		cout.flush();
	}
}
void drawMenu()
{
	float sz = (float)min(width, height);
	float sq = sz / 8.0f;
	float bx = (width - sz) * 0.5f;
	float by = (height - sz) * 0.5f;

	// chessboard background
	glBegin(GL_QUADS);
	for (int r = 0; r < 8; ++r)
		for (int c = 0; c < 8; ++c)
		{
			if ((r + c) % 2 == 0) glColor3f(0.067f, 0.067f, 0.078f);
			else                  glColor3f(0.110f, 0.110f, 0.125f);
			glVertex2f(bx + c * sq, by + r * sq);
			glVertex2f(bx + (c + 1) * sq, by + r * sq);
			glVertex2f(bx + (c + 1) * sq, by + (r + 1) * sq);
			glVertex2f(bx + c * sq, by + (r + 1) * sq);
		}
	glEnd();

	// dark overlay
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0.04f, 0.04f, 0.05f, 0.75f);
	glBegin(GL_QUADS);
	glVertex2f(0, 0); glVertex2f(width, 0);
	glVertex2f(width, height); glVertex2f(0, height);
	glEnd();
	glDisable(GL_BLEND);

	float cx = width * 0.5f;
	float cy = height * 0.5f;

	// "NOT." label
	std::string notLabel = "N O T .";
	glColor3f(0.37f, 0.37f, 0.40f);
	float notX = cx - (float)(notLabel.size() * 6.0f);
	glRasterPos2f(notX, cy - height * 0.17f);
	for (char c : notLabel) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

	// "CHESS" title
	std::string titleLabel = "CHESS";
	float titleCharW = 15.0f;
	float titleX = cx - (float)(titleLabel.size()) * titleCharW * 0.5f;
	float titleY = cy - height * 0.05f;

	for (int dx = -1; dx <= 1; ++dx)
	{
		glColor3f(0.97f, 0.78f, 0.46f);
		glRasterPos2f(titleX + dx, titleY);
		for (char c : titleLabel) glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
	}

	// thin divider
	glColor3f(0.17f, 0.17f, 0.19f);
	glLineWidth(1.0f);
	glBegin(GL_LINES);
	glVertex2f(cx - 50, cy + height * 0.06f);
	glVertex2f(cx + 50, cy + height * 0.06f);
	glEnd();

	float btnW = min(width, height) * 0.38f;
	float btnH = height * 0.072f;
	float playY = cy + height * 0.10f;
	float quitY = playY + btnH + height * 0.025f;

	// PLAY button
	glColor3f(0.98f, 0.78f, 0.46f);
	glBegin(GL_QUADS);
	glVertex2f(cx - btnW * 0.5f, playY);
	glVertex2f(cx + btnW * 0.5f, playY);
	glVertex2f(cx + btnW * 0.5f, playY + btnH);
	glVertex2f(cx - btnW * 0.5f, playY + btnH);
	glEnd();

	std::string playStr = "P L A Y";
	glColor3f(0.08f, 0.07f, 0.04f);
	glRasterPos2f(cx - (float)(playStr.size() * 5.5f), playY + btnH * 0.62f);
	for (char c : playStr) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

	// QUIT button
	glColor3f(0.17f, 0.17f, 0.19f);
	glBegin(GL_QUADS);
	glVertex2f(cx - btnW * 0.5f, quitY);
	glVertex2f(cx + btnW * 0.5f, quitY);
	glVertex2f(cx + btnW * 0.5f, quitY + btnH);
	glVertex2f(cx - btnW * 0.5f, quitY + btnH);
	glEnd();

	glColor3f(0.28f, 0.28f, 0.30f);
	glLineWidth(1.0f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(cx - btnW * 0.5f, quitY);
	glVertex2f(cx + btnW * 0.5f, quitY);
	glVertex2f(cx + btnW * 0.5f, quitY + btnH);
	glVertex2f(cx - btnW * 0.5f, quitY + btnH);
	glEnd();

	std::string quitStr = "Q U I T";
	glColor3f(0.40f, 0.40f, 0.43f);
	glRasterPos2f(cx - (float)(quitStr.size() * 5.5f), quitY + btnH * 0.62f);
	for (char c : quitStr) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
}
void draw()
{
	glClear(GL_COLOR_BUFFER_BIT);

	if (inMenu)
	{
		drawMenu();
		glutSwapBuffers();
		return;
	}


	// clear the buffer
	glClear(GL_COLOR_BUFFER_BIT);

	// draw the board background (dark border area)
	glColor3f(0.20f, 0.20f, 0.22f);
	glBegin(GL_QUADS);
	glVertex2f(board_x, board_y);
	glVertex2f(board_x + board_size, board_y);
	glVertex2f(board_x + board_size, board_y + board_size);
	glVertex2f(board_x, board_y + board_size);
	glEnd();

	// draw the board squares (light gray / dark gray)
	glBegin(GL_QUADS);
	for (int x = 0; x < 8; ++x)
		for (int y = 0; y < 8; ++y)
		{
			if ((x + y) % 2) glColor3f(0.45f, 0.45f, 0.48f);
			else             glColor3f(0.82f, 0.82f, 0.84f);

			glVertex2f(square_x + square_size * x, square_y + square_size * y);
			glVertex2f(square_x + square_size * (x + 1), square_y + square_size * y);
			glVertex2f(square_x + square_size * (x + 1), square_y + square_size * (y + 1));
			glVertex2f(square_x + square_size * x, square_y + square_size * (y + 1));
		}
	glEnd();

	// rank labels (1-8) on left side
	glColor3f(0.85f, 0.85f, 0.85f);
	for (int y = 0; y < 8; ++y)
	{
		char label[2] = { (char)('8' - y), '\0' };
		float lx = square_x - square_size * (0.28f);
		float ly = square_y + square_size * (y + 0.6f);
		glRasterPos2f(lx, ly);
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, label[0]);
	}

	// file labels (a-h) on bottom
	const char* files = "abcdefgh";
	for (int x = 0; x < 8; ++x)
	{
		float lx = square_x + square_size * (x + 0.42f);
		float ly = square_y + square_size * 8 + square_size * 0.35f;
		glRasterPos2f(lx, ly);
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, files[x]);
	}

	// highlight the selected square (gold outline only)
	if (select_x >= 0 && select_y >= 0 && select_x < 8 && select_y < 8)
	{
		glColor3f(0.95f, 0.78f, 0.10f);
		glLineWidth(3.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(square_x + square_size * select_x, square_y + square_size * select_y);
		glVertex2f(square_x + square_size * (select_x + 1), square_y + square_size * select_y);
		glVertex2f(square_x + square_size * (select_x + 1), square_y + square_size * (select_y + 1));
		glVertex2f(square_x + square_size * select_x, square_y + square_size * (select_y + 1));
		glEnd();
		glLineWidth(1.0f);
	}

	// show legal moves (cyan outline only)
	if (select_x < 8 && select_x >= 0 && select_y < 8 && select_y >= 0)
	{
		for (int x = 0; x < 8; ++x)
			for (int y = 0; y < 8; ++y)
			{
				Move move;
				move.from = select_x + select_y * 8;
				move.to = x + 8 * y;
				move.promotion = EMPTY;

				Move promotion = move;
				promotion.promotion = game.turn() == WHITE ? WHITE_QUEEN : BLACK_QUEEN;

				if (game.isLegal(move) || game.isLegal(promotion))
				{
					glColor3f(0.10f, 0.85f, 0.85f);
					glLineWidth(2.0f);
					glBegin(GL_LINE_LOOP);
					glVertex2f(square_x + square_size * x, square_y + square_size * y);
					glVertex2f(square_x + square_size * x, square_y + square_size * (y + 1));
					glVertex2f(square_x + square_size * (x + 1), square_y + square_size * (y + 1));
					glVertex2f(square_x + square_size * (x + 1), square_y + square_size * y);
					glEnd();
					glLineWidth(1.0f);
				}
			}
	}

	// show checks (red outline)
	if (game.isAttacked(game.whiteKingSquare(), BLACK))
	{
		int x = game.whiteKingSquare() % 8;
		int y = game.whiteKingSquare() / 8;
		glColor3f(1.0f, 0.15f, 0.15f);
		glLineWidth(3.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(square_x + square_size * x, square_y + square_size * y);
		glVertex2f(square_x + square_size * x, square_y + square_size * (y + 1));
		glVertex2f(square_x + square_size * (x + 1), square_y + square_size * (y + 1));
		glVertex2f(square_x + square_size * (x + 1), square_y + square_size * y);
		glEnd();
		glLineWidth(1.0f);
	}
	if (game.isAttacked(game.blackKingSquare(), WHITE))
	{
		int x = game.blackKingSquare() % 8;
		int y = game.blackKingSquare() / 8;
		glColor3f(1.0f, 0.15f, 0.15f);
		glLineWidth(3.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(square_x + square_size * x, square_y + square_size * y);
		glVertex2f(square_x + square_size * x, square_y + square_size * (y + 1));
		glVertex2f(square_x + square_size * (x + 1), square_y + square_size * (y + 1));
		glVertex2f(square_x + square_size * (x + 1), square_y + square_size * y);
		glEnd();
		glLineWidth(1.0f);
	}

	// show the previous move (guarded so it doesn't run on first frame)
	if (moveIndex > 0)
	{
		glLineWidth(square_size * 0.15);
		glColor3f(0.95f, 0.78f, 0.10f);
		glBegin(GL_LINES);
		glVertex2f(square_x + square_size * (moveStack[moveIndex - 1].from % 8 + 0.5), square_y + square_size * (moveStack[moveIndex - 1].from / 8 + 0.5));
		glVertex2f(square_x + square_size * (moveStack[moveIndex - 1].to % 8 + 0.5), square_y + square_size * (moveStack[moveIndex - 1].to / 8 + 0.5));
		glEnd();
		glLineWidth(1.0f);
	}

	// draw the chess pieces
	for (int x = 0; x < 8; ++x)
		for (int y = 0; y < 8; ++y)
		{
			uint8_t square = x + y * 8;
			drawPiece(square_x + square_size * (0.5 + x), square_y + square_size * (0.5 + y), square_size, game.getPiece(square));
		}

	// draw promotion UI elements
	if (promote_y == 0)
	{
		glBegin(GL_QUADS);

		glColor3f(1, 1, 1);
		glVertex2f(square_x + square_size * (promote_x - 0.1), square_y - square_size * 0.1);
		glVertex2f(square_x + square_size * (promote_x + 1.1), square_y - square_size * 0.1);
		glVertex2f(square_x + square_size * (promote_x + 1.1), square_y + square_size * 4.1);
		glVertex2f(square_x + square_size * (promote_x - 0.1), square_y + square_size * 4.1);

		glColor3f(0, 0, 0);
		glVertex2f(square_x + square_size * promote_x, square_y);
		glVertex2f(square_x + square_size * (promote_x + 1), square_y);
		glVertex2f(square_x + square_size * (promote_x + 1), square_y + square_size * 4);
		glVertex2f(square_x + square_size * promote_x, square_y + square_size * 4);

		glEnd();

		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 0.5, square_size, WHITE_QUEEN);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 1.5, square_size, WHITE_ROOK);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 2.5, square_size, WHITE_BISHOP);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 3.5, square_size, WHITE_KNIGHT);
	}
	if (promote_y == 7)
	{
		glBegin(GL_QUADS);

		glColor3f(0, 0, 0);
		glVertex2f(square_x + square_size * (promote_x - 0.1), square_y + square_size * 8.1);
		glVertex2f(square_x + square_size * (promote_x + 1.1), square_y + square_size * 8.1);
		glVertex2f(square_x + square_size * (promote_x + 1.1), square_y + square_size * 3.9);
		glVertex2f(square_x + square_size * (promote_x - 0.1), square_y + square_size * 3.9);

		glColor3f(1, 1, 1);
		glVertex2f(square_x + square_size * promote_x, square_y + square_size * 8);
		glVertex2f(square_x + square_size * (promote_x + 1), square_y + square_size * 8);
		glVertex2f(square_x + square_size * (promote_x + 1), square_y + square_size * 4);
		glVertex2f(square_x + square_size * promote_x, square_y + square_size * 4);

		glEnd();

		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 7.5, square_size, BLACK_QUEEN);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 6.5, square_size, BLACK_ROOK);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 5.5, square_size, BLACK_BISHOP);
		drawPiece(square_x + square_size * (0.5 + promote_x), square_y + square_size * 4.5, square_size, BLACK_KNIGHT);
	}

	// draw game over message
// draw game over overlay
	if (gameOver)
	{
		// --- dark semi-transparent backdrop over the board ---
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(0.0f, 0.0f, 0.0f, 0.65f);
		glBegin(GL_QUADS);
		glVertex2f(square_x, square_y);
		glVertex2f(square_x + square_size * 8, square_y);
		glVertex2f(square_x + square_size * 8, square_y + square_size * 8);
		glVertex2f(square_x, square_y + square_size * 8);
		glEnd();

		glDisable(GL_BLEND);

		float cx = square_x + square_size * 4.0f;
		float cy = square_y + square_size * 4.0f;

		// --- banner background ---
		float bannerW = square_size * 5.5f;
		float bannerH = square_size * 1.6f;

		// pick banner color: gold for checkmate, gray-blue for stalemate
		bool isCheckmate = (gameResult.find("Checkmate") != std::string::npos);
		bool whiteWins = (gameResult.find("White") != std::string::npos);

		if (isCheckmate)
			glColor3f(0.13f, 0.13f, 0.15f);   // dark panel
		else
			glColor3f(0.20f, 0.20f, 0.25f);

		glBegin(GL_QUADS);
		glVertex2f(cx - bannerW * 0.5f, cy - bannerH * 0.5f);
		glVertex2f(cx + bannerW * 0.5f, cy - bannerH * 0.5f);
		glVertex2f(cx + bannerW * 0.5f, cy + bannerH * 0.5f);
		glVertex2f(cx - bannerW * 0.5f, cy + bannerH * 0.5f);
		glEnd();

		// --- banner accent border ---
		if (isCheckmate)
			glColor3f(whiteWins ? 0.95f : 0.30f,
				whiteWins ? 0.78f : 0.30f,
				whiteWins ? 0.10f : 0.32f);  // gold for white, cool teal for black
		else
			glColor3f(0.55f, 0.55f, 0.60f);         // neutral gray for draw

		glLineWidth(2.5f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(cx - bannerW * 0.5f, cy - bannerH * 0.5f);
		glVertex2f(cx + bannerW * 0.5f, cy - bannerH * 0.5f);
		glVertex2f(cx + bannerW * 0.5f, cy + bannerH * 0.5f);
		glVertex2f(cx - bannerW * 0.5f, cy + bannerH * 0.5f);
		glEnd();
		glLineWidth(1.0f);

		// --- top label: "CHECKMATE" / "STALEMATE" in small caps style ---
		std::string topLabel = isCheckmate ? "CHECKMATE" : "STALEMATE";

		glColor3f(0.60f, 0.60f, 0.65f);
		float topLabelX = cx - (float)(topLabel.size() * 4.5f);
		float topLabelY = cy - bannerH * 0.18f;
		glRasterPos2f(topLabelX, topLabelY);
		for (char c : topLabel)
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);

		// --- main result line ---
		std::string mainLine;
		if (isCheckmate)
			mainLine = whiteWins ? "White Wins!" : "Black Wins!";
		else
			mainLine = "It's a Draw";

		// bright gold for a winner, muted silver for draw
		if (isCheckmate)
			glColor3f(whiteWins ? 0.97f : 0.85f,
				whiteWins ? 0.82f : 0.85f,
				whiteWins ? 0.15f : 0.90f);
		else
			glColor3f(0.75f, 0.75f, 0.80f);

		float mainX = cx - (float)(mainLine.size() * 5.5f);
		float mainY = cy + bannerH * 0.28f;
		glRasterPos2f(mainX, mainY);
		for (char c : mainLine)
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

		// --- simple particle burst (static starbursts around the banner) ---
		if (isCheckmate)
		{
			glColor3f(0.95f, 0.78f, 0.10f);
			glPointSize(3.5f);
			glBegin(GL_POINTS);
			for (int i = 0; i < 16; ++i)
			{
				float angle = i * (3.14159f * 2.0f / 16.0f);
				float radius = square_size * 2.8f;
				glVertex2f(cx + cosf(angle) * radius,
					cy + sinf(angle) * radius);
			}
			glEnd();

			glLineWidth(1.2f);
			glBegin(GL_LINES);
			for (int i = 0; i < 8; ++i)
			{
				float angle = i * (3.14159f * 2.0f / 8.0f);
				float r1 = square_size * 2.4f;
				float r2 = square_size * 3.1f;
				glVertex2f(cx + cosf(angle) * r1, cy + sinf(angle) * r1);
				glVertex2f(cx + cosf(angle) * r2, cy + sinf(angle) * r2);
			}
			glEnd();
			glLineWidth(1.0f);
			glPointSize(1.0f);
		}
	}
	// update the display by swapping buffers
	glutSwapBuffers();
}

void mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		// --- menu click handling ---
		if (inMenu)
		{
			float cx = board_x + board_size * 0.5f;
			float cy = board_y + board_size * 0.5f;
			float panelH = board_size * 0.52f;
			float btnW = board_size * 0.55f * 0.55f;
			float btnH = board_size * 0.07f;
			float playY = cy + panelH * 0.10f;
			float quitY = playY + btnH + board_size * 0.035f;

			float mx = (float)x;
			float my = (float)y;

			// check PLAY
			if (mx >= cx - btnW * 0.5f && mx <= cx + btnW * 0.5f &&
				my >= playY && my <= playY + btnH)
			{
				inMenu = false;
			}
			// check QUIT
			else if (mx >= cx - btnW * 0.5f && mx <= cx + btnW * 0.5f &&
				my >= quitY && my <= quitY + btnH)
			{
				glutLeaveMainLoop();
			}
			return;
		}

		if (gameOver) return;
	
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
		{
			if (gameOver) return;
			// get the board coordinates of the click
			int click_x = floor((x - square_x) / square_size);
			int click_y = floor((y - square_y) / square_size);

			// if we need to promote, then promote a piece
			if (promote_y == 0)
			{
				if (click_x == promote_x)
				{
					uint8_t promotion = EMPTY;
					if (click_y == 0) promotion = WHITE_QUEEN;
					else if (click_y == 1) promotion = WHITE_ROOK;
					else if (click_y == 2) promotion = WHITE_BISHOP;
					else if (click_y == 3) promotion = WHITE_KNIGHT;

					if (promotion != EMPTY)
					{
						moveStack[moveIndex - 1].promotion = promotion;
						game.undo();
						game.move(moveStack[moveIndex - 1]);

						promote_x = -1;
						promote_y = -1;
					}
				}
			}
			else if (promote_y == 7)
			{
				if (click_x == promote_x)
				{
					uint8_t promotion = EMPTY;
					if (click_y == 7) promotion = BLACK_QUEEN;
					else if (click_y == 6) promotion = BLACK_ROOK;
					else if (click_y == 5) promotion = BLACK_BISHOP;
					else if (click_y == 4) promotion = BLACK_KNIGHT;

					if (promotion != EMPTY)
					{
						moveStack[moveIndex - 1].promotion = promotion;
						game.undo();
						game.move(moveStack[moveIndex - 1]);

						promote_x = -1;
						promote_y = -1;
					}
				}
			}
			// otherwise, if we have a piece selected, then move the piece (if able)
			else if (select_x < 8 && select_x >= 0 && select_y < 8 && select_y >= 0 && game.getPiece(select_x + 8 * select_y) != EMPTY)
			{
				if (click_x >= 0 && click_x < 8 && click_y >= 0 && click_y < 8)
				{
					uint8_t from = select_x + 8 * select_y;
					uint8_t to = click_x + 8 * click_y;

					moveStack[moveIndex].from = from;
					moveStack[moveIndex].to = to;
					moveStack[moveIndex].promotion = EMPTY;

					Move promotionMove = moveStack[moveIndex];
					promotionMove.promotion = game.turn() == WHITE ? WHITE_QUEEN : BLACK_QUEEN;

					if (game.isLegal(moveStack[moveIndex]) || game.isLegal(promotionMove))
					{
						// log move to terminal
						const char* pl[] = { "P","N","B","R","Q","K","p","n","b","r","q","k" };
						const char  fc[] = "abcdefgh";
						uint8_t piece = game.getPiece(from);
						bool isWhite = game.turn() == WHITE;
						bool capture = game.getPiece(to) != EMPTY;
						int ff = from % 8, fr = 8 - (from / 8);
						int tf = to % 8, tr = 8 - (to / 8);
						if (isWhite) cout << (moveIndex / 2 + 1) << ". ";
						cout << pl[piece] << fc[ff] << fr << (capture ? "x" : "-") << fc[tf] << tr;
						if (moveStack[moveIndex].promotion != EMPTY) cout << "=" << pl[moveStack[moveIndex].promotion];
						cout << (isWhite ? "  " : "\n");
						cout.flush();

						game.move(moveStack[moveIndex++]);
						square_x += 8 * square_size;
						square_y += 8 * square_size;
						square_size *= -1;


						// check to see if we need to promote a pawn
						if (click_y == 7 && game.getPiece(to) == BLACK_PAWN || click_y == 0 && game.getPiece(to) == WHITE_PAWN)
						{
							promote_x = click_x;
							promote_y = click_y;
						}
						else
						{
							promote_x = -1;
							promote_y = -1;
							checkGameOver();
						}

						select_x = -1;
						select_y = -1;
					}
					else
					{
						select_x = click_x;
						select_y = click_y;
					}
				}
			}
			// otherwise, select the square that was clicked
			else
			{
				select_x = click_x;
				select_y = click_y;

			}

		}
	}
}
// function to handle keyboard input
void keydown(unsigned char key, int x, int y)
{
	if (key == 27) glutLeaveMainLoop();
	if (inMenu) return;  
	if (key == 27) glutLeaveMainLoop(); // exit when the user presses esc
	if (key == ' ') // flip the board if the user presses the spacebar
	{
		square_x += 8 * square_size;
		square_y += 8 * square_size;
		square_size *= -1;
	}
	if (key == '\b') // undo if the user presses backspace
	{
		game.undo();
		square_x += 8 * square_size;
		square_y += 8 * square_size;
		square_size *= -1;
		if (moveIndex > 0) { --moveIndex; cout << "[undo]\n"; cout.flush(); }
	}
}

// timer function
void timer(int value)
{
	// update the display every 16ms
	glutPostRedisplay();
	glutTimerFunc(16, timer, NULL);
}

// function to handle window resizing
void resize(int w, int h)
{
	// set global width and height
	width = w;
	height = h;

	// recalculate board parameters
	bool isFlipped = square_size < 0;
	if (width > height)
	{
		board_size = height;
		board_x = 0.5 * (width - height);
		board_y = 0;
	}
	else
	{
		board_size = width;
		board_x = 0;
		board_y = 0.5 * (height - width);
	}

	square_size = board_size * 0.9 * 0.125;
	square_x = board_x + board_size * 0.05;
	square_y = board_y + board_size * 0.05;

	if (isFlipped) keydown(' ', 0, 0);

	// reset the viewport
	glViewport(0, 0, width, height);
	glLoadIdentity();
	gluOrtho2D(0, width, height, 0);
}

// main function
int main(int argc, char** argv)
{
	// initialize OpenGL
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);

	// create a window
	glutInitWindowSize(width, height);
	glutCreateWindow("Chess Tutorial");

	// set the clear color
	glClearColor(0, 0, 0, 1);

	// set up a 2D projection
	gluOrtho2D(0, width, height, 0);

	// register callback functions
	glutDisplayFunc(draw);
	glutMouseFunc(mouse);
	glutKeyboardFunc(keydown);
	glutTimerFunc(16, timer, NULL);
	glutReshapeFunc(resize);

	// enter GLUT's main rendering loop
	glutMainLoop();

	// end program
	return 0;
}