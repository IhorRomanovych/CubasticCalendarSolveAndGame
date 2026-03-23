#ifndef SOLVER_MANAGER_H
#define SOLVER_MANAGER_H

#include "Puzzle.h"
#include "BacktrackingSolver.h"
#include "CSPSolver.h"
#include "ExactCoverSolver.h"
#include "GeneticSolver.h"
#include "SimulatedAnnealingSolver.h"

class SolverManager
{
public:
    enum class AlgorithmType
    {
        BACKTRACKING,
        CSP,
        EXACT_COVER,
        GENETIC,
        SIMULATED_ANNEALING
    };

    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             AlgorithmType algorithm,
                                             const vector<Figure> &baseFigures,
                                             const vector<string> &boardShape)
    {

        vector<vector<Figure>> allTransformations(baseFigures.size());
        for (size_t i = 0; i < baseFigures.size(); ++i)
        {
            int baseWidth = calcBaseWidth(baseFigures[i]);
            int baseHeight = calcBaseHeight(baseFigures[i]);
            allTransformations[i] = FigureTransformer::getTransformations(baseFigures[i], baseWidth, baseHeight);
        }

        switch (algorithm)
        {
        case AlgorithmType::BACKTRACKING:
            return BacktrackingSolver::solve(dateMonth, allTransformations, boardShape);
        case AlgorithmType::CSP:
            return CSPSolver::solve(dateMonth, allTransformations, boardShape);
        case AlgorithmType::EXACT_COVER:
            return ExactCoverSolver::solve(dateMonth, allTransformations, boardShape);
        case AlgorithmType::GENETIC:
            return GeneticSolver::solve(dateMonth, allTransformations, boardShape);
        case AlgorithmType::SIMULATED_ANNEALING:
            return SimulatedAnnealingSolver::solve(dateMonth, allTransformations, boardShape);
        default:
            return {};
        }
    }

    static void printSolutions(const vector<vector<vector<int>>> &solutions, const daymon_t &dateMonth)
    {
        if (solutions.empty())
        {
            cout << "Розв'язок не знайдено!" << endl;
            return;
        }

        cout << "\n=== ЗНАЙДЕНО РІШЕНЬ: " << solutions.size() << " ===" << endl;

        // Якщо рішень 1 або 2, просто виводимо їх
        if (solutions.size() <= 2)
        {
            for (size_t i = 0; i < solutions.size(); ++i)
            {
                cout << "\nРішення #" << (i + 1) << ":" << endl;
                printSingleSolution(solutions[i]);
            }
        }
        else
        {
            // Якщо рішень багато, шукаємо 2 найбільш відмінні
            cout << "Показано 2 найбільш відмінні одне від одного рішення:" << endl;

            int maxDist = -1;
            size_t best1 = 0, best2 = 1;

            // Подвійний цикл для порівняння всіх пар рішень
            for (size_t i = 0; i < solutions.size(); ++i)
            {
                for (size_t j = i + 1; j < solutions.size(); ++j)
                {
                    int dist = 0;
                    for (size_t y = 0; y < solutions[i].size(); ++y)
                    {
                        for (size_t x = 0; x < solutions[i][y].size(); ++x)
                        {
                            // Порівнюємо тільки клітинки з фігурами (> 0)
                            if (solutions[i][y][x] > 0 && solutions[j][y][x] > 0 &&
                                solutions[i][y][x] != solutions[j][y][x])
                            {
                                dist++;
                            }
                        }
                    }
                    if (dist > maxDist)
                    {
                        maxDist = dist;
                        best1 = i;
                        best2 = j;
                    }
                }
            }

            cout << "\nРішення #" << (best1 + 1) << " (Відмінність: " << maxDist << " клітинок):" << endl;
            printSingleSolution(solutions[best1]);

            cout << "\nРішення #" << (best2 + 1) << ":" << endl;
            printSingleSolution(solutions[best2]);
        }
    }

private:
    static void printSingleSolution(const vector<vector<int>> &sol)
    {
        for (int y = 0; y < sol.size(); ++y)
        {
            for (int x = 0; x < sol[y].size(); ++x)
            {
                int val = sol[y][x];
                if (val == -1)
                    cout << "# ";
                else if (val > 0)
                    cout << val << " ";
                else
                    cout << ". ";
            }
            cout << endl;
        }
    }

    static int calcBaseWidth(const Figure &fig)
    {
        int maxX = 0;
        for (const auto &c : fig.cells)
            maxX = max(maxX, c.first);
        return maxX + 1;
    }

    static int calcBaseHeight(const Figure &fig)
    {
        int maxY = 0;
        for (const auto &c : fig.cells)
            maxY = max(maxY, c.second);
        return maxY + 1;
    }
};

#endif // SOLVER_MANAGER_H