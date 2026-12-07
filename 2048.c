#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int sizenum(int num) {
    int size = 0;
    if( num == 0){
	return 1;
    }
    while(num > 0){
	num = num / 10;
	size++;
    }
    return size;
}

void printboard(int board[4][4]) {
    for (int y=0;y < 4; ++y) {
	for (int x=0 ; x<4 ; ++x) {
	    if (board[y][x] != 0 ){
		printf("%d",board[y][x]);
	    }
	    else {
		printf("-");
	    }
	    for(int i = 0; i< 5-sizenum(board[y][x]);++i){
		printf(" ");
	    }
	}
	printf("\n\n");
    }
}
int emptyinboard(int board[4][4]){

    int count = 0;
    for (int y=0;y < 4; ++y) {
	for (int x=0;x < 4; ++x) {
	    if(board[y][x] == 0){
		count++;
	    }
	}
    }
    return count;
}
int addtoboard(int board[4][4]) {
    int empty = emptyinboard(board);
    if (empty == 0) {
	return 1;
    }
    int num = rand() % empty;    
    int i = 0;
    while (board[i/4][i%4] != 0){
	i++;
    }
    while(i<num){
	i++;
	while (board[i/4][i%4] != 0){
	    i++;
	}
    }
    //printf("%d:%d:%d:%d:\n",empty,board[i/4][i%4],i,num);
    board[i/4][i%4] =  2*(rand()%2+1);
    //*(board + (i*4)) = 2*(rand()%2+1);
    return 0;
}
int main(){
    srand(time(NULL));
    char inputs[] = "hjkl";
    int inputmap[][2] = {{0,-1},{1,-1},{0,1},{1,1}};
    int board[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    addtoboard(board);
    addtoboard(board);
    while (true){
	printboard(board);
	printf("> ");
	char inputs[] = "hjkl";
	char input[20];
	fgets(input, sizeof(input), stdin);
	//printf("got inp '%c'\n",input[0]);
	for(int i = 0; i < 4;++i) {
	    if (input[0] == inputs[i]){
		if (input[0] == 'h') { 
		    for (int y = 0; y < 4; ++y){ for (int x = 0; x < 4; ++x){
			if (board[y][x] != 0){
			    int i = 0;
			    while (board[y][i] != 0){
				i++;
			    }
			    if (i < x){
				//printf("shifted %d from %d,%d to %d,%d\n",board[y][x],x,y,i,y);
				board[y][i] = board[y][x];
				board[y][x] = 0;
			    }
			}
		    } }
		}
		else if (input[0] == 'l') { 
		    for (int y = 0; y < 4; ++y){ for (int x = 3; x >= 0; --x){
			if (board[y][x] != 0){
			    int i = 3;
			    while (board[y][i] != 0 ){
				i--;
			    }
			    if (i > x){
				//printf("shifted %d from %d,%d to %d,%d\n",board[y][x],x,y,i,y);
				board[y][i] = board[y][x];
				board[y][x] = 0;
			    } 
			}
		    } }
		}
		else if (input[0] == 'k') { 
		    for (int x = 0; x < 4; ++x){ for (int y = 0; y < 4; ++y){
			if (board[y][x] != 0){
			    int i = 0;
			    while (board[i][x] != 0 ){
				i++;
			    }
			    if (i < y){
				//printf("shifted %d from %d,%d to %d,%d\n",board[y][x],x,y,x,i);
				board[i][x] = board[y][x];
				board[y][x] = 0;
			    }
			}
		    } }
		}
		else if (input[0] == 'j') { 
		    for (int x = 0; x < 4; ++x){ for (int y = 3; y >= 0; --y){
			if (board[y][x] != 0){
			    int i = 3;
			    while (board[i][x] != 0 ){
				i--;
			    }
			    if (i > y){
				//printf("shifted %d from %d,%d to %d,%d\n",board[y][x],x,y,x,i);
				board[i][x] = board[y][x];
				board[y][x] = 0;
			    }
			}
		    } }
		}
		printf("\n");
		addtoboard(board);
	    }
	}
    }
    return 0; 
}

