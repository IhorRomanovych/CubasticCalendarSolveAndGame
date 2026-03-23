#ifndef SIMULATED_ANNEALING_SOLVER_H
#define SIMULATED_ANNEALING_SOLVER_H

#include "Puzzle.h"
#include <random>
#include <cmath>

class SimulatedAnnealingSolver
{
public:
    struct Placement
    {
        int figIdx;
        int transIdx;
        xy_t pos;
    };
    struct State
    {
        vector<Placement> placements;
    };

    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             const vector<vector<Figure>> &allTransformations,
                                             const vector<string> &boardShape)
    {
        PuzzleField field(boardShape);
        field.blockDate(dateMonth);

        State initialState;
        mt19937 rng(42);

        // Початкова ініціалізація випадковими легальними (в межах поля) позиціями
        for (size_t j = 0; j < allTransformations.size(); ++j)
        {
            const vector<Figure> &figs = allTransformations[j];
            int transIdx = uniform_int_distribution<>(0, static_cast<int>(figs.size()) - 1)(rng);

            vector<xy_t> validPos;
            for (int y = 0; y < field.height; ++y)
            {
                for (int x = 0; x < field.width; ++x)
                {
                    if (field.canPlace(figs[transIdx], {x, y}))
                        validPos.push_back({x, y});
                }
            }
            if (!validPos.empty())
            {
                int pidx = uniform_int_distribution<>(0, static_cast<int>(validPos.size()) - 1)(rng);
                initialState.placements.push_back({(int)j, transIdx, validPos[pidx]});
            }
        }

        double temperature = 100.0;
        int currentEnergy = calcEnergy(initialState, allTransformations, field);
        State bestState = initialState;
        int bestEnergy = currentEnergy;

        // Даємо алгоритму до 5 мільйонів спроб
        for (int iter = 0; iter < 5000000 && temperature > 0.0001; ++iter)
        {
            State neighborState = initialState;

            // Мутація: вибираємо випадкову фігуру і змінюємо її положення/ротацію
            int changeIdx = uniform_int_distribution<>(0, static_cast<int>(neighborState.placements.size()) - 1)(rng);
            int figIdx = neighborState.placements[changeIdx].figIdx;

            const vector<Figure> &figs = allTransformations[figIdx];
            int newTransIdx = uniform_int_distribution<>(0, static_cast<int>(figs.size()) - 1)(rng);

            vector<xy_t> validPos;
            for (int y = 0; y < field.height; ++y)
            {
                for (int x = 0; x < field.width; ++x)
                {
                    if (field.canPlace(figs[newTransIdx], {x, y}))
                        validPos.push_back({x, y});
                }
            }

            if (!validPos.empty())
            {
                int pidx = uniform_int_distribution<>(0, static_cast<int>(validPos.size()) - 1)(rng);
                neighborState.placements[changeIdx].transIdx = newTransIdx;
                neighborState.placements[changeIdx].pos = validPos[pidx];
            }

            int neighborEnergy = calcEnergy(neighborState, allTransformations, field);
            double deltaE = static_cast<double>(neighborEnergy - currentEnergy);

            // Ймовірність прийняття гіршого стану (формула Больцмана)
            if (deltaE < 0 || uniform_real_distribution<>(0.0, 1.0)(rng) < exp(-deltaE / temperature))
            {
                initialState = neighborState;
                currentEnergy = neighborEnergy;
                if (currentEnergy < bestEnergy)
                {
                    bestState = initialState;
                    bestEnergy = currentEnergy;
                    if (bestEnergy == 0)
                    { // Знайшли ідеальне рішення (0 перетинів)
                        return {buildSolution(bestState, allTransformations, field)};
                    }
                }
            }
            // Дуже повільне охолодження
            temperature *= 0.999995;
        }

        return {}; // Якщо за 5 млн ітерацій не знайшов - здається
    }

private:
    // ОПТИМІЗОВАНО: Матрична перевірка замість попарної (швидше в ~50 разів)
    static int calcEnergy(const State &state, const vector<vector<Figure>> &allTransformations, const PuzzleField &baseField)
    {
        vector<vector<int>> board(baseField.height, vector<int>(baseField.width, 0));
        int overlaps = 0;

        for (const auto &p : state.placements)
        {
            const Figure &fig = allTransformations[p.figIdx][p.transIdx];
            for (const auto &cell : fig.cells)
            {
                int nx = p.pos.first + cell.first;
                int ny = p.pos.second + cell.second;
                board[ny][nx]++;
                if (board[ny][nx] > 1)
                    overlaps++; // Кожен перетин клітинок — це штраф
            }
        }
        return overlaps;
    }

    static vector<vector<int>> buildSolution(const State &state, const vector<vector<Figure>> &allTransformations, const PuzzleField &baseField)
    {
        PuzzleField field = baseField;
        for (const auto &p : state.placements)
        {
            field.place(allTransformations[p.figIdx][p.transIdx], p.pos);
        }
        return field.field;
    }
};

#endif // SIMULATED_ANNEALING_SOLVER_H