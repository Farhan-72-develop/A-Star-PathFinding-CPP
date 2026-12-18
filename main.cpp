// A* Algorithm Implementation in C++

// The required libraries are included below.

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;

const int row = 10; // Number of rows in the grid
const int col = 10; // Number of columns in the grid
const int inf =10000000; // initial steps required to reach next square

struct Node  
{
    int r,c;
    int g,f;
};
struct compare
{
    bool operator()(Node a, Node b)
    {
        return a.f > b.f ;
    }
};
int heuristic(int r, int c, int dr, int dc)// here dc = destination column and dr = destination row
{
    return abs(r - dr) + abs(c - dc);
}
bool isValid(int r, int c, vector<vector<char>>& grid)
{
    return r >= 0 && r < row &&
           c >= 0 && c < col &&
           grid[r][c] != '#';
} 
void AStar(vector<vector<char>>& grid, int sr, int sc, int dr, int dc)
{
    
    vector<vector<int>> gCost(
        row, vector<int>(col,inf)
    );
    gCost[sr][sc]=0;
    
    vector<vector<pair<int, int>>> parent(
        row, vector<pair<int, int>>(
            col,{-1,-1}
        )
    );
    priority_queue<Node, vector<Node>, compare> openlist;
    openlist.push(
        {
            sr, sc, 0, heuristic(sr, sc, dr, dc)
        }
    );
    int dx[] = {-1,1,0,0};
    int dy[] = {0,0,-1,1};

    bool found = false;

    while (!openlist.empty())
    {
        Node current = openlist.top();
        openlist.pop();
        int r = current.r;
        int c = current.c;
        
        if (!isValid(sr, sc, grid) || !isValid(dr, dc, grid))
        {
            cout << "Invalid start or destination!" << endl;
            return;
        }
        //ignore outdated entries 
        if(current.g != gCost[r][c])
            continue;

        //check destination
        if(r == dr && c==dc)
        {
            found = true;
            break;
        }
        //explore nwighbouring cells
        for(int i = 0;i<4;i++)
        {
            int nr = r+dx[i];
            int nc = c+dy[i];

            if(isValid(nr,nc,grid))
            {
                int newG = gCost[r][c] + 1;

                if(newG < gCost[nr][nc])
                {
                    gCost[nr][nc] = newG;

                    int h = heuristic(nr,nc,dr,dc);
                    int f = newG + h;
                    parent[nr][nc] = {r,c};

                    openlist.push({
                        nr,nc,newG,f
                    });
                }
            }
        }
    } 
    //check wether path exists
    if(!found){
        cout<<"No path found"<<endl;
        return;
    }  
    //Reconstruct the shortest path
    int r = dr;
    int c = dc;

    while(r != sr || c != sc)
    {
        grid[r][c] = '*';
        auto p = parent[r][c];
        r = p.first;
        c = p.second;
    }
    grid[sr][sc] = 'S';
    grid[dr][dc] = 'D';

    //Display final path 
    cout<<"\n Shortest path found : \n\n";

    for(int i = 0;i < row; i++)
    {
        for(int j = 0;j < col; j++)
        {
            cout<< grid[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<"\npath cost : "<<gCost[dr][dc]<<endl;
}
int main()
{
    //Define the grid
    vector<vector<char>> grid={
        {'S','.','.','#','.','.','.','.','.','.'},
        {'.','#','.','#','.','.','.','.','.','.'},
        {'.','.','.','#','.','.','.','#','#','.'},
        {'.','.','.','.','.','#','.','.','.','.'},
        {'#','#','.','#','.','#','.','.','.','.'},
        {'.','.','.','#','#','#','.','.','.','.'},
        {'.','.','.','.','.','.','.','.','.','.'},
        {'.','#','#','#','#','.','#','#','#','#'},
        {'.','.','.','.','.','.','#','.','.','.'},
        {'.','.','.','.','.','.','.','.','.','D'}
    };
    int startrow=0;
    int startcol=0;

    int destrow=9;
    int destcol=9;

    AStar(grid, startrow, startcol, destrow, destcol);
    return 0;
}