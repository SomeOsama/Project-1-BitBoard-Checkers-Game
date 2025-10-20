/* bitboard_checkers.c
   Owl Tech - CS3503 BitBoard Checkers Project
   Single-file implementation implementing:
   - Phase 1: bit manipulation helpers (32-bit and 64-bit)
   - Phase 2: playable bitboard checkers (two-player, console)
*/
#include "bitboard_checkers.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>


typedef uint64_t u64;
typedef uint32_t u32;
typedef uint8_t u8;

// Forward declarations
u32 ShiftRight_u32(u32 value, int positions);
u64 ShiftRight64(u64 value, int positions);

// Validate position for 32-bit positions 
static int valid_pos32(int pos) {
    return pos >= 0 && pos < 32;
}

u32 SetBit(u32 value, int position) {
    if (!valid_pos32(position)) return value;
    return value | ((u32)1 << position);
}

u32 ClearBit(u32 value, int position) {
    if (!valid_pos32(position)) return value;
    return value & ~((u32)1 << position);
}

u32 ToggleBit(u32 value, int position) {
    if (!valid_pos32(position)) return value;
    return value ^ ((u32)1 << position);
}

int GetBit(u32 value, int position) {
    if (!valid_pos32(position)) return 0;
    return (value >> position) & 1u;
}

//Count bits (portable; works on MSVC and GCC) 
int CountBits_u32(u32 value) {
    int c = 0;
    while (value) {
        c += (int)(value & 1u);
        value >>= 1;
    }
    return c;
}

//Shift operations 
u32 ShiftLeft_u32(u32 value, int positions) {
    if (positions < 0) return ShiftRight_u32(value, -positions);
    if (positions >= 32) return 0;
    return value << positions;
}

u32 ShiftRight_u32(u32 value, int positions) {
    if (positions < 0) return ShiftLeft_u32(value, -positions);
    if (positions >= 32) return 0;
    return value >> positions;
}

//Display functions 
void PrintBinary_u32(u32 value) {
    for (int i = 31; i >= 0; --i) {
        putchar(((value >> i) & 1u) ? '1' : '0');
        if (i % 8 == 0 && i != 0) putchar(' ');
    }
    putchar('\n');
}

void PrintHex_u32(u32 value) {
    printf("0x%08X\n", value);
}


static int valid_pos64(int pos) {
    return pos >= 0 && pos < 64;
}

u64 SetBit64(u64 value, int position) {
    if (!valid_pos64(position)) return value;
    return value | ((u64)1ULL << position);
}

u64 ClearBit64(u64 value, int position) {
    if (!valid_pos64(position)) return value;
    return value & ~((u64)1ULL << position);
}

u64 ToggleBit64(u64 value, int position) {
    if (!valid_pos64(position)) return value;
    return value ^ ((u64)1ULL << position);
}

int GetBit64(u64 value, int position) {
    if (!valid_pos64(position)) return 0;
    return (int)((value >> position) & 1ULL);
}

int CountBits64(u64 v) {
    int c = 0;
    while (v) {
        c += (int)(v & 1ULL);
        v >>= 1ULL;
    }
    return c;
}

u64 ShiftLeft64(u64 value, int positions) {
    if (positions < 0) return ShiftRight64(value, -positions);
    if (positions >= 64) return 0;
    return value << positions;
}

u64 ShiftRight64(u64 value, int positions) {
    if (positions < 0) return ShiftLeft64(value, -positions);
    if (positions >= 64) return 0;
    return value >> positions;
}

void PrintBinary64(u64 value) {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            int idx = r * 8 + c;
            putchar(GetBit64(value, idx) ? '1' : '.');
        }
        putchar('\n');
    }
}

void PrintHex64(u64 value) {
    printf("0x%016llX\n", (unsigned long long)value);
}


// Convenience macros 
#define POS(row,col) ((row)*8 + (col))
#define ROW(pos) ((pos)/8)
#define COL(pos) ((pos)%8)

// Masks for board edges to prevent wrap-around when shifting 
const u64 NOT_A_FILE = 0xfefefefefefefefeULL; // all bits except column 0 
const u64 NOT_H_FILE = 0x7f7f7f7f7f7f7f7fULL; // all bits except column 7 


