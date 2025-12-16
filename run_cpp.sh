#!/bin/bash

# Скрипт компиляции и запуска C++ версии

echo "=== КОМПИЛЯЦИЯ C++ ВЕРСИИ СИСТЕМЫ ВИДЕОПРОКАТА ==="

# Проверяем наличие g++
if ! command -v g++ &> /dev/null; then
    echo "Ошибка: g++ не установлен. Установите компилятор GCC."
    exit 1
fi

# Компилируем программу
echo "Компиляция..."
g++ -o cpp/video_rental_system cpp/main.cpp cpp/user_management.cpp cpp/media.cpp cpp/clients.cpp cpp/rentals.cpp cpp/reports.cpp -std=c++11

if [ $? -eq 0 ]; then
    echo "Компиляция успешна!"
    echo ""
    echo "=== ЗАПУСК СИСТЕМЫ ==="
    echo "Для входа в систему используйте:"
    echo "Администратор: admin / admin123"
    echo "Старший оператор: senior / senior123" 
    echo "Оператор: operator / operator123"
    echo ""
    ./cpp/video_rental_system
else
    echo "Ошибка компиляции!"
    exit 1
fi