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
    printf("\n");                       // ends the prompt line so it shows on the page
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