#include <algorithm>
#include <iostream>
#include<cstdlib>
#include<ctime>
#include<string>
const int max=20;
void makeboard(int row, int col,bool mine[max][max],bool box_revealed[max][max]){
    for(int i=0;i<row;i++) {
        for(int j=0;j<col;j++) {
            mine[i][j]=0;
            box_revealed[i][j]=0;
        }
    }
}
void plot_mines(int row,int col,bool mine[max][max],int num_mines) {
    int plot=0;
    while(plot<num_mines) {
        int R=rand()%row,C=rand()%col;
        if(mine[R][C]==0) {
            mine[R][C]=1;
            plot++;
        }
    }
}
using namespace std;
int main() {
    srand(time(0));
    return 0;
}