#include "BoardGame_Framework.h"
#include "Four_In_A_Row_XO.h"
#include "Infinity_XO.h"
#include "Memory_XO.h"
#include "Misere_XO.h"
#include "Numerical_XO.h"
#include "XO_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_xo() {
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_xo() {
    auto ui = std::make_shared<MisereXOConsoleUI>();
    auto board = std::make_shared<MisereXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n====================================\n"
                  << "       FCAI Board Games Menu\n"
                  << "====================================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Numerical Tic-Tac-Toe (3x3)\n"
                  << "3. Memory Tic-Tac-Toe (3x3)\n"
                  << "4. Infinity Tic-Tac-Toe (3x3)\n"
                  << "5. Misere Tic-Tac-Toe (3x3)\n"
                  << "6. Four-in-a-row (6x7)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_numerical_xo();
            break;
        case 3:
            play_memory_xo();
            break;
        case 4:
            play_infinity_xo();
            break;
        case 5:
            play_misere_xo();
            break;
        case 6:
            play_four_in_a_row();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}