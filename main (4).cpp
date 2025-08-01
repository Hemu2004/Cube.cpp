#include <bits/stdc++.h>
using namespace std;

// ===================== Cube Representation =====================
class RubiksCube {
public:
    static const int U = 0, R = 1, F = 2, D = 3, L = 4, B = 5;
    char faces[6][9];

    RubiksCube() {
        char colors[6] = {'w', 'r', 'g', 'y', 'o', 'b'};
        for (int f = 0; f < 6; f++) fill(begin(faces[f]), end(faces[f]), colors[f]);
    }

    void applyMove(const string& move) {
        if (move == "U") rotateU(); else if (move == "U'") { rotateU(); rotateU(); rotateU(); }
        else if (move == "U2") { rotateU(); rotateU(); }
        else if (move == "R") rotateR(); else if (move == "R'") { rotateR(); rotateR(); rotateR(); }
        else if (move == "R2") { rotateR(); rotateR(); }
        else if (move == "F") rotateF(); else if (move == "F'") { rotateF(); rotateF(); rotateF(); }
        else if (move == "F2") { rotateF(); rotateF(); }
    }

    void rotateFaceClockwise(int f) {
        char t[9]; copy(begin(faces[f]), end(faces[f]), t);
        faces[f][0] = t[6]; faces[f][1] = t[3]; faces[f][2] = t[0];
        faces[f][3] = t[7]; faces[f][4] = t[4]; faces[f][5] = t[1];
        faces[f][6] = t[8]; faces[f][7] = t[5]; faces[f][8] = t[2];
    }
    void rotateU() {
        rotateFaceClockwise(U);
        char t[3] = {faces[F][0], faces[F][1], faces[F][2]};
        for (int i=0;i<3;i++) { faces[F][i]=faces[L][i]; faces[L][i]=faces[B][i]; faces[B][i]=faces[R][i]; faces[R][i]=t[i]; }
    }
    void rotateR() {
        rotateFaceClockwise(R);
        char t[3] = {faces[U][2],faces[U][5],faces[U][8]};
        faces[U][2]=faces[F][2]; faces[U][5]=faces[F][5]; faces[U][8]=faces[F][8];
        faces[F][2]=faces[D][2]; faces[F][5]=faces[D][5]; faces[F][8]=faces[D][8];
        faces[D][2]=faces[B][6]; faces[D][5]=faces[B][3]; faces[D][8]=faces[B][0];
        faces[B][6]=t[0]; faces[B][3]=t[1]; faces[B][0]=t[2];
    }
    void rotateF() {
        rotateFaceClockwise(F);
        char t[3]={faces[U][6],faces[U][7],faces[U][8]};
        faces[U][6]=faces[L][8];faces[U][7]=faces[L][5];faces[U][8]=faces[L][2];
        faces[L][8]=faces[D][2];faces[L][5]=faces[D][1];faces[L][2]=faces[D][0];
        faces[D][0]=faces[R][6];faces[D][1]=faces[R][3];faces[D][2]=faces[R][0];
        faces[R][0]=t[2];faces[R][3]=t[1];faces[R][6]=t[0];
    }

    string serialize() const {
        string s;
        for (int f=0;f<6;f++) for (int i=0;i<9;i++) s.push_back(faces[f][i]);
        return s;
    }
};

// ===================== Coordinate Representation =====================
struct Coord { int face, row, col; };
map<char, Coord> solvedPositions = {
    {'w',{0,1,1}}, {'r',{1,1,1}}, {'g',{2,1,1}},
    {'y',{3,1,1}}, {'o',{4,1,1}}, {'b',{5,1,1}}
};

// Locate a square's coordinates
Coord locateSquare(const RubiksCube& cube, char color) {
    for (int f=0;f<6;f++)
        for (int i=0;i<9;i++)
            if (cube.faces[f][i] == color)
                return {f,i/3,i%3};
    return {-1,-1,-1};
}

// Compute distance
int computeDistance(const Coord& cur, const Coord& goal) {
    return abs(cur.face-goal.face) + abs(cur.row-goal.row) + abs(cur.col-goal.col);
}

// Heuristic: sum distances of stickers to solved position
int heuristic(const RubiksCube& cube) {
    int dist=0;
    for (auto &p: solvedPositions) {
        Coord cur = locateSquare(cube,p.first);
        dist += computeDistance(cur,p.second);
    }
    return dist;
}

// ===================== A* Solver =====================
struct State {
    RubiksCube cube;
    vector<string> moves;
    int cost, heuristic;
    bool operator>(const State& o) const { return cost+heuristic > o.cost+o.heuristic; }
};

vector<string> allMoves = {"U","U'","U2","R","R'","R2","F","F'","F2"};

vector<string> solveCube(RubiksCube start) {
    priority_queue<State, vector<State>, greater<State>> pq;
    unordered_set<string> visited;

    pq.push({start,{},0,heuristic(start)});

    while(!pq.empty()) {
        State s=pq.top(); pq.pop();
        if (s.heuristic==0) return s.moves; // Solved

        string key = s.cube.serialize();
        if (visited.count(key)) continue;
        visited.insert(key);

        for (string move : allMoves) {
            RubiksCube next = s.cube;
            next.applyMove(move);

            vector<string> newMoves = s.moves;
            newMoves.push_back(move);

            pq.push({next, newMoves, s.cost+1, heuristic(next)});
        }
    }
    return {};
}

// ===================== MAIN =====================
int main() {
    RubiksCube cube;

    cout << "=== Rubik's Cube Solver (A* Search) ===\n";
    cout << "Enter scramble moves separated by spaces (e.g., U R F U'):\n";
    cout << "Allowed moves: U, U', U2, R, R', R2, F, F', F2\n> ";

    string line;
    getline(cin, line);
    stringstream ss(line);
    vector<string> scramble;
    string move;

    while (ss >> move) {
        scramble.push_back(move);
        cube.applyMove(move);
    }

    cout << "\nScrambled Cube Applied! Starting Solver...\n";

    auto start = chrono::high_resolution_clock::now();
    vector<string> solution = solveCube(cube);
    auto end = chrono::high_resolution_clock::now();

    cout << "\nSolution Moves: ";
    for (auto &m : solution) cout << m << " ";
    cout << "\nNumber of Moves: " << solution.size();
    cout << "\nTime Taken: " << chrono::duration<double, milli>(end-start).count() << " ms\n";

    return 0;
}
