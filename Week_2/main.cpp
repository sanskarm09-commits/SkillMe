#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <random>
#include <string>
#include <vector>

using namespace std;

const int GRID_SIZE = 10;
const int MIN_GOAL_DIST = 3;
const int MAX_LIVES = 3;
const int STATIC_OBSTACLES = 6;

struct Pos {
    int x;
    int y;
    bool operator==(const Pos& other) const {
        return x == other.x && y == other.y;
    }
};

class Player {
private:
    int x;
    int y;
    int moves;
    int lives;

public:
    Player(int startX, int startY, int initialLives = MAX_LIVES)
        : x(startX), y(startY), moves(0), lives(initialLives) {}

    int getX() const { return x; }
    int getY() const { return y; }
    int getMoves() const { return moves; }
    int getLives() const { return lives; }

    bool inBounds(int nx, int ny) const {
        return nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE;
    }

    bool move(int dx, int dy) {
        int nx = x + dx;
        int ny = y + dy;
        if (!inBounds(nx, ny)) {
            return false;
        }
        x = nx;
        y = ny;
        return true;
    }

    void incrementMoves() { moves++; }

    void loseLife() {
        if (lives > 0) {
            lives--;
        }
    }
};

class Obstacle {
private:
    int x;
    int y;
    char symbol;
    bool moving;
    int dx;
    int dy;

public:
    Obstacle(int startX, int startY, char sym = '#', bool isMov = false, int stepX = 0, int stepY = 0)
        : x(startX), y(startY), symbol(sym), moving(isMov), dx(stepX), dy(stepY) {}

    int getX() const { return x; }
    int getY() const { return y; }
    char getSymbol() const { return symbol; }
    bool isMoving() const { return moving; }
    int getDx() const { return dx; }
    int getDy() const { return dy; }

    bool collidesWith(int px, int py) const {
        return x == px && y == py;
    }

    void reverseDirection() {
        dx = -dx;
        dy = -dy;
    }

    void advance() {
        x += dx;
        y += dy;
    }
};

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int manhattan(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

string stepWord(int n) {
    return n == 1 ? "step" : "steps";
}

string moveWord(int n) {
    return n == 1 ? "move" : "moves";
}

bool hasObstacleAt(const vector<Obstacle>& obstacles, int x, int y, bool staticOnly = false) {
    for (const Obstacle& obs : obstacles) {
        if (staticOnly && obs.isMoving()) {
            continue;
        }
        if (obs.collidesWith(x, y)) {
            return true;
        }
    }
    return false;
}

int bfsMinMoves(const Pos& start, const Pos& goal, const vector<Obstacle>& obstacles) {
    vector<vector<int>> dist(GRID_SIZE, vector<int>(GRID_SIZE, -1));
    queue<Pos> q;
    dist[start.y][start.x] = 0;
    q.push(start);

    int dxs[4] = {1, -1, 0, 0};
    int dys[4] = {0, 0, 1, -1};

    while (!q.empty()) {
        Pos cur = q.front();
        q.pop();
        if (cur == goal) {
            return dist[cur.y][cur.x];
        }
        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dxs[i];
            int ny = cur.y + dys[i];
            if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE) {
                continue;
            }
            if (dist[ny][nx] != -1) {
                continue;
            }
            if (hasObstacleAt(obstacles, nx, ny, true)) {
                continue;
            }
            dist[ny][nx] = dist[cur.y][cur.x] + 1;
            q.push({nx, ny});
        }
    }
    return -1;
}

bool isBlockedForPatrol(int nx, int ny, const vector<Pos>& goals,
                        const vector<Obstacle>& obstacles, const Obstacle* self) {
    if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE) {
        return true;
    }
    for (const Pos& g : goals) {
        if (g.x == nx && g.y == ny) {
            return true;
        }
    }
    for (const Obstacle& obs : obstacles) {
        if (&obs != self && obs.collidesWith(nx, ny)) {
            return true;
        }
    }
    return false;
}

void movePatrolObstacle(vector<Obstacle>& obstacles, const Player& player,
                        const vector<Pos>& goals, bool& playerHit) {
    playerHit = false;
    for (Obstacle& obs : obstacles) {
        if (!obs.isMoving()) {
            continue;
        }
        int nx = obs.getX() + obs.getDx();
        int ny = obs.getY() + obs.getDy();
        if (isBlockedForPatrol(nx, ny, goals, obstacles, &obs)) {
            obs.reverseDirection();
            nx = obs.getX() + obs.getDx();
            ny = obs.getY() + obs.getDy();
            if (isBlockedForPatrol(nx, ny, goals, obstacles, &obs)) {
                continue;
            }
        }
        if (nx == player.getX() && ny == player.getY()) {
            obs.reverseDirection();
            playerHit = true;
            continue;
        }
        obs.advance();
    }
}

