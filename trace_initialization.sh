#!/bin/bash

# Скрипт для трассировки процесса инициализации программы
# Демонстрирует различные аспекты загрузки и выполнения

echo "=== АНАЛИЗ ПРОЦЕССА ИНИЦИАЛИЗАЦИИ ПРОГРАММЫ ==="
echo

# Компиляция программы с отладочной информацией
echo "1. Компиляция программы с отладочной информацией..."
g++ -g -o hello_world hello_world.cpp
if [ $? -eq 0 ]; then
    echo "   ✓ Программа скомпилирована успешно"
else
    echo "   ✗ Ошибка компиляции"
    exit 1
fi
echo

# Анализ ELF файла
echo "2. Анализ ELF структуры файла..."
echo "   Заголовок ELF:"
readelf -h hello_world | head -10
echo

echo "   Секции файла:"
readelf -S hello_world | grep -E "(Name|\.init|\.fini|\.ctors|\.dtors)"
echo

echo "   Сегменты программы:"
readelf -l hello_world | head -15
echo

# Анализ зависимостей
echo "3. Анализ динамических зависимостей..."
echo "   Зависимости:"
ldd hello_world
echo

# Трассировка системных вызовов
echo "4. Трассировка системных вызовов при запуске..."
echo "   Выполнение с strace (первые 20 строк):"
timeout 5s strace -e trace=execve,openat,read,write,mmap ./hello_world 2>&1 | head -20
echo

# Трассировка библиотечных вызовов
echo "5. Трассировка библиотечных вызовов..."
echo "   Выполнение с ltrace (первые 15 строк):"
timeout 5s ltrace ./hello_world 2>&1 | head -15
echo

# Анализ символов
echo "6. Анализ символов программы..."
echo "   Глобальные символы:"
nm hello_world | grep -E "(global|static|main)" | head -10
echo

# Демонстрация работы с потоками
echo "7. Демонстрация работы со стандартными потоками..."
echo "   Обычный запуск:"
./hello_world
echo

echo "   Перенаправление stdout в файл:"
./hello_world > output.txt 2>&1
echo "   Содержимое output.txt:"
cat output.txt
echo

echo "   Перенаправление stdin из файла:"
echo "Hello from file!" > input.txt
./hello_world < input.txt
echo

# Анализ процесса
echo "8. Анализ процесса во время выполнения..."
echo "   Запуск в фоне и анализ:"
./hello_world &
PID=$!
sleep 0.1
echo "   PID процесса: $PID"
echo "   Дескрипторы файлов:"
ls -la /proc/$PID/fd/
echo "   Карта памяти:"
head -10 /proc/$PID/maps
wait $PID
echo

echo "=== АНАЛИЗ ЗАВЕРШЕН ==="