void init_start_position(u64 *red, u64 *red_kings, u64 *black, u64 *black_kings) {
    *red = 0ULL;
    *red_kings = 0ULL;
    *black = 0ULL;
    *black_kings = 0ULL;
    
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c < 8; ++c) {
            if ((r + c) % 2 == 1) {
                int p = POS(r, c);
                *black = SetBit64(*black, p);
            }
        }
    }
    for (int r = 5; r <= 7; ++r) {
        for (int c = 0; c < 8; ++c) {
            if ((r + c) % 2 == 1) {
                int p = POS(r, c);
                *red = SetBit64(*red, p);
            }
        }
    }
}

// Prints board 
void print_board(u64 red, u64 red_k, u64 black, u64 black_k) {
    puts("   0 1 2 3 4 5 6 7  (cols)");
    puts("  +-----------------+");
    for (int r = 0; r < 8; ++r) {
        printf("%d |", r);
        for (int c = 0; c < 8; ++c) {
            int p = POS(r, c);
            char cell = '.';
            if ((r + c) % 2 == 0) {
                // light square 
                cell = ' ';
            } else {
                
                if (GetBit64(red_k, p)) cell = 'R';       // red king 
                else if (GetBit64(red, p)) cell = 'r';     // red man 
                else if (GetBit64(black_k, p)) cell = 'B';  // black king 
                else if (GetBit64(black, p)) cell = 'b';   // black man 
                else cell = '_';
            }
            printf("%c ", cell);
        }
        printf("| %d\n", r);
    }
    puts("  +-----------------+");
    puts("   0 1 2 3 4 5 6 7  (cols)");
}

// Helpers to check occupancy 
u64 all_pieces(u64 red, u64 red_k, u64 black, u64 black_k) {
    return red | red_k | black | black_k;
}

int is_dark_square(int pos) {
    int r = ROW(pos), c = COL(pos);
    return ((r + c) % 2) == 1;
}

// Determine basic directional single-step targets for a piece at pos 
int target_simple(int pos_from, int dr, int dc) {
    int r = ROW(pos_from) + dr;
    int c = COL(pos_from) + dc;
    if (r < 0 || r >= 8 || c < 0 || c >= 8) return -1;
    return POS(r, c);
}

// Determine jump (capture) target two steps away, and mid square index 
int target_jump(int pos_from, int dr, int dc) {
    int r = ROW(pos_from) + 2 * dr;
    int c = COL(pos_from) + 2 * dc;
    if (r < 0 || r >= 8 || c < 0 || c >= 8) return -1;
    return POS(r, c);
}

int mid_square(int pos_from, int dr, int dc) {
    int r = ROW(pos_from) + dr;
    int c = COL(pos_from) + dc;
    if (r < 0 || r >=8 || c < 0 || c >=8) return -1;
    return POS(r, c);
}

// Player IDs 
enum { PLAYER_RED = 0, PLAYER_BLACK = 1 };

int is_valid_simple_move(u64 red, u64 red_k, u64 black, u64 black_k,
                         int player, int from, int to) {
    if (!valid_pos64(from) || !valid_pos64(to)) return 0;
    if (!is_dark_square(from) || !is_dark_square(to)) return 0;
    u64 occupied = all_pieces(red, red_k, black, black_k);
    if (GetBit64(occupied, to)) return 0; 
    int r_from = ROW(from), r_to = ROW(to);
    int c_from = COL(from), c_to = COL(to);
    int dr = r_to - r_from;
    int dc = c_to - c_from;
    if (abs(dr) != 1 || abs(dc) != 1) return 0;

    if (player == PLAYER_RED) {
        if (GetBit64(red_k, from)) return 1; 
        return (dr == -1); 
    } else {
        if (GetBit64(black_k, from)) return 1;
        return (dr == 1); 
    }
}

