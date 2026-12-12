#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>            //termios, TCSANOW, ECHO, ICANON
#include <unistd.h>     //STDIN_FILENO


int strequal(char str1[],char str2[]){
    int i = 0;
    while (true) {
	if (str1[i] == '\0' && str1[i] == '\0'){
	    return 1;
	}
	else if( str1[i] != str2[i] ){
	    return 0;
	}
	i++;
    }
}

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

void printboard(int board[4][4],int clear) {
    printf("\n");
    if (clear){
	printf("\033[2J\033[H"); //clear screen
    }
    int num;
    for (int y=0;y < 4; ++y) {
	for (int x=0 ; x<4 ; ++x) {
	    if (board[y][x] == 0){
		printf("-    ");
	    }
	    else if (board[y][x] < 14){
		num = 1 << board[y][x];
		printf("%d",num);
		for(int i = 0; i< 5-sizenum(num);++i){
		    printf(" ");
		}
	    }
	    else { 
		printf("2^%d ",board[y][x]);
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
    board[i/4][i%4] = rand()%2 + 1;
    //*(board + (i*4)) = 2*(rand()%2+1);
    return 0;
}

int getboard(int board[4][4],int a,int b,int dir[2]){
    if (dir[0]) {
	if (dir[1]) {
	    return board[a][b];
	}
	else {
	    return board[a][3-b];
	}
    }
    else {
	if (dir[1]) {
	    return board[b][a];
	}
	else {
	    return board[3-b][a];
	}
    }
}

void setboard(int board[4][4],int a,int b,int value,int dir[2]){
    if (dir[0]) {
	if (dir[1]) {
	    board[a][b] = value;
	}
	else {
	    board[a][3-b] = value;
	}
    }
    else {
	if (dir[1]) {   
	    board[b][a] = value;
	}
	else {
	    board[3-b][a] = value;
	}
    }
}

void copyboard(int board1[4][4], int board2[4][4]) {
    for (int y = 0; y < 4; ++y){ for (int x = 0; x < 4; ++x){
	    board2[y][x] = board1[y][x];
    }}
}

int compareboard(int board1[4][4], int board2[4][4]) {
    for (int y = 0; y < 4; ++y){ for (int x = 0; x < 4; ++x){
	if (board1[y][x] != board2[y][x]) {
	    return 0;
	}
    }}
    return 1;
}

int move(int board[4][4],int dir[2]){ 
    for (int y = 0; y < 4; ++y){ for (int x = 1; x < 4; ++x){
	if (getboard(board,y,x,dir) != 0){
	    int i = x - 1;
	    while ( ( getboard(board,y,i,dir) == 0  ) && i>=0 ){
		i--;
	    }

	    if (getboard(board,y,i,dir) != getboard(board,y,x,dir) || i < 0) {
		i++;
	    }
	    //printf("#%d,%d #",i,x);  
	    if (i < x){
		//printf("shifted %d from %d,%d to %d,%d\n",board[y][x],x,y,i,y);
		if ( getboard(board,y,i,dir) == 0) {
		    setboard(board,y,i,getboard(board,y,x,dir),dir);
		    setboard(board,y,x,0,dir);
		}
		else {
		    setboard(board,y,i,getboard(board,y,x,dir)+1,dir);
		    setboard(board,y,x,0,dir);
		}
	    }
	}
    } }
}
int main(int argc,char *argv[]){
    int debug = 0;
    for(int i = i;i<argc;++i){
	if (strequal(argv[i],"-d")){
	    debug = 1;
	}
    }
    int c;   
    static struct termios oldt, newt;

    /*tcgetattr gets the parameters of the current terminal
    STDIN_FILENO will tell tcgetattr that it should write the settings
    of stdin to oldt*/
    tcgetattr( STDIN_FILENO, &oldt);
    /*now the settings will be copied*/
    newt = oldt;

    /*ICANON normally takes care that one line at a time will be processed
    that means it will return if it sees a "\n" or an EOF or an EOL*/
    newt.c_lflag &= ~(ECHO | ICANON | ISIG);          

    /*Those new settings will be set to STDIN
    TCSANOW tells tcsetattr to change attributes immediately. */
    tcsetattr( STDIN_FILENO, TCSANOW, &newt);


    printf("\e[?25l"); //hide cursor
    srand(time(NULL));
    char inputs[] = "hjkl";
    int inputmap[4][2] = {{1,1},{0,0},{0,1},{1,0}};
    char input;
    int board[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    int tempboard[4][4];
    addtoboard(board);
    addtoboard(board);
    int running =  true;
    while (running){
	printboard(board,!debug);
	//printf("> ");
	//fgets(input, sizeof(input), stdin);
	input = getchar();
	//printf("got inp '%c'\n",input[0]);
	for(int i = 0; i < 4;++i) {
	    if (input == inputs[i]){
		//printf("%d:%d:",inputmap[i][0],inputmap[i][1]);
		copyboard(board , tempboard);
		//printf("tempboard:\n");
		//printboard(tempboard);
		move(board,inputmap[i]);
		printf("%d",board != tempboard);
		if (!compareboard(board,tempboard)) { 
		    addtoboard(board);
		}
	    }
	}
	running = false;
	for(int i = 0;i<4;++i){
	    copyboard(board,tempboard);
	    move(tempboard,inputmap[i]);
	    if (!compareboard(board,tempboard)){
		running = true;
	    }
	}
	if (input == 3) {
	    running = false;
	}
    }
    printboard(board,!debug);
    if (input == 3){
	printf("\bUser ended session - Game Over\n");
    }
    else {
	printf("\bGame Over\n");
    }
    tcsetattr( STDIN_FILENO, TCSANOW, &oldt); //reset terminal
    printf("\e[?25h"); //show cursor
    return 0; 
}

