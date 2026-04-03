#ifndef _BOARD_H_
#define _BOARD_H_

typedef enum Player{
    Redplayer,
    Blackplayer
}Player;

typedef enum Peg{
    None,
    Red,
    Black
}Peg;

typedef struct Connect{
    int row;
    int col;
}Connect;

typedef struct Cell{
    Peg peg;
    Connect connect[8];
    int count;

}Cell;

int player_input();
int display_board();
int init_board();



#endif

