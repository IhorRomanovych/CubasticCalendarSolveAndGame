#ifndef CSP_SOLVER_H
#define CSP_SOLVER_H

#include "Puzzle.h"

class CSPSolver
{
public:
    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             const vector<vector<Figure>> &allTransformations,
                                             const vector<string> &boardShape)
    {
        PuzzleField field(boardShape);
        field.blockDate(dateMonth);

        vector<vector<vector<int>>> allSolutions;
        solveCSP(0, allTransformations.size(), allTransformations, field, allSolutions);

        return allSolutions;
    }

private:
    static void solveCSP(size_t figIdx, size_t totalFigures,
                         const vector<vector<Figure>> &allTransformations,
                         PuzzleField &field,
                         vector<vector<vector<int>>> &outSolutions)
    {

        if (figIdx == totalFigures)
        {
            if (field.countEmpty() == 0)
            {
                outSolutions.push_back(field.field);
            }
            return;
        }

        // Constraint check: перевірка наявності ізольованих клітинок (аналог Forward Checking)
        if (field.hasSmallIslands())
        {
            return;
        }

        for (const auto &fig : allTransformations[figIdx])
        {
            for (int y = 0; y < field.height; ++y)
            {
                for (int x = 0; x < field.width; ++x)
                {
                    // Constraint check: чи задовольняє позиція базовим правилам гри
                    if (field.canPlace(fig, {x, y}))
                    {
                        field.place(fig, {x, y});

                        solveCSP(figIdx + 1, totalFigures, allTransformations, field, outSolutions);

                        field.remove(fig, {x, y});
                    }
                }
            }
        }
    }
};

#endif // CSP_SOLVER_H