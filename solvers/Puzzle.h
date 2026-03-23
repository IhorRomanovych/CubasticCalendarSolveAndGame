#ifndef PUZZLE_H
#define PUZZLE_H

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <climits>
#include <string>

using namespace std;

typedef pair<int32_t, int32_t> xy_t;
typedef pair<int32_t, int32_t> daymon_t;

struct Figure
{
    int id;
    vector<xy_t> cells;
};

class PuzzleField
{
public:
    int width, height;
    vector<vector<int>> field;

    // Ініціалізація поля з масиву рядків
    PuzzleField(const vector<string> &shape)
    {
        height = shape.size();
        width = shape.empty() ? 0 : shape[0].size();

        for (int y = 0; y < height; ++y)
        {
            vector<int> row(width, 0);
            for (int x = 0; x < width; ++x)
            {
                if (shape[y][x] == '#')
                {
                    row[x] = -1; // -1 означає заблоковану клітинку
                }
            }
            field.push_back(row);
        }
    }

    // Обчислюємо координати для поточного дня та місяця
    void blockDate(const daymon_t &dateMonth)
    {
        // Місяці (1-12)
        int m = dateMonth.second - 1;
        int mX = m % 6;
        int mY = m / 6;
        setBlocked(mX, mY, true);

        // Дні (1-31)
        int d = dateMonth.first - 1;
        int dX = d % 7;
        int dY = (d / 7) + 2; // Зсув на 2 рядки вниз через місяці
        setBlocked(dX, dY, true);
    }

    bool hasSmallIslands() const
    {
        vector<vector<bool>> visited(height, vector<bool>(width, false));
        const int dx[] = {0, 0, 1, -1};
        const int dy[] = {1, -1, 0, 0};

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                // Шукаємо тільки порожні клітинки (0)
                if (field[y][x] == 0 && !visited[y][x])
                {
                    int size = 0;
                    vector<xy_t> stack;
                    stack.push_back({x, y});
                    visited[y][x] = true;

                    while (!stack.empty())
                    {
                        xy_t curr = stack.back();
                        stack.pop_back();
                        size++;

                        for (int i = 0; i < 4; ++i)
                        {
                            int nx = curr.first + dx[i];
                            int ny = curr.second + dy[i];

                            if (nx >= 0 && nx < width && ny >= 0 && ny < height)
                            {
                                // Переходимо виключно по порожніх
                                if (field[ny][nx] == 0 && !visited[ny][nx])
                                {
                                    visited[ny][nx] = true;
                                    stack.push_back({nx, ny});
                                }
                            }
                        }
                    }
                    if (size < 5)
                        return true; // Якщо знайшли ділянку розміром < 5 клітинок - гілка тупикова
                }
            }
        }
        return false;
    }

    bool isValidPos(const xy_t &pos) const
    {
        return pos.first >= 0 && pos.first < width && pos.second >= 0 && pos.second < height;
    }

    void setBlocked(int x, int y, bool blocked)
    {
        if (isValidPos({x, y}))
        {
            field[y][x] = blocked ? -1 : 0;
        }
    }

    bool canPlace(const Figure &fig, const xy_t &pos) const
    {
        for (const auto &cell : fig.cells)
        {
            xy_t newPos = {pos.first + cell.first, pos.second + cell.second};
            if (!isValidPos(newPos))
                return false;

            // ВАЖЛИВЕ ВИПРАВЛЕННЯ: Клітинка має бути СУВОРО порожньою (дорівнювати 0).
            // Якщо там -1 (межа/дата) або >0 (інша фігура) - ставити не можна.
            if (field[newPos.second][newPos.first] != 0)
                return false;
        }
        return true;
    }

    void place(const Figure &fig, const xy_t &pos)
    {
        for (const auto &cell : fig.cells)
        {
            xy_t newPos = {pos.first + cell.first, pos.second + cell.second};
            field[newPos.second][newPos.first] = fig.id;
        }
    }

    void remove(const Figure &fig, const xy_t &pos)
    {
        for (const auto &cell : fig.cells)
        {
            xy_t newPos = {pos.first + cell.first, pos.second + cell.second};
            field[newPos.second][newPos.first] = 0; // Просто очищаємо, оскільки ставили тільки на 0
        }
    }

    int countEmpty() const
    {
        int count = 0;
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                if (field[y][x] == 0)
                    count++;
            }
        }
        return count;
    }
};

class FigureTransformer
{
public:
    static vector<Figure> getTransformations(const Figure &fig, int baseWidth, int baseHeight)
    {
        vector<vector<xy_t>> allVariants;
        for (int rot = 0; rot < 4; ++rot)
        {
            vector<xy_t> rotated(fig.cells);
            for (size_t i = 0; i < fig.cells.size(); ++i)
            {
                int32_t cx = fig.cells[i].first, cy = fig.cells[i].second;
                if (rot == 1)
                    rotated[i] = {cy, baseWidth - 1 - cx};
                else if (rot == 2)
                    rotated[i] = {baseWidth - 1 - cx, baseHeight - 1 - cy};
                else if (rot == 3)
                    rotated[i] = {baseHeight - 1 - cy, cx};
            }
            allVariants.push_back(normalizeCells(rotated));
        }

        size_t n = allVariants.size();
        for (size_t i = 0; i < n; ++i)
        {
            vector<xy_t> mirrored(allVariants[i]);
            for (size_t j = 0; j < mirrored.size(); ++j)
            {
                mirrored[j] = {mirrored[j].first, baseHeight - 1 - mirrored[j].second};
            }
            allVariants.push_back(normalizeCells(mirrored));
        }

        set<vector<int>> seen;
        vector<Figure> result;
        for (const auto &v : allVariants)
        {
            vector<int> key(v.size() * 2);
            for (size_t i = 0; i < v.size(); ++i)
            {
                key[i * 2] = v[i].first;
                key[i * 2 + 1] = v[i].second;
            }
            if (seen.find(key) == seen.end())
            {
                seen.insert(key);
                Figure f;
                f.id = fig.id;
                f.cells = v;
                result.push_back(f);
            }
        }
        return result;
    }

private:
    static vector<xy_t> normalizeCells(const vector<xy_t> &cells)
    {
        if (cells.empty())
            return {};
        int32_t minX = INT32_MAX, minY = INT32_MAX;
        for (const auto &c : cells)
        {
            minX = min(minX, c.first);
            minY = min(minY, c.second);
        }
        vector<xy_t> normalized;
        for (const auto &c : cells)
            normalized.push_back({c.first - minX, c.second - minY});
        return normalized;
    }
};

#endif // PUZZLE_H