// Return 1 if capture move (jump) is valid for player; if valid fill mid_out 
int is_valid_capture(u64 red, u64 red_k, u64 black, u64 black_k,
                     int player, int from, int to, int *mid_out) {
    if (!valid_pos64(from) || !valid_pos64(to)) return 0;
    if (!is_dark_square(from) || !is_dark_square(to)) return 0;
    u64 occupied = all_pieces(red, red_k, black, black_k);
    if (GetBit64(occupied, to)) return 0; 
    int r_from = ROW(from), r_to = ROW(to);
    int c_from = COL(from), c_to = COL(to);
    int dr = r_to - r_from;
    int dc = c_to - c_from;
    if (abs(dr) != 2 || abs(dc) != 2) return 0;
    int mid = mid_square(from, dr/2, dc/2);
    if (mid < 0) return 0;
    if (player == PLAYER_RED) {
        if (GetBit64(black, mid) || GetBit64(black_k, mid)) {
            if (mid_out) *mid_out = mid;
            
            if (GetBit64(red_k, from)) return 1;
            return (dr == -2);
        } else return 0;
    } else {
        if (GetBit64(red, mid) || GetBit64(red_k, mid)) {
            if (mid_out) *mid_out = mid;
            if (GetBit64(black_k, from)) return 1;
            return (dr == 2);
        } else return 0;
    }
}

// Apply a move (either simple or capture). Returns 1 if successful. 
int apply_move(u64 *red, u64 *red_k, u64 *black, u64 *black_k,
               int player, int from, int to, int *captured_pos) {
    if (captured_pos) *captured_pos = -1;
    u64 *my = (player == PLAYER_RED) ? red : black;
    u64 *my_k = (player == PLAYER_RED) ? red_k : black_k;
    u64 *op = (player == PLAYER_RED) ? black : red;
    u64 *op_k = (player == PLAYER_RED) ? black_k : red_k;

    // ensure piece exists at from and it belongs to player 
    if (!GetBit64(*my, from) && !GetBit64(*my_k, from)) return 0;

    // check capture first 
    int mid;
    if (is_valid_capture(*red, *red_k, *black, *black_k, player, from, to, &mid)) {
        // move piece from->to 
        int was_king = GetBit64(*my_k, from);
        // clear from 
        *my = ClearBit64(*my, from);
        *my_k = ClearBit64(*my_k, from);
        // remove captured 
        *op = ClearBit64(*op, mid);
        *op_k = ClearBit64(*op_k, mid);
        if (captured_pos) *captured_pos = mid;
        // set to: if was king, set king bit; else set man bit and maybe promote 
        int promote = 0;
        if (!was_king) {
            if (player == PLAYER_RED && ROW(to) == 0) promote = 1;
            if (player == PLAYER_BLACK && ROW(to) == 7) promote = 1;
        }
        if (was_king || promote) *my_k = SetBit64(*my_k, to);
        else *my = SetBit64(*my, to);
        return 1;
    }

    // otherwise simple move 
    if (is_valid_simple_move(*red, *red_k, *black, *black_k, player, from, to)) {
        int was_king = GetBit64(*my_k, from);
        *my = ClearBit64(*my, from);
        *my_k = ClearBit64(*my_k, from);
        int promote = 0;
        if (!was_king) {
            if (player == PLAYER_RED && ROW(to) == 0) promote = 1;
            if (player == PLAYER_BLACK && ROW(to) == 7) promote = 1;
        }
        if (was_king || promote) *my_k = SetBit64(*my_k, to);
        else *my = SetBit64(*my, to);
        return 1;
    }

    return 0;
}

