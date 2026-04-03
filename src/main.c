#include<stdio.h>
#include<board.h>


int main(){
    init_board();
    display_board();
    printf("RED-Top to Bottom\n");
    printf("Black-Left to Right");
        while(1){
            int g=player_input();
            if (g==-1)break;
        }


return 0;}