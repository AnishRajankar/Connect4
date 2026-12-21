#include <stdio.h>
#include <stdbool.h>
/* 
|| + - +
\/
*/
void init();
void show();
int take_col();
int col_full(int col);
void putin(int col,char a);


char char1='~';
char char2='*';
char play1='X';
char play2='O';
char grid[42];

int main(){
    setbuf(stdout, NULL); //imp for web deploymet.
    bool run = true;
    init();
    show();
    int step =1;
    while (run){
        char player= play1;
        if (step%2 == 0){
            player = play2;
        }
        int val = take_col();
        if (val == -1){
            run = false;
        }
        else{
            printf("Noted.");
            putin(val,player);
            step += 1;
        }
        }
        printf("\nThank You.\n");
        printf(" ");
        return 0;
}

void init(){
    char prev;
    for(int i = 0; i<42;i++){
        if (i%7 == 0){
        grid[i] = char1;
        prev = char1;
        }
        else{
            if (prev == char1){
                grid[i] = char2;
                prev = char2;
            }
            else{
                grid[i] = char1;
                prev = char1;
            }
        }
    }
}

void show(){
    
    printf("\n");
    //columns
    for(int i = 1; i<8;i++){
        if (i == 7){
        printf("  %d ",i);
        }
        else{
            printf("  %d ",i);
        }
    }
    printf("\n");
    int row = 1;
    for(int i = 0; i<42;i++){
            int AP = (6 + ((row-1)*7));
            if (i != AP || i==0){//Arithmetic Progression as An = A + (n-1)d
            printf("| %c ",grid[i]);
            }
            else{
                printf("| %c |",grid[i]);
                printf("\n");
                row += 1;
            }
        
        
    }
    printf("\n");
}

int take_col(){
    int col;
    bool run_loop = true;
    while (run_loop){
        printf("Enter column number (Or enter '0' to exit.) -->");
        scanf("%d",&col);
        col -= 1;//converts to array co-ords as array starts from 0.
        if (col<7 && col > -1){//defines 0 to 6 for array column range.
            if(col_full(col) == 1){
            printf("Column Full. Try Another Column.\n");
            }
            else{
            run_loop=false;
            return col;
            }
        }
        else if(col == -1){
            return -1;
        }
        else{
            printf("Invalid Column. Try Again.\n");
        }
    }
    return col;
}

int col_full(int col){
    if (grid[col] == play1 || grid[col] == play2){
        return 1;//this means column is full.
    }
    else{
        return 0;
    }
}

void putin(int col,char a){
    /*Arithmetic progression , An = A + (n-1)d 
    therefore, index_in_array = (col)+(n-1)7
    we keep incrementing n by 1. n starts from 1.
    But we have to start from BOTTOM. We know that n can ONLY be from n=1 to n=6. 
    Hence this for loop -->
    */
    for (int i = 6;i>0;i--){
        int place = (col + ((i-1)*7));
        printf("Checking for %d place now.It is %c.\n",place,grid[place]);
        if (grid[place] == char1 || grid[place] == char2){
            grid[place] = a;
            printf("Placed! \n");
            break;
        }
    }
    show();
}