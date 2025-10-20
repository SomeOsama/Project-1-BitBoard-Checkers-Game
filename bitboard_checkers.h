#ifndef BITBOARD_CHECKERS_H
#define BITBOARD_CHECKERS_H

#include <stdio.h>
#include <stdint.h>

typedef unsigned int u32;
typedef unsigned long long u64;

//Phase 1: Bit Manipulation 
u32 SetBit(u32 value, int position);
u32 ClearBit(u32 value, int position);
u32 ToggleBit(u32 value, int position);
int GetBit(u32 value, int position);
int CountBits(u32 value);
u32 ShiftLeft_u32(u32 value, int positions);
u32 ShiftRight_u32(u32 value, int positions);
void PrintBinary(u32 value);
void PrintHex(u32 value);

//Phase 2: Checkers Game
void InitializeBoard();
void PrintBoard();
int IsMoveValid(int from, int to);
void MovePiece(int from, int to);
void CapturePiece(int from, int over, int to);
int CheckWinCondition();

#endif
