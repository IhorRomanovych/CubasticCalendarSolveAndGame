#ifndef BACKTRACKING_SOLVER_H
#define BACKTRACKING_SOLVER_H

#include "Puzzle.h"

class BacktrackingSolver
{
public:
    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             const vector<vector<Figure>> &allTransformations,
                                             const vector<string> &boardShape)
    {
        PuzzleField field(boardShape);
        field.blockDate(dateMonth);

        vector<vector<vector<int>>> allSolutions;
        solveRecursive(0, allTransformations.size(), allTransformations, field, allSolutions);

        return allSolutions;
    }

private:
    static void solveRecursive(size_t figIdx, size_t totalFigures,
                               const vector<vector<Figure>> &allTransformations,
                               PuzzleField &field,
                               vector<vector<vector<int>>> &outSolutions)
    {
        // Базова умова: перевірили всі фігури
        if (figIdx == totalFigures)
        {
            if (field.countEmpty() == 0)
            {
                // Знайшли рішення - додаємо в масив
                outSolutions.push_back(field.field);
            }
            // Робимо return БЕЗ зупинки програми, щоб шукати інші комбінації
            return;
        }

        // ОПТИМІЗАЦІЯ: Відсікаємо мертві гілки (якщо утворилася "кишеня" < 5 клітинок)
        if (field.hasSmallIslands())
        {
            return;
        }

        // Перебір усіх трансформацій поточної фігури
        for (const auto &fig : allTransformations[figIdx])
        {
            for (int y = 0; y < field.height; ++y)
            {
                for (int x = 0; x < field.width; ++x)
                {
                    if (field.canPlace(fig, {x, y}))
                    {
                        field.place(fig, {x, y}); // Ставимо фігуру

                        // Йдемо глибше
                        solveRecursive(figIdx + 1, totalFigures, allTransformations, field, outSolutions);

                        field.remove(fig, {x, y}); // Завжди прибираємо фігуру (бектрекінг)
                    }
                }
            }
        }
    }
};

#endif // BACKTRACKING_SOLVER_H