// Get whether player has any legal move (simple or capture) 
int has_any_moves(u64 red, u64 red_k, u64 black, u64 black_k, int player) {
    u64 my = (player == PLAYER_RED) ? (red | red_k) : (black | black_k);
    u64 occupied = all_pieces(red, red_k, black, black_k);

    for (int pos = 0; pos < 64; ++pos) {
        if (!GetBit64(my, pos)) continue;
        if (!is_dark_square(pos)) continue;
        int r = ROW(pos), c = COL(pos);
        // possible dr/dc deltas: diagonal neighbors 
        int deltas[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
        for (int d = 0; d < 4; ++d) {
            int dr = deltas[d][0], dc = deltas[d][1];
            // check simple move 
            int t = target_simple(pos, dr, dc);
            if (t >= 0 && is_valid_simple_move(red, red_k, black, black_k, player, pos, t)) return 1;
            // check capture 
            int mid; int j = target_jump(pos, dr, dc);
            if (j >= 0 && is_valid_capture(red, red_k, black, black_k, player, pos, j, &mid)) return 1;
        }
    }
    return 0;
}

// Count pieces for player (incl kings) 
int count_player_pieces(u64 my, u64 my_k) {
    return CountBits64(my) + CountBits64(my_k);
}

// Simple turn loop 
void game_loop() {
    u64 red, red_k, black, black_k;
    init_start_position(&red, &red_k, &black, &black_k);

    int current = PLAYER_RED; // red moves first 
    char line[256];

    while (1) {
        print_board(red, red_k, black, black_k);
        // Win check: opponent has 0 pieces or no moves 
        int red_count = count_player_pieces(red, red_k);
        int black_count = count_player_pieces(black, black_k);
        if (red_count == 0) { puts("Black wins!"); break; }
        if (black_count == 0) { puts("Red wins!"); break; }
        if (!has_any_moves(red, red_k, black, black_k, current)) {
            if (current == PLAYER_RED) puts("Red has no moves. Black wins!");
            else puts("Black has no moves. Red wins!");
            break;
        }

        if (current == PLAYER_RED) printf("Red's turn (r) - enter move: from_row from_col to_row to_col\n");
        else printf("Black's turn (b) - enter move: from_row from_col to_row to_col\n");
        printf("Example: 5 0 4 1  (enter coordinates 0..7). Type 'q' to quit.\n> ");

        if (!fgets(line, sizeof(line), stdin)) break;
        if (line[0] == 'q' || line[0] == 'Q') {
            puts("Quitting.");
            break;
        }

        int fr, fc, tr, tc;
        int items = sscanf(line, "%d %d %d %d", &fr, &fc, &tr, &tc);
        if (items != 4) {
            puts("Invalid input. Enter four integers or 'q'.");
            continue;
        }
        if (fr < 0 || fr > 7 || fc < 0 || fc > 7 || tr < 0 || tr > 7 || tc < 0 || tc > 7) {
            puts("Coordinates must be between 0 and 7.");
            continue;
        }
        int from = POS(fr, fc);
        int to = POS(tr, tc);
        u64 my = (current == PLAYER_RED) ? (red | red_k) : (black | black_k);
        if (!GetBit64(my, from)) {
            puts("No your piece at 'from' position.");
            continue;
        }
        int captured;
        if (apply_move(&red, &red_k, &black, &black_k, current, from, to, &captured)) {
            
            if (captured != -1) {
                int piece_pos = to;
                int continue_capture = 1;
                while (continue_capture) {                  
                    int mid;
                    int found = 0;
                    int deltas[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
                    for (int d = 0; d < 4 && !found; ++d) {
                        int dr = deltas[d][0], dc = deltas[d][1];
                        int landing = target_jump(piece_pos, dr, dc);
                        if (landing < 0) continue;
                        if (is_valid_capture(red, red_k, black, black_k, current, piece_pos, landing, &mid)) {
                            
                            printf("Forced additional capture from %d,%d to %d,%d\n", ROW(piece_pos), COL(piece_pos), ROW(landing), COL(landing));
                            apply_move(&red, &red_k, &black, &black_k, current, piece_pos, landing, &captured);
                            piece_pos = landing;
                            found = 1;
                        }
                    }
                    if (!found) continue_capture = 0;
                }
            }          
            current = (current == PLAYER_RED) ? PLAYER_BLACK : PLAYER_RED;
        } else {
            puts("Invalid move (not legal). Try again.");
        }
    }
}

//Simple tests for Phase 1 functions
void test_phase1() {
    puts("Phase 1 tests:");
    u32 v = 0;
    printf("Initial v = ");
    PrintBinary_u32(v);
    v = SetBit(v, 3);
    printf("After SetBit(v,3): ");
    PrintBinary_u32(v);
    v = ToggleBit(v, 3);
    printf("After ToggleBit(v,3): ");
    PrintBinary_u32(v);
    v = SetBit(v, 0);
    v = SetBit(v, 31);
    printf("After setting bit 0 and 31: ");
    PrintBinary_u32(v);
    printf("CountBits: %d\n", CountBits_u32(v));
    printf("Hex: ");
    PrintHex_u32(v);
}

// Main
int main(int argc, char **argv) {
    puts("Owl Tech - BitBoard Checkers (C)");
    puts("Phase 1 and Phase 2 demonstration\n");

    test_phase1();
    puts("\nStarting checkers game...\n");
    game_loop();
    return 0;
}
