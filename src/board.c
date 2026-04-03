#include<stdio.h>
#include<stdlib.h>
#include<board.h>

Player curplayer=Redplayer;

Cell board[24][24];
int check[24][24];

int init_board(){
    for(int i=0;i<24;i++){
        for(int j=0;j<24;j++){
            board[i][j].peg=None;
            board[i][j].count=0;
            for(int k=0;k<8;k++){
                board[i][j].connect[k].row=-1;
                board[i][j].connect[k].col=-1;
            }
        }
    }
    
return 1;}


int display_board(){
    Cell cell;
    char c;
    printf("   ");             
    for (int j=0; j<24; j++) {
        printf("%2d ", j+1);      
    }
    printf("\n");
    for (int i=0; i<24; i++) {
        printf("%2d  ", i+1);     
        for (int j=0; j<24; j++) {
            cell = board[i][j];
            switch (cell.peg) {
                case None:{
                    c='.';
                    break;
                }
                case Red:{
                    c='R';
                    break;
                }
                case Black:{
                    c='B';
                    break;
                }
            }
            if((i==0||i==23)&&(j==0|| j==23)){
                printf("   ");
            }
            else{
                printf("%c  ", c);
            }
        }
        printf("\n");
    }
return 1;}

int is_win(int r,int c,Player player)
{
    if (player==Redplayer && r==23) {
        return 1;
    }
    if (player==Blackplayer && c==23) {
        return 1;
    }
    check[r][c]=1;


    for (int k = 0; k <board[r][c].count; k++){
        int nr = board[r][c].connect[k].row;
        int nc = board[r][c].connect[k].col;
        if (!check[nr][nc]){
            if(is_win(nr, nc, player)){
                return 1;
            }    
        }
    }

return 0;
}



int check_gamecompletion(Player player){
    for(int i=0;i<24;i++){
        for(int j=0;j<24;j++){
            check[i][j]=0;
        }
    }
    if (player==Redplayer) {
        for (int j=0;j<24;j++)
            if ( board[0][j].peg==Red)
                if (is_win(0,j,Redplayer))
                    return 1;
    }
    else {
        for (int i=0;i<24;i++)
            if (board[i][0].peg==Black)
                if (is_win(i,0,Blackplayer))
                    return 1;
    }
return 0;}

int change_player(){
    if(curplayer==Redplayer){
        curplayer=Blackplayer;
    }
    else{
        curplayer=Redplayer;
    }
return 1;}



int orientation(int r1,int c1,int r2,int c2,int r3,int c3){
    int val=(c2-c1)*(r3-r1)-(r2-r1)*(c3-c1);
    if(val==0){
        return 0;
    }  
    return (val > 0) ? 1 : 2;  
}


int lines_cross(int r1,int c1,int r2,int c2,int r3,int c3,int r4,int c4){
    int o1=orientation(r1,c1,r2,c2,r3,c3);
    int o2=orientation(r1,c1,r2,c2,r4,c4);
    int o3=orientation(r3,c3,r4,c4,r1,c1);
    int o4=orientation(r3,c3,r4,c4,r2,c2);
    return (o1 != o2 && o3 != o4);
}


int add_connect(int r1,int c1,int r2,int c2){
     for(int i=0;i<24;i++){
        for(int j=0;j<24;j++){
            Cell *cell=&board[i][j];
            for(int k=0;k<8;k++){
                int nr=cell->connect[k].row;
                int nc=cell->connect[k].col;
                if(nr==-1){
                    continue;
                }
                if((i==r1 && j==c1) || (nr==r1 && nc==c1) ||(i==r2 && j==c2) || (nr==r2 && nc==c2)){
                    continue;
                } 
                if(lines_cross(r1,c1,r2,c2,i,j,nr,nc)){
                    printf("Cannot connect (%d,%d) to (%d,%d):lines cross\n",r1+1,c1+1,r2+1,c2+1);
                    return 0;
                }
            }
        }
    }
    for(int i=0;i<8;i++){
        if(board[r1][c1].connect[i].row==-1){
            board[r1][c1].connect[i].row=r2;
            board[r1][c1].connect[i].col=c2;
            board[r1][c1].count++;
            break;
        }
    }
    for(int i=0;i<8;i++){
        if(board[r2][c2].connect[i].row==-1){
            board[r2][c2].connect[i].row=r1;
            board[r2][c2].connect[i].col=c1;
            board[r2][c2].count++;
            break;
        }
    }
return 1;}

int check_connect(int r,int c){
    int dr[8]={-2,-1,1,2,2,1,-1,-2};
    int dc[8]={1,2,2,1,-1,-2,-2,-1};
    Peg apeg=board[r][c].peg;

    for(int i=0;i<8;i++){
        int nr=r+dr[i];
        int nc=c+dc[i];

        if(nr<0||nr>=24 ||nc<0|| nc>=24){
            continue;
        }
        if(board[nr][nc].peg!=apeg){
            continue;
        }
        int exist=0;
        for(int j=0;j<8;j++){
            if(board[r][c].connect[j].row==nr && board[r][c].connect[j].col==nc){
                exist=1;
                break;
            }
        }
        if(exist){
            continue;
        }
        add_connect(r,c,nr,nc);
    }
    
return 1;}

int add_peg(int row,int col,Player player){
    if((board[row-1][col-1].peg==Red)||(board[row-1][col-1].peg==Black)){
        printf("Place aldready occupied\n");
        return 0;
    }
    if(curplayer==Redplayer){
        if((col-1)==0 ||(col-1)==23){
            printf("Invalid position\n");
            return 0;
        }
    }
    if(curplayer==Blackplayer){
        if((row-1)==0 ||(row-1)==23){
            printf("Invalid position\n");
            return 0;
        }
    }
    if(player==Redplayer){
        board[row-1][col-1].peg=Red;
    }
    else{
        board[row-1][col-1].peg=Black;
    }
    check_connect(row-1,col-1);

    display_board();
    if(check_gamecompletion(player)){
        if(player == Redplayer) printf("RED WINS!\n");
        else printf("BLACK WINS!\n");
        exit(0);
        return 1;
    }
    change_player();
return 1;}

int player_input(){
    int row,col;
    if(curplayer==Redplayer){
        printf("Current player: Red\n");
    }
    else{
        printf("Current player: Black\n");
    }
    printf("Add peg (Row Column) or 0 0 to quit: \n");
    scanf("%d %d",&row,&col);

    if (row==0 && col==0) {
        printf("Game ended...\n");
        return -1;  
    }
    add_peg(row,col,curplayer); 
return 1;}




