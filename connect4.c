#include <stdio.h>
#include <stdbool.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <stdarg.h>

// Web only: waits for one line typed into the page's terminal, copies it into buf
EM_ASYNC_JS(int, web_read_line, (char *buf, int size), {
    const line = await requestLineInput();
    const bytes = new TextEncoder().encode(line);
    const n = Math.min(bytes.length, size - 1);
    HEAPU8.set(bytes.subarray(0, n), buf);
    HEAPU8[buf + n] = 0;
    return n;
});

// Same job as scanf: read a line, then let sscanf parse it with your format
static int web_scanf(const char *fmt, ...) {
    char line[256];
    int blank;
    fflush(stdout);                     // pushes the prompt out now, no newline needed
    do {                                // skip empty lines, like " %d" skips whitespace
        web_read_line(line, sizeof line);
        blank = 1;
        for (char *p = line; *p; p++)
            if (*p != ' ' && *p != '\t' && *p != '\n' && *p != '\r') { blank = 0; break; }
    } while (blank);
    va_list args;
    va_start(args, fmt);
    int r = vsscanf(line, fmt, args);
    va_end(args);
    return r;
}
#define scanf web_scanf
#endif
/* 
|| + - +
\/
*/
void init();
void show();
int take_col();
int col_full(int col);
int putin(int col,char a);
int checker(int spot,int col);

int column(int spot,int col);
int diag_check(int spot);
/*
int col1(int spot);
int col2(int spot);
int col3(int spot);
int col4(int spot);
int col5(int spot);
int col6(int spot);
int col6(int spot);
int col7(int spot);
*/

int row(int spot);

char char1='~';
char char2='*';
char play1='X';
char play2='O';
char play = 'X';
char grid[42];

