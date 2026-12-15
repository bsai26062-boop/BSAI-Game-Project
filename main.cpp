#include <iomanip>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include<string>
using namespace std;
const int MAX_SIZE=20;
void makeboard(int row, int col,bool mine[MAX_SIZE][MAX_SIZE],bool box_revealed[MAX_SIZE][MAX_SIZE]){
    for(int i=0;i<row;i++) {
        for(int j=0;j<col;j++) {
            mine[i][j]=0;
            box_revealed[i][j]=0;
        }
    }
}
void plot_mines(int row,int col,bool mine[MAX_SIZE][MAX_SIZE],int num_mines) {
    int plot=0;
    while(plot<num_mines) {
        int R=rand()%row,C=rand()%col;
        if(mine[R][C]==0) {
            mine[R][C]=1;
            plot++;
        }
    }
}
bool isvalidcell(int r, int c, int row, int col) {
    return (r>=0 && r<row && c>=0 && c<col);
}
int countsurroundingmines(int r, int c, int col,int row,bool mine[MAX_SIZE][MAX_SIZE]) {
    /*
     r is the row of selected cell
     c is the columns of selected cell
     row is the total number of rows in the board
     col is the total number of columns in the board
     */
    int count=0;
    for (int i=r-1; i<=r+1; i++) {
        for (int j=c-1; j<=c+1; j++) {
            if (i==r && j==c) {
                continue;// this cell is already selected by the user
            }
            if (isvalidcell(i,j,row,col)) {
                if (mine[i][j]==true) {
                    count++;
                }
            }
        }
    }
    return count;
}
bool check(int row,int col,bool mine[MAX_SIZE][MAX_SIZE],bool box_revealed[MAX_SIZE][MAX_SIZE]) {
    for (int r=0;r<row;r++) {
        for (int c=0;c<col;c++) {
            if (!mine[r][c] && !box_revealed[r][c]) {
                return false;
            }
        }
    }
    return true;
}
void printboard(int row,int col,bool mine[MAX_SIZE][MAX_SIZE],bool box_revealed[MAX_SIZE][MAX_SIZE],int lives,bool gameover) {
    std::cout<<"LIVES REMAINING: "<<lives<<"\n\n\n\n";
    std::cout<<std::setw(4)<<"";
    for (int c=0;c<col;c++) {
        std::cout<<std::setw(3)<<c;
    }
    std::cout<<"\n";
    for (int r=0;r<row;r++) {
        std::cout<<std::setw(3)<<r<<"|";
        for (int c=0;c<col;c++) {
            if (gameover && mine[r][c]) {
                std::cout<<std::setw(3)<<"*";
            }
            else if (!box_revealed[r][c]) {
                std::cout<<std::setw(3)<<"#";
            }
            else {
                int adj=countsurroundingmines(r,c,col,row,mine);
                std::cout<<std::setw(3)<<adj;
            }
        }
        std::cout<<"\n";
    }
}
int main() {
    srand(time(0));
    return 0;
}