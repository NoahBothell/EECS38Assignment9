/*
Noah Bothell
KUID: 3179068
Created: 9/1/2025

takes in file name and passes it off in a lcean textforma to the solve function
once it recieves back from the solve function it will print all of the puzzles in the returned list
it will also print "no solutions" if no puzzles are returned
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;


void printGrid(int* matr){
    for(int x = 0; x < 9; x++){
        for(int y = 0; y < 9; y++){
            cout << matr[x*9+y] << " ";
        }
        cout << endl;
    }
    return;
}


//makes a copy of the grid for the purposes of version control in the recursive algorithm
int* copygrid(int *grid, int *newgrid){
    for(int i = 0; i < 9; i++){
        for(int k = 0; k < 9; k++){
            *(newgrid + i*9 + k) = *(grid + i*9 + k);
        }
    }
    return newgrid;
}

void validList(int x, int y, int* grid, int* valid){
    int topleftx = (int)(x/3)*3, toplefty = (int)(y/3)*3, i;//finds the location of the top left corner of its 3x3 grid
    int row[9]; //for holding the values of the row
    int column[9]; //for holding the values of the column
    int smallgrid[9]; //for holding the values in the3x3 grid
    for(i = 0; i < 9; i++){
        *(valid+i) = i+1;
    }
    for(i = 0; i < 9; i++){
        row[i] = grid[y*9+i];
        column[i] = grid[i*9+x];
    }

    for(i = 0; i < 3; i++){
        smallgrid[i*3] = grid[(toplefty+i)*9+topleftx];
        smallgrid[i*3+1] = grid[(toplefty+i)*9+1+topleftx];
        smallgrid[i*3+2] = grid[(toplefty+i)*9+2+topleftx];
    }
    int r, c, g;
    for(i = 0; i < 9; i++){
        r = *(row+i);
        c = *(column+i);
        g = *(smallgrid+i);
        if(r > 0){
            *(valid+r-1) = 0;
        }
        if(c > 0){
            *(valid+c-1) = 0;
        }
        if(g > 0){
            *(valid+g-1) = 0;
        }
    }
    return;
}

void solutionsRecurse(int* grid, int x, int y){
    int* passdown = new int[9*9];
    int newx, newy, dummy;

    //generate the next x and y positions
    newx = x+1;
    newy = y;
    if(newx == 9){
        newx = 0;
        newy = y+1;
    }


    copygrid(grid, passdown);
    //base case
    if(y == 9){
        cout << "solution: " << endl;
        printGrid(grid);
    }
    //if the current locale is zero we iterate through it's valid solutions
    else if(grid[y*9+x] == 0){
        int* possibleSolutions = new int[9];
        validList(x, y, grid, possibleSolutions);//generate solutions
        cout << endl;
        for(int k = 0; k < 9; k++){//iterate through solutions
            if(*(possibleSolutions+k) != 0){
                passdown[y*9+x] = *(possibleSolutions+k);//put the valid value into the temporary grid that we pass down
                solutionsRecurse(passdown, newx, newy);//pass down
            }
        }
        delete possibleSolutions;
    }
    else{
        solutionsRecurse(passdown, (x+1)%9, y + (int)((x+1)/9));
    }
    delete passdown;
    return;
}

void solutions(int* grid){
    solutionsRecurse(grid, 0, 0);
    return;
}

int testing(){
    int* sudoku = new int[9*9]{0, 7, 0, 0, 2, 0, 0, 4, 6, 0, 6, 0, 0, 0, 0, 8, 9, 0, 2, 0, 0, 8, 0, 0, 7, 1, 5, 0, 8, 4, 0, 9, 7, 0, 0, 0, 7, 1, 0, 0, 0, 0, 0, 5, 9, 0, 0, 0, 1, 3, 0, 4, 8, 0, 6, 9, 7, 0, 0, 2, 0, 0, 8, 0, 5, 8, 0, 0, 0, 0, 6, 0, 4, 3, 0, 0, 8, 0, 0, 7, 0};
    int* goodSudoku = new int[9*9]{3,9,1,2,8,6,5,7,4,4,8,7,3,5,9,1,2,6,6,5,2,7,1,4,8,3,9,8,7,5,4,3,1,6,9,2,2,1,3,9,6,7,4,8,5,9,6,4,5,2,8,7,1,3,1,4,9,6,7,3,2,5,8,5,3,8,1,4,2,9,6,7,7,2,6,8,9,5,3,4,1};
    int* copysudoku = new int[9*9];
    int* valid = new int[9];
}

int main(){
    /*
    string filename, temp;
    int* sudoku = new int[9*9], column, i, k, size = 9;
    cout << "Please iput the name of your file: ";
    cin >> filename;
    ifstream file;
    file.open(filename, ios::in);
    while (!(file.is_open())){
       cout << "File cannot be opened, ending program";
       return 1;
    }



    //this takes in the sudoku puzzle
    for(i = 0; i < size; i++){
        getline(file, temp);
        column = 0;
        for(k = 0; k < size; k++){
            if (temp[k] == ' ' || temp[k] == '\n'){
                column++;
            }
            else if (temp[k] == '_'){
                *(sudoku + i*9 + column) = 0;
            }
            else{
                *(sudoku + i*9 + column) = *(sudoku + i*9 + column) * 10 + (temp[k] - '0');//lil trick I learned in highschool for making sure integers in ascii will be the correct integers when you want them to be
            }
        }
    }
    */
    testing();
    return 0;
}

