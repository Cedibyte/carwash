#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <string.h>
#include <sstream>

using namespace std;

const int WIDTH = 40;
const int HEIGHT = 20;
const int NUM_W = 2;
const int NUM_X = 8;

// ----------------------------
// PROPER CLEAR SCREEN FUNCTION
// ----------------------------
void clearScreen() {
    COORD pos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// ------------------------------------
// PRINT ANY TEXT AT ANY (x,y)
// ------------------------------------
void printAt(int x, int y, const string &text) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    cout << text;
}

// ------------------------------------
// SIMPLE LINKED LIST QUEUE
// ------------------------------------
struct Car { int id; };

struct Node {
    Car car;
    Node* next;
};

class Queue {
private:
    Node* front;
    Node* rear;
public:
    Queue() : front(NULL), rear(NULL) {}

    bool isEmpty() { return front == NULL; }

    void enqueue(Car c) {
        Node* n = new Node{c, NULL};
        if (rear) rear->next = n;
        rear = n;
        if (!front) front = n;
    }

    void dequeue() {
        if (isEmpty()) return;
        Node* temp = front;
        front = front->next;
        if (!front) rear = NULL;
        delete temp;
    }

    int size() {
        int count = 0;
        Node* t = front;
        while (t) { count++; t = t->next; }
        return count;
    }
};

// ------------------------------------
struct Obj {
    int x;
    float y;
    char type;   // 'W' or 'X'
    float speed;
};

int main() {
    srand(time(0));

    // Hide cursor
    CONSOLE_CURSOR_INFO ci;
    ci.bVisible = FALSE;
    ci.dwSize = 1;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);

    // Player & Queue
    int px = WIDTH / 2;
    int py = HEIGHT - 1;

    Queue q;
    int nextID = 1;
    for (int i = 0; i < 10; i++) q.enqueue({ nextID++ });

    // Spawn falling objects
    vector<Obj> objs;
    for (int i = 0; i < NUM_W; i++)
        objs.push_back({ rand()%WIDTH, 0.0f, 'W', 0.1f + (rand()%5)*0.05f });

    for (int i = 0; i < NUM_X; i++)
        objs.push_back({ rand()%WIDTH, 0.0f, 'X', 0.1f + (rand()%5)*0.05f });

    Sleep(50);

    string floatingMsg = "";
    int msgTimer = 0;
    int msgX = 0, msgY = 0;

    while (true) {

        // Input
        if (_kbhit()) {
            char c = _getch();
            if (c == 'a' || c == 'A') px = max(0, px - 1);
            if (c == 'd' || c == 'D') px = min(WIDTH - 1, px + 1);
            if (c == 'q' || c == 'Q') break;
        }

        // Move falling objects
        for (auto &o : objs) {
            o.y += o.speed;
            if ((int)o.y >= HEIGHT) {
                o.y = 0;
                o.x = rand() % WIDTH;
            }
        }

        // Collision
        for (auto &o : objs) {
            if ((int)o.y == py && o.x == px) {

                if (o.type == 'W' && !q.isEmpty()) {
                    q.dequeue();
                    floatingMsg = "CAR WASHED!";
                    msgTimer = 20;
                    msgX = px - 5;
                    msgY = py - 1;
                }
                else if (o.type == 'X') {
                    q.enqueue({nextID++});
                }

                o.y = 0;
                o.x = rand() % WIDTH;
            }
        }

        // ------------------------
        // NO-FLICKER SCREEN REFRESH
        // ------------------------
        clearScreen();

        stringstream ss;
        ss << "Cars: " << q.size();
        string countText = ss.str();
        printAt(0, 0, countText);

        // Draw game world
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {

                bool drawn = false;

                // Draw falling objects
                for (auto &o : objs) {
                    if ((int)o.y == y && o.x == x) {
                        cout << o.type;
                        drawn = true;
                        break;
                    }
                }

                // Draw floating message
                if (msgTimer > 0) {
                    if (y == msgY && x >= msgX && x < msgX + floatingMsg.size())
                        cout << floatingMsg[x - msgX], drawn = true;
                }

                // Draw player
                if (y == py && x == px) {
                    cout << "A";
                    drawn = true;
                }

                if (!drawn) cout << ".";
            }
            cout << "\n";
        }

        if (q.size() == 0) {
            clearScreen(); // Clear the game world
            string winMsg = "YOU WIN! All cars washed! 🎉";

            // Center the win message
            int centerX = (WIDTH - winMsg.size()) / 2;
            int centerY = HEIGHT / 2;

            printAt(centerX, centerY, winMsg);

            Sleep(1000); // Pause so player can see the message

        }

        if (msgTimer > 0) msgTimer--;
        Sleep(1);

    }


    return 0;
}
