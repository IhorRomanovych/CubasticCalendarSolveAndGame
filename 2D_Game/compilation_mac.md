# for portable binary

clang++ -std=c++17 game.cpp -o CalendarGame \
  -I/opt/homebrew/include \
  /opt/homebrew/lib/libraylib.a \
  -framework CoreVideo \
  -framework IOKit \
  -framework Cocoa \
  -framework GLUT \
  -framework OpenGL

# for local testing
clang++ -std=c++17 game.cpp -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib -o CalendarGame
