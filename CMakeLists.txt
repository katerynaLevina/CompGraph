cmake_minimum_required(VERSION 3.20)
project(Lab2OG) # Можете змінити назву проекту

set(CMAKE_CXX_STANDARD 17)

# 1. Підключаємо папку з заголовками (.h)
include_directories(include)

# 2. Підключаємо папку з бібліотеками (.lib/.a)
link_directories(lib)

add_executable(Lab2OG main.cpp)

# 3. Лінкуємо бібліотеки
# opengl32 та glu32 — це стандартні системні бібліотеки Windows
# freeglut — це те, що ми додали в папку lib
target_link_libraries(Lab2OG freeglut opengl32 glu32)