#include <raylib.h>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

const int CELL_SIZE = 60;
const int BOARD_X = 50;
const int BOARD_Y = 50;

struct Piece
{
    int id;
    Color color;
    vector<pair<int, int>> cells;
    int x, y;
};

// Нормалізація координат фігури після повороту/дзеркалення (щоб вона не "відлітала" від курсора)
void normalizePiece(vector<pair<int, int>> &cells)
{
    int minX = 1000, minY = 1000;
    for (auto &c : cells)
    {
        if (c.first < minX)
            minX = c.first;
        if (c.second < minY)
            minY = c.second;
    }
    for (auto &c : cells)
    {
        c.first -= minX;
        c.second -= minY;
    }
}

void rotatePiece(vector<pair<int, int>> &cells)
{
    for (auto &c : cells)
    {
        int temp = c.first;
        c.first = -c.second;
        c.second = temp;
    }
    normalizePiece(cells);
}

void flipPiece(vector<pair<int, int>> &cells)
{
    for (auto &c : cells)
    {
        c.first = -c.first;
    }
    normalizePiece(cells);
}

// Отримання поточної дати
pair<int, int> getCurrentDate()
{
    time_t t = time(nullptr);
    struct tm datetime = *localtime(&t);
    return {datetime.tm_mday, datetime.tm_mon + 1};
}

