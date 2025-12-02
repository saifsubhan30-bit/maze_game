#include <iostream>
#include <queue>
#include <vector>
using namespace std;

const int ROW = 5;
const int COL = 5;

int dRow[] = { -1, 1, 0, 0 };
int dCol[] = { 0, 0, -1, 1 };

struct Cell {
    int row, col;
};

bool isValid(int row, int col,
             vector< vector<int> >& maze,
             vector< vector<bool> >& visited) {

    return (row >= 0 && row < ROW &&
            col >= 0 && col < COL &&
            maze[row][col] == 0 &&
            !visited[row][col]);
}

bool bfs(vector< vector<int> >& maze,
         Cell start,
         Cell end,
         vector< vector<Cell> >& parent) {

    vector< vector<bool> > visited(ROW, vector<bool>(COL, false));
    queue<Cell> q;

    q.push(start);
    visited[start.row][start.col] = true;

    while (!q.empty()) {
        Cell current = q.front();
        q.pop();

        if (current.row == end.row && current.col == end.col)
            return true;

        for (int i = 0; i < 4; ++i) {
            int newRow = current.row + dRow[i];
            int newCol = current.col + dCol[i];

            if (isValid(newRow, newCol, maze, visited)) {
                visited[newRow][newCol] = true;

                Cell nextCell;
                nextCell.row = newRow;
                nextCell.col = newCol;
                q.push(nextCell);

                parent[newRow][newCol] = current;
            }
        }
    }

    return false;
}

void printPath(Cell end, vector< vector<Cell> >& parent) {
    vector<Cell> path;
    Cell current = end;

    while (!(current.row == -1 && current.col == -1)) {
        path.push_back(current);
        current = parent[current.row][current.col];
    }

    cout << "Path:\n";
    for (int i = path.size() - 1; i >= 0; --i) {
        cout << "(" << path[i].row << ", " << path[i].col << ")";
        if (i != 0) cout << " -> ";
    }
    cout << endl;
}

int main() {

    vector< vector<int> > maze(ROW, vector<int>(COL));

    int temp[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };

    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            maze[i][j] = temp[i][j];

    Cell start = {0, 0};
    Cell end   = {4, 4};

    vector< vector<Cell> > parent(ROW, vector<Cell>(COL));
    for (int i = 0; i < ROW; ++i)
        for (int j = 0; j < COL; ++j) {
            parent[i][j].row = -1;
            parent[i][j].col = -1;
        }

    if (bfs(maze, start, end, parent))
        printPath(end, parent);
    else
        cout << "No path found!" << endl;
}
