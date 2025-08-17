#include <stdio.h>
#include <conio.h>
#include <windows.h>
#define W 20
#define H 10

int x, y, fx, fy, score, gameOver;
int tailX[100], tailY[100], nTail;
enum Dir { LEFT, RIGHT, UP, DOWN, STOP } dir;

void setup() {
    x = W/2; y = H/2;
    fx = rand()%W; fy = rand()%H;
    score = 0; nTail = 0; dir = STOP; gameOver = 0;
}

void draw() {
    system("cls");
    for (int i=0;i<W+2;i++) printf("#"); printf("\n");
    for (int i=0;i<H;i++) {
        for (int j=0;j<W;j++) {
            if (j==0) printf("#");
            if (i==y && j==x) printf("O");
            else if (i==fy && j==fx) printf("F");
            else {
                int p=0;
                for(int k=0;k<nTail;k++)
                    if(tailX[k]==j && tailY[k]==i){printf("o");p=1;}
                if(!p) printf(" ");
            }
            if (j==W-1) printf("#");
        }
        printf("\n");
    }
    for (int i=0;i<W+2;i++) printf("#");
    printf("\nScore:%d\n",score);
}

void input() {
    if (_kbhit()) {


        switch(_getch()) {
            case 'a': dir=LEFT; break;
            case 'd': dir=RIGHT; break;
            case 'w': dir=UP; break;
            case 's': dir=DOWN; break;
            case 'x': gameOver=1; break;
        }
    }
}

void logic() {
    int px=x, py=y, tx, ty;
    for(int i=0;i<nTail;i++){
        tx=tailX[i]; ty=tailY[i];
        tailX[i]=px; tailY[i]=py;
        px=tx; py=ty;
    }
    if(dir==LEFT) x--;
    if(dir==RIGHT) x++;
    if(dir==UP) y--;
    if(dir==DOWN) y++;
    if(x<0||x>=W||y<0||y>=H) gameOver=1;
    for(int i=0;i<nTail;i++)
        if(tailX[i]==x && tailY[i]==y) gameOver=1;
    if(x==fx && y==fy){
        score+=10; fx=rand()%W; fy=rand()%H; nTail++;
    }
}

int main() {
    setup();
    while(!gameOver){ draw(); input(); logic(); Sleep(100); }
    printf("Game Over!\n");
}
