#include <bits/stdc++.h>
using namespace std;

typedef vector<string> Grid;

// Directions
vector<pair<char, pair<int,int> > > moves = {
    {'w', {-1, 0}},
    {'s', {1, 0}},
    {'a', {0, -1}},
    {'d', {0, 1}}
};

// Find player
pair<int,int> findPlayer(const Grid &grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == '@' || grid[i][j] == '+') {
                return make_pair(i, j);
            }
        }
    }
    return make_pair(-1, -1);
}

// Check win
bool isWin(const Grid &grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == '$') return false;
        }
    }
    return true;
}

// Serialize grid
string serialize(const Grid &grid) {
    string s = "";
    for (int i = 0; i < grid.size(); i++) {
        s += grid[i];
    }
    return s;
}

// Move logic
bool makeMove(Grid &grid, char dir) {
    int dx, dy;
    for (int i = 0; i < moves.size(); i++) {
        if (moves[i].first == dir) {
            dx = moves[i].second.first;
            dy = moves[i].second.second;
        }
    }

    pair<int,int> p = findPlayer(grid);
    int x = p.first;
    int y = p.second;

    int nx = x + dx;
    int ny = y + dy;

    char target = grid[nx][ny];

    // If wall
    if (target == '#') return false;

    // If box
    if (target == '$' || target == '*') {
        int bx = nx + dx;
        int by = ny + dy;

        char beyond = grid[bx][by];

        if (beyond == '#' || beyond == '$' || beyond == '*')
            return false;

        // Move box
        if (beyond == '.')
            grid[bx][by] = '*';
        else
            grid[bx][by] = '$';

        if (target == '*')
            grid[nx][ny] = '+';
        else
            grid[nx][ny] = '@';
    }
    else {
        if (target == '.')
            grid[nx][ny] = '+';
        else
            grid[nx][ny] = '@';
    }

    // Fix old position
    if (grid[x][y] == '+')
        grid[x][y] = '.';
    else
        grid[x][y] = ' ';

    return true;
}

// BFS Solver
string bfsSolver(Grid start) {
    queue<pair<Grid, string> > q;
    unordered_set<string> visited;

    q.push(make_pair(start, ""));
    visited.insert(serialize(start));

    while (!q.empty()) {
        Grid grid = q.front().first;
        string path = q.front().second;
        q.pop();

        if (isWin(grid)) return path;

        for (int i = 0; i < moves.size(); i++) {
            char d = moves[i].first;

            Grid newGrid = grid;

            if (!makeMove(newGrid, d)) continue;

            string key = serialize(newGrid);

            if (visited.find(key) == visited.end()) {
                visited.insert(key);
                q.push(make_pair(newGrid, path + (char)toupper(d)));
            }
        }
    }

    return "No solution";
}

// Display
void display(const Grid &grid) {
    for (int i = 0; i < grid.size(); i++) {
        cout << grid[i] << endl;
    }
}

// Load level
Grid loadLevel(string level) {
    int pos = level.find(':');
    int width = stoi(level.substr(0, pos));
    string data = level.substr(pos + 1);

    Grid grid;
    for (int i = 0; i < data.size(); i += width) {
        grid.push_back(data.substr(i, width));
    }
    return grid;
}

int main() {
    string level = "6:######"
               "#@ $.#"
               "######";

    Grid originalGrid = loadLevel(level);
    Grid grid = originalGrid;

    // Manual play
    while (true) {
        system("cls");
        display(grid);

        if (isWin(grid)) {
            cout << "Level Clear!" << endl;
            break;
        }

        cout << "Move (WASD): ";
        char c;
        cin >> c;
        c = tolower(c);

        bool valid = false;
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].first == c) valid = true;
        }
        if (valid){
            makeMove(grid, c);
        } 
    }

    // Solver
    cout << "\nSolving...\n";
    string solution = bfsSolver(originalGrid);
    cout << "Solution: " << solution << endl;

    return 0;
}