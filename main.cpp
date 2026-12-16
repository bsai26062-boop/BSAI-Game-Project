#include <iomanip>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include<string>
using namespace std;
void makeboard(int row, int col,bool **& mine,bool**& box_revealed,bool**& flag){
    mine=new bool*[row];
    box_revealed=new bool*[row];
    flag=new bool*[row];
    for(int i=0;i<row;i++) {
        mine[i]=new bool[col];
        box_revealed[i]=new bool[col];
        flag[i]=new bool[col];
        for(int j=0;j<col;j++) {
            mine[i][j]=0;
            box_revealed[i][j]=0;
            flag[i][j]=0;
        }
    }
}
void delete_board(int row,bool** mine,bool** box_revealed,bool**& flag) {
    if (mine!=nullptr) {
        for (int i=0;i<row;i++) {
            delete[] mine[i];
        }
        delete[] mine;
        mine=nullptr;
    }
    if (box_revealed!=nullptr) {
        for (int i=0;i<row;i++) {
            delete[] box_revealed[i];
        }
        delete[] box_revealed;
        box_revealed=nullptr;
    }
    if (flag!=nullptr) {
        for (int i=0;i<row;i++) {
            delete[] flag[i];
        }
        delete[] flag;
        flag=nullptr;
    }
}
void plot_mines(int row,int col,bool** mine,int num_mines) {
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
int countsurroundingmines(int r, int c, int col,int row,bool** mine) {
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
                continue;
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
bool check(int row,int col,bool** mine,bool** box_revealed) {
    for (int r=0;r<row;r++) {
        for (int c=0;c<col;c++) {
            if (!mine[r][c] && !box_revealed[r][c]) {
                return false;
            }
        }
    }
    return true;
}
int numflag(int row,int col ,bool** flag) {
    int count=0; // it counts how many cells are flagged
    for (int r=0;r<row;r++) {
        for (int c=0;c<col;c++) {
            if (flag[r][c]) {
                count++;
            }
        }
    }
    return count;
}
void printboard(int row,int col,bool** mine,bool** box_revealed,int mines_left,int moves,bool gameover,bool** flag,int num_mines) {
    mines_left=num_mines-numflag(row,col,flag);
    cout<<"Mines left are: "<<mines_left<<endl;
    cout<<"Moves: "<<moves<<endl;
    cout<<setw(4)<<"";
    for (int c=0;c<col;c++) {
        cout<<setw(3)<<(c+1);
    }
    cout<<endl;
    for (int r=0;r<row;r++) {
        cout<<setw(3)<<(r+1)<<"|";
        for (int c=0;c<col;c++) {
            if (gameover&&mine[r][c]) {
                cout<<setw(3)<<"*";
            }
            else if (!box_revealed[r][c]) {
                cout<<setw(3)<<"#";
            }
            else if (flag[r][c]) {
                cout<<setw(3)<<"F";
            }
            else {
                int ad=countsurroundingmines(r,c,col,row,mine);
                cout<<setw(3)<<ad;
            }
        }
        cout<<endl;
    }
}
void gridfun(int& row,int& col,int& num_mines) {
    do {
        cout<<"Rows(2-30),Cols(2-30),mines: ";
        cin>>row>>col>>num_mines;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            row=col=num_mines=0;
        }
    }while (row<2||col<2||num_mines<1||num_mines>899||row>30||col>30);
}
void input_validation(int row, int col,bool** mine,bool** box_revealed,bool** flag,int &lives,int &moves,bool& gameover,bool& quit_game) {
    cout<<"Enter you choice for move(r row col/f row col/q): "<<endl;
    string cmd;
    cin>>cmd;
    if (cin.fail()) {
        cin.clear();
        cin.ignore();
        cout<<"Invlaid input"<<endl;
        return;
    }
    if (cmd=="q"||cmd=="Q") {
        cout<<"Quitting game."<<endl;
        quit_game=true;
    }
    else if (cmd=="f"||cmd=="F") {
        int r,c;
        cin>>r>>c;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout<<"Invlaid input"<<endl;
            return;
        }
        r--;
        c--;
        if (!isvalidcell(r, c, row, col)) {
            cout << "The selected cell is out of bounds" << endl;
            return;
        }
        if (box_revealed[r][c]) {
            cout<<"Already revealed cell can not be flagged"<<endl;
            return;
        }
        flag[r][c]=!flag[r][c];
        moves++;
    }
    else if (cmd=="r"||cmd=="R") {
        int r,c;
        cin>>r>>c;
        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout<<"Invlaid input"<<endl;
            return;
        }
        r--;
        c--;

        if (!isvalidcell(r,c,row,col)) {
            cout<<"The selected cell is out of bounds"<<endl;
            return;
        }
        if (flag[r][c]) {
            cout<<"Cell is already flagged.Unflag it first to reveal."<<endl;
            return;
        }
        if (box_revealed[r][c]) {
            cout<<"Cell is already revealed"<<endl;
            return;
        }
        box_revealed[r][c]=true;
        moves++;
        if (mine[r][c]) {
            lives--;
            if (lives>0) {
                cout<<"Hit a mine!!!!Extra life saved you"<<endl;
            }
            else {
                cout<<"Hit a mine!!!!Game over"<<endl;
                gameover=true;
            }
        }
        else if (check(row,col,mine,box_revealed)) {
            cout<<"You cleared all cells  and won"<<endl;
            gameover=true;
        }
    }
    else {
        cout<<"Uknown command"<<endl;
    }
}
int main() {
    srand(time(0));
    char play='y';
    while (play=='y'||play=='Y') {
        int row=0,col=0,num_mines=0;
        gridfun(row,col,num_mines);
        bool** mine=nullptr;
        bool** box_revealed=nullptr;
        bool** flag=nullptr;
        makeboard(row,col,mine,box_revealed,flag);
        plot_mines(row,col,mine,num_mines);
        int moves=0;
        int lives=2; //this includes 1 normal life and 1 extra life
        int mines_left=num_mines;
        bool gameover=false;
        bool quit_game=false;
        while (!gameover && !quit_game) {
            printboard(row,col,mine,box_revealed,mines_left,moves,gameover,flag, num_mines);
            input_validation(row,col,mine,box_revealed,flag,lives,moves,gameover,quit_game);
        }
        if (!quit_game) {
            printboard(row,col,mine,box_revealed,mines_left,moves,true,flag,num_mines);
        }
        delete_board(row,mine,box_revealed,flag);
        cout<<"Do you wanna play again?(y/n): "<<endl;
        cin>>play;
    }
    cout<<"Thank you!"<<endl;
    return 0;
}