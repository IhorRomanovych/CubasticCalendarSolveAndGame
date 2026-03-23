#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <chrono>

#include "solvers/Puzzle.h"
#include "solvers/SolverManager.h"

using namespace std;

const vector<string> BOARD_SHAPE = {
    "OOOOOO#", // 0: Jan - Jun
    "OOOOOO#", // 1: Jul - Dec
    "OOOOOOO", // 2: 1 - 7
    "OOOOOOO", // 3: 8 - 14
    "OOOOOOO", // 4: 15 - 21
    "OOOOOOO", // 5: 22 - 28
    "OOO####"  // 6: 29 - 31
};

const vector<Figure> FIGURE_DEFINITIONS = {
    {1, {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}}},
    {2, {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 3}}},
    {3, {{0, 0}, {1, 0}, {1, 1}, {1, 2}, {2, 2}}},
    {4, {{0, 0}, {0, 1}, {1, 1}, {1, 2}, {1, 3}}},
    {5, {{0, 0}, {0, 1}, {1, 1}, {0, 2}, {0, 3}}},
    {6, {{0, 0}, {1, 0}, {0, 1}, {0, 2}, {1, 2}}},
    {7, {{0, 0}, {0, 1}, {1, 1}, {0, 2}, {1, 2}}},
    {8, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}, {2, 1}}}};

class TimeKeeper
{
public:
    static daymon_t getCurrentDayMonth()
    {
        time_t t = time(nullptr);
        struct tm datetime = *localtime(&t);
        return make_pair(datetime.tm_mday, datetime.tm_mon + 1);
    }
};

int main(int argc, char *argv[])
{
    daymon_t testDate = {21, 3};

    if (argc > 1 && argc >= 3)
    {
        testDate.first = stoi(argv[1]);
        testDate.second = stoi(argv[2]);
    }
    else
    {
        testDate = TimeKeeper::getCurrentDayMonth();
    }

    cout << "\n=== CALENDAR PUZZLE SOLVER ===" << endl;
    cout << "Дата для розв'язання: " << testDate.first << "." << testDate.second << endl;

    SolverManager::AlgorithmType algorithm = SolverManager::AlgorithmType::BACKTRACKING;

    if (argc > 3)
    {
        int algoChoice = stoi(argv[3]);
        switch (algoChoice)
        {
        case 1:
            algorithm = SolverManager::AlgorithmType::BACKTRACKING;
            break;
        case 2:
            algorithm = SolverManager::AlgorithmType::CSP;
            break;
        case 3:
            algorithm = SolverManager::AlgorithmType::EXACT_COVER;
            break;
        case 4:
            algorithm = SolverManager::AlgorithmType::GENETIC;
            break;
        case 5:
            algorithm = SolverManager::AlgorithmType::SIMULATED_ANNEALING;
            break;
        }
    }

    auto start = chrono::high_resolution_clock::now();

    // ТЕПЕР ПОВЕРТАЄ ВСІ РІШЕННЯ
    vector<vector<vector<int>>> allSolutions = SolverManager::solve(testDate, algorithm, FIGURE_DEFINITIONS, BOARD_SHAPE);

    auto end = chrono::high_resolution_clock::now();
    cout << "Час виконання: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms\n";

    SolverManager::printSolutions(allSolutions, testDate);

    return 0;
}