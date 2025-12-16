#include <iostream>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>
using namespace std;

struct Node {
    int x;
    int y;
    Node* next;

    Node(int x_P, int y_P) : x(x_P), y(y_P), next(nullptr) {}
};

class Zmaya {
private:
    Node* head;
    int n_X, n_Y;
    int eat_banan_x, eat_banan_y;
    bool banana_est;

public:
    Zmaya() : head(nullptr), n_X(1), n_Y(0), banana_est(false) {
       
        head = new Node(5, 5); 
        banana_est = false;
    }

    void create_banana() {// Генерируем банан
        
        eat_banan_x = rand() % 13 + 1;
        eat_banan_y = rand() % 8 + 1;

        
        while (is_on_snake(eat_banan_x, eat_banan_y)) {//змея на банане
            eat_banan_x = rand() % 13 + 1;
            eat_banan_y = rand() % 8 + 1;
        }

        banana_est = true;
    }

    bool is_on_snake(int x, int y) {//если змея ушла в себя
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->x == x && current->y == y) {
                return true;
            }
        }
        return false;
    }

    void go() {
        int newX = head->x + n_X;
        int newY = head->y + n_Y;
        if (newX <= 0 || newX >= 14 || newY <= 0 || newY >= 9) {
            the_end();
            return;
        }

        if (is_on_snake(newX, newY)) {
            the_end();
            return;
        }

        Node* newHead = new Node(newX, newY);
        newHead->next = head;
        head = newHead;

        // Проверка съедания банана
        if (banana_est && head->x == eat_banan_x && head->y == eat_banan_y) {
            // Банан съеден - не удаляем хвост
            banana_est = false;
            create_banana();
        }
        else {
            // Банан не съеден - удаляем хвост
            if (head->next != nullptr) {
                Node* current = head;
                while (current->next->next != nullptr) {
                    current = current->next;
                }
                delete current->next;
                current->next = nullptr;
            }
        }
    }

    void razvorot(int dx, int dy) {// Не позволяем развернуться на 180 градусов
        
        if (n_X != -dx || n_Y != -dy) {
            n_X = dx;
            n_Y = dy;
        }
    }

    void the_end() {
        cout << "конец" << endl;
        exit(0);
    }


    void clear(char map[10][15])
    {
 for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 15; j++) {
                if (i == 0 || i == 9 || j == 0 || j == 14) {
                    map[i][j] = '#';
                }
                else {
                    map[i][j] = ' ';
                }
            }
        }
    }
    void draw_on_map(char map[10][15]) {
       
        clear(map);

        for (Node* current = head; current != nullptr; current = current->next) {
            if (current == head)
            {
                map[current->y][current->x] = '@'; 
            }
            else {
                map[current->y][current->x] = '8'; 
            }
        }
        if (banana_est) {
            map[eat_banan_y][eat_banan_x] = '~';
        }
    }
};

char map[10][15];
Zmaya zmeya;

void Fon_Zmaya() {
    
    system("cls");

    zmeya.go();
    zmeya.draw_on_map(map);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 15; j++) {
            cout << map[i][j];
        }
        cout << endl;
    }

  
  
}

int main() {
    setlocale(LC_ALL, "russian");
    srand(time(NULL));
 
    zmeya.clear(map);

    zmeya.create_banana();

    bool game = true;
    while (game) {
        if (_kbhit()) {
            int key = _getch();
            switch (key) {
            case 'w': case 'W':
                zmeya.razvorot(0, -1);
                break;
            case 's': case 'S':
                zmeya.razvorot(0, 1);
                break;
            case 'a': case 'A':
                zmeya.razvorot(-1, 0);
                break;
            case 'd': case 'D':
                zmeya.razvorot(1, 0);
                break;
            }
        }
        Fon_Zmaya();
        Sleep(300);
    }
    return 0;
}