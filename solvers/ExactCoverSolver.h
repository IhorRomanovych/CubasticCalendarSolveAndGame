#ifndef EXACT_COVER_SOLVER_H
#define EXACT_COVER_SOLVER_H

#include "Puzzle.h"
#include <cstdint>

class ExactCoverSolver
{
public:
    // Виносимо структуру на рівень класу, щоб усі методи її бачили
    struct Placement
    {
        uint64_t mask;
        const Figure *fig;
        xy_t pos;
    };

    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             const vector<vector<Figure>> &allTransformations,
                                             const vector<string> &boardShape)
    {
        PuzzleField field(boardShape);
        field.blockDate(dateMonth);

        // 1. Призначаємо кожній порожній клітинці унікальний біт (від 8 до 48)
        vector<vector<int>> cellToBit(field.height, vector<int>(field.width, -1));
        int bitIdx = 8;
        for (int y = 0; y < field.height; ++y)
        {
            for (int x = 0; x < field.width; ++x)
            {
                if (field.field[y][x] == 0)
                {
                    cellToBit[y][x] = bitIdx++;
                }
            }
        }

        // 2. Генеруємо всі можливі легальні розміщення фігур як бітові маски
        vector<vector<Placement>> validPlacements(8);

        for (size_t f = 0; f < allTransformations.size(); ++f)
        {
            for (const auto &fig : allTransformations[f])
            {
                for (int y = 0; y < field.height; ++y)
                {
                    for (int x = 0; x < field.width; ++x)
                    {
                        if (field.canPlace(fig, {x, y}))
                        {
                            uint64_t mask = (1ULL << f); // Біт 0-7: використання фігури
                            for (const auto &c : fig.cells)
                            {
                                int nx = x + c.first;
                                int ny = y + c.second;
                                int b = cellToBit[ny][nx];
                                mask |= (1ULL << b); // Біти 8-48: покриття клітинки
                            }
                            validPlacements[f].push_back({mask, &fig, {x, y}});
                        }
                    }
                }
            }
        }

        vector<vector<vector<int>>> allSolutions;
        vector<Placement> currentSolution;

        // 3. Запускаємо пошук Algorithm X
        solveBitwise(0, 0ULL, validPlacements, field, currentSolution, allSolutions);

        return allSolutions;
    }

private:
    static void solveBitwise(size_t figIdx, uint64_t currentMask,
                             const vector<vector<Placement>> &validPlacements,
                             const PuzzleField &baseField,
                             vector<Placement> &currentSolution,
                             vector<vector<vector<int>>> &allSolutions)
    {
        // Якщо поклали всі 8 фігур
        if (figIdx == 8)
        {
            PuzzleField res = baseField;
            for (const auto &p : currentSolution)
            {
                res.place(*(p.fig), p.pos);
            }
            allSolutions.push_back(res.field);
            return;
        }

        // Пробуємо покласти поточну фігуру в усіх її легальних позиціях
        for (const auto &placement : validPlacements[figIdx])
        {
            // Побітове І: якщо перетинів немає (результат 0), можна ставити
            if ((currentMask & placement.mask) == 0)
            {
                currentSolution.push_back(placement);
                // Побітове АБО: об'єднуємо маски і йдемо глибше
                solveBitwise(figIdx + 1, currentMask | placement.mask, validPlacements, baseField, currentSolution, allSolutions);
                currentSolution.pop_back(); // Знімаємо фігуру при бектрекінгу
            }
        }
    }
};

#endif // EXACT_COVER_SOLVER_H