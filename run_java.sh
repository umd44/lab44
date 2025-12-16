#!/bin/bash

# Скрипт компиляции и запуска Java версии

echo "=== КОМПИЛЯЦИЯ JAVA ВЕРСИИ СИСТЕМЫ ВИДЕОПРОКАТА ==="

# Проверяем наличие javac
if ! command -v javac &> /dev/null; then
    echo "Ошибка: javac не установлен. Установите Java Development Kit."
    exit 1
fi

# Проверяем наличие java
if ! command -v java &> /dev/null; then
    echo "Ошибка: java не установлен. Установите Java Runtime Environment."
    exit 1
fi

# Компилируем программу
echo "Компиляция..."
cd java
javac -d . *.java

if [ $? -eq 0 ]; then
    echo "Компиляция успешна!"
    echo ""
    echo "=== ЗАПУСК СИСТЕМЫ ==="
    echo "Для входа в систему используйте:"
    echo "Администратор: admin / admin123"
    echo "Старший оператор: senior / senior123" 
    echo "Оператор: operator / operator123"
    echo ""
    java videorentalsystem.VideoRentalSystem
else
    echo "Ошибка компиляции!"
    exit 1
fi