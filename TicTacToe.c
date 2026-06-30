#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

void drawBoard(char spaces[]);
bool checkWinner(char spaces[], char player, char computer);
bool checkTie(char spaces[]);
void playerMove(char spaces[], char player);
void computerMove(char spaces[], char computer);

int main() {
    char spaces[9] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    char player = 'X';
    char computer = 'O';
    bool running = true;

    drawBoard(spaces);

    while (running) {
        playerMove(spaces, player);

        if (checkWinner(spaces, player, computer)) {
            cout << "Vous avez gagné !" << endl;
            running = false;
            break;
        }
        if (checkTie(spaces)) {
            cout << "C'est une égalité !" << endl;
            running = false;
            break;
        }
        computerMove(spaces, computer);
        drawBoard(spaces);
        if (checkWinner(spaces, player, computer)) {
            cout << "Vous avez perdu !" << endl;
            running = false;
            break;
        }
        if (checkTie(spaces)) {
            cout << "C'est une égalité !" << endl;
            running = false;
            break;
        }
    }

    cout << "Merci d'avoir joué !" << endl;
    return 0;
}

void drawBoard(char spaces[]) {
    cout << " " << spaces[0] << " | " << spaces[1] << " | " << spaces[2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << spaces[3] << " | " << spaces[4] << " | " << spaces[5] << endl;
    cout << "---|---|---" << endl;
    cout << " " << spaces[6] << " | " << spaces[7] << " | " << spaces[8] << endl;
}

void playerMove(char spaces[], char player) {
    int number;
    do {
        cout << "Entrez un numéro entre 1 et 9 : ";
        cin >> number;
        number--; // Ajuste pour l'indexation à partir de 0
    } while (number < 0 || number > 8 || spaces[number] != ' ');

    spaces[number] = player;
}

void computerMove(char spaces[], char computer) {
    srand(time(0));
    int number;
    do {
        number = rand() % 9;
    } while (spaces[number] != ' ');

    spaces[number] = computer;
}

bool checkWinner(char spaces[], char player, char computer) {
    // Vérifie les lignes, colonnes et diagonales
    for (int i = 0; i < 3; i++) {
        if ((spaces[i * 3] == spaces[i * 3 + 1] && spaces[i * 3] == spaces[i * 3 + 2] && spaces[i * 3] != ' ') ||
            (spaces[i] == spaces[i + 3] && spaces[i] == spaces[i + 6] && spaces[i] != ' ')) {
            return true;
        }
    }
    if ((spaces[0] == spaces[4] && spaces[0] == spaces[8] && spaces[0] != ' ') ||
        (spaces[2] == spaces[4] && spaces[2] == spaces[6] && spaces[2] != ' ')) {
        return true;
    }
    return false;
}

bool checkTie(char spaces[]) {
    for (int i = 0; i < 9; i++) {
        if (spaces[i] == ' ') {
            return false;
        }
    }
    return true;
}