void spawnObstacles(const Pos& playerStart, const vector<Pos>& goals,
                    vector<Obstacle>& obstacles, mt19937& rng) {
    uniform_int_distribution<int> coordDist(0, GRID_SIZE - 1);
    uniform_int_distribution<int> dirDist(0, 3);
    int dxs[4] = {1, -1, 0, 0};
    int dys[4] = {0, 0, 1, -1};

    for (int attempt = 0; attempt < 200; attempt++) {
        obstacles.clear();
        while (static_cast<int>(obstacles.size()) < STATIC_OBSTACLES) {
            int ox = coordDist(rng);
            int oy = coordDist(rng);
            Pos p{ox, oy};
            if (p == playerStart || p == goals[0] || p == goals[1]) {
                continue;
            }
            if (hasObstacleAt(obstacles, ox, oy, false)) {
                continue;
            }
            obstacles.emplace_back(ox, oy, '#', false, 0, 0);
        }

        if (bfsMinMoves(playerStart, goals[0], obstacles) == -1 ||
            bfsMinMoves(playerStart, goals[1], obstacles) == -1) {
            continue;
        }

        bool placedMoving = false;
        for (int tries = 0; tries < 100 && !placedMoving; tries++) {
            int mx = coordDist(rng);
            int my = coordDist(rng);
            Pos p{mx, my};
            if (p == playerStart || p == goals[0] || p == goals[1]) {
                continue;
            }
            if (hasObstacleAt(obstacles, mx, my, false)) {
                continue;
            }
            int d = dirDist(rng);
            int nx = mx + dxs[d];
            int ny = my + dys[d];
            if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE) {
                continue;
            }
            Pos nextP{nx, ny};
            if (nextP == playerStart || nextP == goals[0] || nextP == goals[1]) {
                continue;
            }
            if (hasObstacleAt(obstacles, nx, ny, false)) {
                continue;
            }
            obstacles.emplace_back(mx, my, 'X', true, dxs[d], dys[d]);
            placedMoving = true;
        }

        if (placedMoving) {
            return;
        }
    }

    obstacles.clear();
}

void draw(const Player& player, const vector<Obstacle>& obstacles, const vector<Pos>& goals) {
    clearScreen();
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            char ch = '.';
            for (const Obstacle& obs : obstacles) {
                if (obs.collidesWith(x, y)) {
                    ch = obs.getSymbol();
                    break;
                }
            }
            for (const Pos& g : goals) {
                if (g.x == x && g.y == y) {
                    ch = 'G';
                    break;
                }
            }
            if (player.getX() == x && player.getY() == y) {
                ch = '@';
            }
            cout << ch << (x + 1 == GRID_SIZE ? '\n' : ' ');
        }
    }

    cout << "Lives: " << player.getLives() << "/" << MAX_LIVES
         << " | Moves: " << player.getMoves() << "\n";

    int d1 = manhattan(player.getX(), player.getY(), goals[0].x, goals[0].y);
    int d2 = manhattan(player.getX(), player.getY(), goals[1].x, goals[1].y);

    cout << "Closer goal: ";
    if (d1 < d2) {
        cout << "Goal 1 (" << goals[0].x << ", " << goals[0].y << ") - "
             << d1 << " " << stepWord(d1) << "\n";
    } else if (d2 < d1) {
        cout << "Goal 2 (" << goals[1].x << ", " << goals[1].y << ") - "
             << d2 << " " << stepWord(d2) << "\n";
    } else {
        cout << "Both equally close - " << d1 << " " << stepWord(d1) << "\n";
    }
    cout << "Legend: @ Player  G Goal  # Obstacle  X Moving obstacle\n";
}

