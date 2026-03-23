#ifndef GENETIC_SOLVER_H
#define GENETIC_SOLVER_H

#include "Puzzle.h"
#include <random>
#include <algorithm>

class GeneticSolver
{
public:
    struct Placement
    {
        int figIdx;
        int transIdx;
        xy_t pos;
    };
    struct Individual
    {
        vector<Placement> placements;
        int fitness;

        bool operator<(const Individual &other) const
        {
            return fitness < other.fitness; // Менше перетинів = краще
        }
    };

    static vector<vector<vector<int>>> solve(const daymon_t &dateMonth,
                                             const vector<vector<Figure>> &allTransformations,
                                             const vector<string> &boardShape)
    {
        PuzzleField field(boardShape);
        field.blockDate(dateMonth);

        const int POP_SIZE = 500;
        const int MAX_GEN = 3000;
        vector<Individual> population(POP_SIZE);
        mt19937 rng(42);

        // Ініціалізація популяції
        for (int i = 0; i < POP_SIZE; ++i)
        {
            population[i].placements = generateRandomPlacements(allTransformations, field, rng);
            population[i].fitness = calcFitness(population[i], allTransformations, field);
        }

        for (int gen = 0; gen < MAX_GEN; ++gen)
        {
            sort(population.begin(), population.end());

            // Якщо найкращий індивід має 0 перетинів - ми перемогли
            if (population[0].fitness == 0)
            {
                return {buildSolution(population[0], allTransformations, field)};
            }

            vector<Individual> nextGen;
            nextGen.reserve(POP_SIZE);

            // Елітарність: зберігаємо топ-10% популяції
            int eliteCount = POP_SIZE / 10;
            for (int i = 0; i < eliteCount; ++i)
            {
                nextGen.push_back(population[i]);
            }

            // Створення решти через турнірний відбір + кросовер + мутацію
            while (nextGen.size() < POP_SIZE)
            {
                Individual parent1 = tournamentSelect(population, rng);
                Individual parent2 = tournamentSelect(population, rng);
                Individual child = crossover(parent1, parent2, rng);

                // Мутація (30% ймовірність змінити 1 фігуру)
                if (uniform_real_distribution<>(0.0, 1.0)(rng) < 0.3)
                {
                    mutate(child, allTransformations, field, rng);
                }

                child.fitness = calcFitness(child, allTransformations, field);
                nextGen.push_back(child);
            }
            population = move(nextGen);
        }

        return {}; // Рішення не знайдено за відведений час
    }

private:
    static vector<Placement> generateRandomPlacements(const vector<vector<Figure>> &allTransformations, const PuzzleField &field, mt19937 &rng)
    {
        vector<Placement> p;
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
                p.push_back({(int)j, transIdx, validPos[pidx]});
            }
        }
        return p;
    }

    static Individual tournamentSelect(const vector<Individual> &pop, mt19937 &rng)
    {
        int idx1 = uniform_int_distribution<>(0, pop.size() - 1)(rng);
        int idx2 = uniform_int_distribution<>(0, pop.size() - 1)(rng);
        return pop[idx1].fitness < pop[idx2].fitness ? pop[idx1] : pop[idx2];
    }

    static Individual crossover(const Individual &p1, const Individual &p2, mt19937 &rng)
    {
        Individual child;
        for (size_t i = 0; i < p1.placements.size(); ++i)
        {
            // 50% шанс взяти позицію фігури від першого батька, 50% - від другого
            if (uniform_int_distribution<>(0, 1)(rng) == 0)
                child.placements.push_back(p1.placements[i]);
            else
                child.placements.push_back(p2.placements[i]);
        }
        return child;
    }

    static void mutate(Individual &ind, const vector<vector<Figure>> &allTransformations, const PuzzleField &field, mt19937 &rng)
    {
        int changeIdx = uniform_int_distribution<>(0, static_cast<int>(ind.placements.size()) - 1)(rng);
        int figIdx = ind.placements[changeIdx].figIdx;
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
            ind.placements[changeIdx].transIdx = newTransIdx;
            ind.placements[changeIdx].pos = validPos[pidx];
        }
    }

    static int calcFitness(const Individual &ind, const vector<vector<Figure>> &allTransformations, const PuzzleField &baseField)
    {
        vector<vector<int>> board(baseField.height, vector<int>(baseField.width, 0));
        int overlaps = 0;
        for (const auto &p : ind.placements)
        {
            const Figure &fig = allTransformations[p.figIdx][p.transIdx];
            for (const auto &cell : fig.cells)
            {
                int nx = p.pos.first + cell.first;
                int ny = p.pos.second + cell.second;
                board[ny][nx]++;
                if (board[ny][nx] > 1)
                    overlaps++;
            }
        }
        return overlaps;
    }

    static vector<vector<int>> buildSolution(const Individual &ind, const vector<vector<Figure>> &allTransformations, const PuzzleField &baseField)
    {
        PuzzleField field = baseField;
        for (const auto &p : ind.placements)
        {
            field.place(allTransformations[p.figIdx][p.transIdx], p.pos);
        }
        return field.field;
    }
};

#endif // GENETIC_SOLVER_H