int main()
{
    InitWindow(1100, 600, "Calendar Puzzle Game");
    SetTargetFPS(60);

    // Ініціалізуємо фігури
    vector<Piece> pieces = {
        {1, RED, {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}}, 600, 50},             // L-подібна
        {2, GREEN, {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 3}}, 800, 50},           // L-довга
        {3, BLUE, {{0, 0}, {1, 0}, {1, 1}, {1, 2}, {2, 2}}, 600, 250},           // Z-подібна
        {4, YELLOW, {{0, 0}, {0, 1}, {1, 1}, {1, 2}, {1, 3}}, 800, 250},         // S-подібна
        {5, PURPLE, {{0, 0}, {0, 1}, {1, 1}, {0, 2}, {0, 3}}, 600, 400},         // U-подібна
        {6, ORANGE, {{0, 0}, {1, 0}, {0, 1}, {0, 2}, {1, 2}}, 950, 50},          // C-подібна
        {7, MAGENTA, {{0, 0}, {0, 1}, {1, 1}, {0, 2}, {1, 2}}, 950, 250},        // P-подібна
        {8, SKYBLUE, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}, {2, 1}}, 850, 450} // Прямокутник
    };

    // Підписи на дошці
    const char *boardLabels[7][7] = {
        {"Jan", "Feb", "Mar", "Apr", "May", "Jun", ""},
        {"Jul", "Aug", "Sep", "Oct", "Nov", "Dec", ""},
        {"1", "2", "3", "4", "5", "6", "7"},
        {"8", "9", "10", "11", "12", "13", "14"},
        {"15", "16", "17", "18", "19", "20", "21"},
        {"22", "23", "24", "25", "26", "27", "28"},
        {"29", "30", "31", "", "", "", ""}};

    auto [currentDay, currentMonth] = getCurrentDate();
    int monthX = (currentMonth - 1) % 6;
    int monthY = (currentMonth - 1) / 6;
    int dayX = (currentDay - 1) % 7;
    int dayY = (currentDay - 1) / 7 + 2;

    int draggingPiece = -1;
    int dragOffsetX = 0;
    int dragOffsetY = 0;

    while (!WindowShouldClose())
    {
        Vector2 mousePos = GetMousePosition();

        // Обробка миші
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            // Перевіряємо фігури з кінця (щоб брати ту, що намальована зверху)
            for (int i = pieces.size() - 1; i >= 0; --i)
            {
                bool clicked = false;
                for (auto c : pieces[i].cells)
                {
                    int px = pieces[i].x + c.first * CELL_SIZE;
                    int py = pieces[i].y + c.second * CELL_SIZE;
                    if (mousePos.x >= px && mousePos.x < px + CELL_SIZE &&
                        mousePos.y >= py && mousePos.y < py + CELL_SIZE)
                    {
                        clicked = true;
                        break;
                    }
                }
                if (clicked)
                {
                    draggingPiece = i;
                    dragOffsetX = mousePos.x - pieces[i].x;
                    dragOffsetY = mousePos.y - pieces[i].y;

                    // Переміщуємо активну фігуру в кінець масиву (щоб малювалась поверх інших)
                    Piece temp = pieces[i];
                    pieces.erase(pieces.begin() + i);
                    pieces.push_back(temp);
                    draggingPiece = pieces.size() - 1;
                    break;
                }
            }
        }

        if (draggingPiece != -1)
        {
            pieces[draggingPiece].x = mousePos.x - dragOffsetX;
            pieces[draggingPiece].y = mousePos.y - dragOffsetY;

            // Обертання (Права кнопка миші)
            if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
            {
                rotatePiece(pieces[draggingPiece].cells);
                // Коригуємо захоплення мишкою, щоб фігура не "стрибала"
                dragOffsetX = CELL_SIZE / 2;
                dragOffsetY = CELL_SIZE / 2;
            }

            // Віддзеркалення (Клавіша F)
            if (IsKeyPressed(KEY_F))
            {
                flipPiece(pieces[draggingPiece].cells);
                dragOffsetX = CELL_SIZE / 2;
                dragOffsetY = CELL_SIZE / 2;
            }
        }

        // Відпускання фігури + Прив'язка до сітки (Снапінг)
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && draggingPiece != -1)
        {
            Piece &p = pieces[draggingPiece];
            int gridX = (p.x - BOARD_X + CELL_SIZE / 2) / CELL_SIZE;
            int gridY = (p.y - BOARD_Y + CELL_SIZE / 2) / CELL_SIZE;

            // Якщо фігура близько до дошки — "примагнічуємо" її
            if (gridX >= -2 && gridX < 8 && gridY >= -2 && gridY < 8)
            {
                p.x = BOARD_X + gridX * CELL_SIZE;
                p.y = BOARD_Y + gridY * CELL_SIZE;
            }
            draggingPiece = -1;
        }

        // Візуалізація
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 1. Малюємо дошку
        for (int y = 0; y < 7; ++y)
        {
            for (int x = 0; x < 7; ++x)
            {
                if (string(boardLabels[y][x]) == "")
                    continue; // Пропускаємо "мертві" зони

                int px = BOARD_X + x * CELL_SIZE;
                int py = BOARD_Y + y * CELL_SIZE;

                // Якщо це сьогоднішня дата - виділяємо її як "заблоковану" (сірим)
                bool isBlocked = (x == monthX && y == monthY) || (x == dayX && y == dayY);
                Color bgColor = isBlocked ? DARKGRAY : LIGHTGRAY;
                Color textColor = isBlocked ? WHITE : BLACK;

                DrawRectangle(px, py, CELL_SIZE - 2, CELL_SIZE - 2, bgColor);
                DrawText(boardLabels[y][x], px + 10, py + 20, 20, textColor);
            }
        }

        // 2. Інструкції
        DrawText("Controls:", BOARD_X, 500, 20, DARKGRAY);
        DrawText("- Drag & Drop with Left Click", BOARD_X, 525, 20, DARKGRAY);
        DrawText("- Right Click to ROTATE while dragging", BOARD_X, 550, 20, DARKGRAY);
        DrawText("- Press 'F' to FLIP while dragging", BOARD_X, 575, 20, DARKGRAY);

        // 3. Малюємо фігури
        for (const auto &p : pieces)
        {
            for (auto c : p.cells)
            {
                int px = p.x + c.first * CELL_SIZE;
                int py = p.y + c.second * CELL_SIZE;

                // Робимо фігуру напівпрозорою, якщо ми її тягнемо (для зручності)
                Color drawColor = p.color;
                if (draggingPiece != -1 && &p == &pieces[draggingPiece])
                {
                    drawColor.a = 200;
                }

                DrawRectangle(px, py, CELL_SIZE - 2, CELL_SIZE - 2, drawColor);
                DrawRectangleLines(px, py, CELL_SIZE - 2, CELL_SIZE - 2, BLACK);
            }
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