int main() {
    auto seed = static_cast<unsigned int>(
        random_device{}() ^ chrono::steady_clock::now().time_since_epoch().count()
    );
    mt19937 rng(seed);
    uniform_int_distribution<int> coordDist(0, GRID_SIZE - 1);

    Pos goal1{8, 8};
    Pos playerStart{0, 0};
    do {
        playerStart.x = coordDist(rng);
        playerStart.y = coordDist(rng);
    } while (manhattan(playerStart.x, playerStart.y, goal1.x, goal1.y) < MIN_GOAL_DIST);

    Pos goal2{0, 0};
    do {
        goal2.x = coordDist(rng);
        goal2.y = coordDist(rng);
    } while (goal2 == goal1 || manhattan(playerStart.x, playerStart.y, goal2.x, goal2.y) < MIN_GOAL_DIST);

    vector<Pos> goals = {goal1, goal2};
    vector<Obstacle> obstacles;
    spawnObstacles(playerStart, goals, obstacles, rng);

    int minG1 = bfsMinMoves(playerStart, goals[0], obstacles);
    int minG2 = bfsMinMoves(playerStart, goals[1], obstacles);
    int minPossible = min(minG1, minG2);

    Player player(playerStart.x, playerStart.y, MAX_LIVES);
    string statusMessage;

    while (true) {
        draw(player, obstacles, goals);
        if (!statusMessage.empty()) {
            cout << statusMessage << "\n";
        }
        cout << "Move (w/a/s/d, q to quit): " << flush;

        string input;
        if (!getline(cin, input)) {
            break;
        }
        if (input.size() != 1) {
            statusMessage = "Enter a single key!";
            continue;
        }

        char key = static_cast<char>(tolower(static_cast<unsigned char>(input[0])));
        if (key == 'q') {
            cout << "Quit game.\n";
            break;
        }

        int dx = 0;
        int dy = 0;
        if (key == 'w') {
            dy = -1;
        } else if (key == 's') {
            dy = 1;
        } else if (key == 'a') {
            dx = -1;
        } else if (key == 'd') {
            dx = 1;
        } else {
            statusMessage = "Invalid key. Use w/a/s/d or q.";
            continue;
        }

        int nx = player.getX() + dx;
        int ny = player.getY() + dy;

        if (!player.inBounds(nx, ny)) {
            statusMessage = "Blocked! You cannot move off the grid.";
            continue;
        }

        bool hitObstacle = false;
        bool hitMoving = false;
        for (const Obstacle& obs : obstacles) {
            if (obs.collidesWith(nx, ny)) {
                hitObstacle = true;
                hitMoving = obs.isMoving();
                break;
            }
        }

        if (hitObstacle) {
            player.loseLife();
            if (player.getLives() <= 0) {
                draw(player, obstacles, goals);
                cout << "Game Over! You ran out of lives.\n";
                cout << "Total moves completed: " << player.getMoves() << "\n";
                break;
            }
            if (hitMoving) {
                statusMessage = "Blocked by moving obstacle (X)! Lost 1 life. Lives left: "
                                + to_string(player.getLives()) + ".";
            } else {
                statusMessage = "Blocked by obstacle (#)! Lost 1 life. Lives left: "
                                + to_string(player.getLives()) + ".";
            }
            continue;
        }

        player.move(dx, dy);
        player.incrementMoves();

        int reachedGoal = 0;
        if (player.getX() == goals[0].x && player.getY() == goals[0].y) {
            reachedGoal = 1;
        } else if (player.getX() == goals[1].x && player.getY() == goals[1].y) {
            reachedGoal = 2;
        }

        if (reachedGoal != 0) {
            draw(player, obstacles, goals);
            cout << "Congrats! You reached Goal " << reachedGoal
                 << " in " << player.getMoves() << " " << moveWord(player.getMoves()) << "!\n";
            cout << "Lives remaining: " << player.getLives() << "/" << MAX_LIVES << "\n";
            cout << "Minimum possible moves (around #): " << minPossible << "\n";
            if (player.getMoves() == minPossible) {
                cout << "Perfect path!\n";
            }
            break;
        }

        bool playerHit = false;
        movePatrolObstacle(obstacles, player, goals, playerHit);
        if (playerHit) {
            player.loseLife();
            if (player.getLives() <= 0) {
                draw(player, obstacles, goals);
                cout << "Game Over! Hit by the moving obstacle (X).\n";
                cout << "Total moves completed: " << player.getMoves() << "\n";
                break;
            }
            statusMessage = "Moving obstacle (X) hit you! Lost 1 life. Lives left: "
                            + to_string(player.getLives()) + ".";
        } else {
            statusMessage.clear();
        }
    }

    return 0;
}