int main(){
    setbuf(stdout, NULL); //imp for web deploymet.
    bool run = true;
    printf("\nConnect 4 is a game where you and your opponent take turns to connect 4 of your coins (X's or O's).\nYou will win with orders which are vertically,horizontally,or diagonally.\n");
    printf("Player 1 will hold 'X' coins.\n");
    printf("Player 2 will hold 'O' coins.\n");
    init();
    show();
    int step =1;
    while (run){
        if (step > 42){
            printf("It's a draw!");
            break;
        }
        if (step%2 == 0){
            play = play2;
            printf("\n%d. Player 2 will place '%c' now.\n",step,play);
        }
        else{
            play = play1;
            printf("\n%d. Player 1 will place '%c' now.\n",step,play);
        }
        int val = take_col();
        if (val == -1){
            run = false;
        }
        else{
            //printf("Noted.");
            int spot = putin(val,play);
            int game = checker(spot,val);
            if (game){
                printf("Game Over! '%c' wins!\n",play);
                run = false;
                break;
            }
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
        printf("\nEnter column number (Or enter '0' to exit.) -->");
        scanf("%d",&col);
        col -= 1;//converts to array co-ords as array starts from 0.
        if (col<7 && col > -1){//defines 0 to 6 for array column range.
            if(col_full(col) == 1){
            printf("\nColumn Full. Try Another Column.\n");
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
            printf("\nInvalid Column. Try Again.\n");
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

int putin(int col,char a){
    /*Arithmetic progression , An = A + (n-1)d 
    therefore, index_in_array = (col)+(n-1)7
    we keep incrementing n by 1. n starts from 1.
    But we have to start from BOTTOM. We know that n can ONLY be from n=1 to n=6. 
    Hence this for loop -->
    */
    for (int i = 6;i>0;i--){
        int place = (col + ((i-1)*7));
        //printf("Checking for %d place now.It is %c.\n",place,grid[place]);
        if (grid[place] == char1 || grid[place] == char2){
            grid[place] = a;
            printf("\n");
            show();
            return place;
        }
    }
}

int checker(int spot,int col){
    //column is given as col
    //to find row we simply divide by 7 ! (quotient+1) IS THE ROW!!!!! try yourself at any place.
    //eg. 16/7,quotient is 2.28 --> so 2+1 = 3. Hence 16 place is in 3rd row!
    float decimal_row = spot/7.0;//otherwise it does integer div and rounds off quotient to nearest int.
    int int_row = decimal_row + 1;
    int match = 0;
    //column will check for HORIZONTAL matches
    /*
    switch (col){
        case 1:
            match = col1(spot);
            break;
        case 2:
            match = col2(spot);
            break;
        case 3:
            match = col3(spot);
            break;
        case 4:
            match = col4(spot);
            break;
        case 5:
            match = col5(spot);
            break;
        case 6:
            match = col5(spot);
            break;
        case 7:
            match = col5(spot);
            break;
    }
    */
   match = column(spot,col);
    if (match){
        //printf("Game Over!",play);
        return 1;
    }
    else{
    //row will check for VERTICAL matches. Yes. Why spot < 21 ? Explained in row() func. HINT:- Check array_grid.png
        if (spot < 21){
            match = row(spot);
        }
         if (match){
        return 1;
        }
        else{
            match = diag_check(spot);
            if (match){
                return 1;
            }
            else{
                return 0;
            }
        }
    }
}



/*
LEGACY IMPLEMENTATION WITH SWITCH CASE (MINIMIZE):-

int col1(int spot){
    //right side
    int right_continuous = 0;
    int i = spot+1;//spot
    while(grid[i]== play && i<(spot+7)){//left would be i < spot-smth
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col2(int spot){
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while(grid[i]== play && i<(spot+6)){//left would be i < spot-smth
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-2)){//left would be i < spot-smth
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col3(int spot){
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while(grid[i]== play && i<(spot+5)){//-1 with each new col
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-3)){//-1 with each new col
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col4(int spot){//done
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while(grid[i]== play && i<(spot+4)){//-1 with each new col
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-4)){//-1 with each new col
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col5(int spot){//done
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while(grid[i]== play && i<(spot+3)){//-1 with each new col
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-5)){//-1 with each new col
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col6(int spot){//done
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while(grid[i]== play && i<(spot+2)){//-1 with each new col
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-6)){//-1 with each new col
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int col7(int spot){//done
    //right side
    int right_continuous = 0;//can't go further right as this is 7th col.
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while(grid[j]== play && j>(spot-7)){//-1 with each new col,even though this is last col, let it traverse FULL row, for safety.
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}
*/

int column(int spot,int col){
    col += 1;
    //right side
    int right_continuous = 0;
    int i = spot+1;//we go right from here,as i = spot will count grid[spot] twice.
    while( i<(spot+(8-col)) && grid[i]== play ){//left would be i < spot-smth
        i += 1;
        right_continuous += 1;
    }
    //left side
    int left_continuous = 0;//can't go further left as this is 1st col.
    int j = spot-1;//we check left from here,as if take spot, it'll count that too.
    while( j>(spot-col) && grid[j]== play ){//left would be i < spot-smth
        j -= 1;
        left_continuous += 1;
    }
    if ((right_continuous+left_continuous+1)>=4){//+1 is the spot itself
        return 1;
    }
    else{
        return 0;
    }
}


//vertical checks


int row(int spot){//done
    //down NOW THE FUN PART IS THAT FOR COLUMN I AM 100% SURE THAT THERE IS ABSOLUTELY NOTHING ABOVE THE SPOT IN THAT PARTICULAR COLUMN.
    //THIS IS BECAUSE HOW THE GAME IS! SO I only HAVE TO DO THE DOWN DIRECTION,THAT TOO ONLY IF HEIGHT IS 4 OR MORE, ELSE NO NEED.
    //PLUS THE CODE CAN BE REPLICATED, AS ALL IT DOES IS +7 +7 +7 !!(AS ONE IS SPOT ITSELF, ONLY THREE MORE DOWN TO MAKE 4 TOTAL)
    //CHECK THE ARRAY_GRID.png, SPOT MUST BE LESS THAN 21 FOR THERE TO BE  ATLEAST 4 ELEMENTS TO BE BELOW IT!!!!
    //so if spot is say 25, it only has 32 and 39 below in it, so ain't no way there's 4 happening!  
    int down = 0;
    int i = spot+7;//we go DOWN from here,as i = spot will count grid[spot] twice.
    while(i<(spot+22)){//max it'll check till spot+21 (+7,+7,+7) before connect 4 happens.
        if (grid[i] == play){
        down += 1;
        i += 7;
        }
        else{
            break;
        }
    }
    //no need to check up!!!!!
    if ((down+1)==4){//+1 is due to the spot itself
        return 1;
    }
    else{
        return 0;
    }
}

int diag_check(int spot){

    /*basicallly,COMMON rule for diagonal check, is we shall store prev row value, and compare with next, they should ALWAYS be
    separated by 1, and NO MORE, NO LESS.
    */

    //top left = spot --> spot-8 --> spot-16 --> spot-24 MAX EXCEPTION :- All Multiples of 7
        int top_left = 0;//prev row is 0
        int prev_row = spot/7.0;//to get real row we do a +1 to this, but we are gonna check row-diff forit to be 1, so won't matter.
        for(int i = 1;i<4;i++){
            int grid_val = spot - (8*i);
            int curr_row = grid_val/7.0;//1
            if((prev_row-curr_row) != 1){
                break;
            }//no else needed as anyway gonna break.
            if (grid_val < 42 && grid_val > -1){ //to prevent overshooting grid length
                if (grid[grid_val] == play){
                    top_left += 1;
                    prev_row = curr_row;
                }
                else{
                    break;
                }
            }
            else{
                break;
            }
        }
    //top right= spot --> spot-6 --> spot-12 --> spot-18 MAX 
        //EXCEPTION :- 7th col, so 6-13-20-27 AP and middle elem.
        //SOLVED- row diff 1 MANDATORY.
        int top_right = 0;
        prev_row = spot/7.0;//2
        for(int i = 1;i<4;i++){
            int grid_val = spot - (6*i);//20-6 = 14
            int curr_row = grid_val/7.0;//2
            if((prev_row-curr_row) != 1){//2-2 != 1;
                break;
            }
            if (grid_val < 42 && grid_val > -1){ //to prevent overshooting grid length
                if (grid[grid_val] == play){
                    top_right += 1;
                    prev_row = curr_row;
                }
                else{
                    break;
                }
            }
            else{
                break;
            }
        }
    //bottom left = spot --> spot+6 --> spot+12 --> spot+18 MAX EXCEPTION :- 2nd column(1-36) sol - if ending on same row,break.
        int bottom_left = 0;
        prev_row = spot/7.0;
        for(int i = 1;i<4;i++){
            int grid_val = spot + (6*i);
            int curr_row = grid_val/7.0;
            if((curr_row-prev_row) != 1){
                break;
            }
            if (grid_val < 42 && grid_val > -1){ //to prevent overshooting grid length
                if (grid[grid_val] == play){
                    bottom_left += 1;
                    prev_row = curr_row;
                }
                else{
                    break;
                }
            }
            else{
                break;
            }
        }
    //bottom right= spot --> spot+8 --> spot+16 --> spot+24 MAX EXCEPTION :- 5th column(5-40) sol - if rows sep gap is 2, break.
        int bottom_right = 0;
        prev_row = spot/7.0;
        for(int i = 1;i<4;i++){
            int grid_val = spot + (8*i);
            int curr_row = grid_val/7.0;
            if((curr_row-prev_row) != 1){
                break;
            }
            if (grid_val < 42 && grid_val > -1){ //to prevent overshooting grid length
                if (grid[grid_val] == play){
                    bottom_right += 1;
                    prev_row = curr_row;
                }
                else{
                    break;
                }
            }
            else{
                break;
            }
        }

    //top left + bottom right + 1 >= 4

    if ((top_left + bottom_right+1) >= 4){
        return 1;
    }

    //top right + bottom left + 1 >= 4

    else if(top_right + bottom_left + 1 >= 4){
        return 1;
    }

    else{
    return 0;
    }
}