# Makefile для демонстрации инициализации программ в Linux
# Автор: Senior Developer
# Описание: Комплексный анализ процесса загрузки и выполнения программ

CC = g++
CFLAGS = -g -Wall -Wextra -std=c++17
TARGETS = hello_world std_streams_analysis
CLEAN_FILES = *.o $(TARGETS) temp_*.txt output.txt input.txt

# Основные цели
all: $(TARGETS)

# Простая демонстрационная программа
hello_world: hello_world.cpp
	@echo "Компиляция hello_world.cpp..."
	$(CC) $(CFLAGS) -o $@ $<
	@echo "✓ hello_world скомпилирован"

# Программа для анализа стандартных потоков
std_streams_analysis: std_streams_analysis.cpp
	@echo "Компиляция std_streams_analysis.cpp..."
	$(CC) $(CFLAGS) -o $@ $<
	@echo "✓ std_streams_analysis скомпилирован"

# Анализ ELF файлов
analyze: hello_world
	@echo "=== АНАЛИЗ ELF СТРУКТУРЫ ==="
	@echo "Заголовок ELF:"
	@readelf -h hello_world | head -10
	@echo
	@echo "Секции:"
	@readelf -S hello_world | grep -E "(Name|\.init|\.fini|\.ctors|\.dtors)"
	@echo
	@echo "Сегменты:"
	@readelf -l hello_world | head -15
	@echo
	@echo "Символы:"
	@nm hello_world | grep -E "(global|static|main)" | head -10

# Трассировка системных вызовов
trace: hello_world
	@echo "=== ТРАССИРОВКА СИСТЕМНЫХ ВЫЗОВОВ ==="
	@echo "Системные вызовы (первые 20):"
	@timeout 5s strace -e trace=execve,openat,read,write,mmap ./hello_world 2>&1 | head -20 || true
	@echo
	@echo "Библиотечные вызовы (первые 15):"
	@timeout 5s ltrace ./hello_world 2>&1 | head -15 || true

# Демонстрация работы с потоками
demo: std_streams_analysis
	@echo "=== ДЕМОНСТРАЦИЯ СТАНДАРТНЫХ ПОТОКОВ ==="
	@echo "Обычный запуск:"
	@./std_streams_analysis
	@echo
	@echo "Перенаправление stdout:"
	@./std_streams_analysis > demo_output.txt 2>&1
	@echo "Содержимое demo_output.txt:"
	@cat demo_output.txt
	@echo
	@echo "Перенаправление stdin:"
	@echo "Тестовые данные" > demo_input.txt
	@./std_streams_analysis < demo_input.txt

# Анализ зависимостей
deps: hello_world
	@echo "=== АНАЛИЗ ЗАВИСИМОСТЕЙ ==="
	@echo "Динамические зависимости:"
	@ldd hello_world
	@echo
	@echo "Размеры секций:"
	@size hello_world

# Полный анализ
full-analysis: analyze trace deps demo
	@echo "=== ПОЛНЫЙ АНАЛИЗ ЗАВЕРШЕН ==="

# Очистка
clean:
	@echo "Очистка временных файлов..."
	@rm -f $(CLEAN_FILES)
	@echo "✓ Очистка завершена"

# Установка зависимостей (для Ubuntu/Debian)
install-deps:
	@echo "Установка зависимостей для анализа..."
	@sudo apt-get update
	@sudo apt-get install -y build-essential strace ltrace binutils
	@echo "✓ Зависимости установлены"

# Справка
help:
	@echo "Доступные команды:"
	@echo "  make all          - Компиляция всех программ"
	@echo "  make analyze       - Анализ ELF структуры"
	@echo "  make trace         - Трассировка системных вызовов"
	@echo "  make demo          - Демонстрация работы с потоками"
	@echo "  make deps          - Анализ зависимостей"
	@echo "  make full-analysis - Полный анализ"
	@echo "  make clean         - Очистка временных файлов"
	@echo "  make install-deps  - Установка зависимостей"
	@echo "  make help          - Эта справка"

# Проверка наличия инструментов
check-tools:
	@echo "Проверка наличия инструментов анализа..."
	@command -v g++ >/dev/null 2>&1 || { echo "g++ не найден"; exit 1; }
	@command -v readelf >/dev/null 2>&1 || { echo "readelf не найден"; exit 1; }
	@command -v nm >/dev/null 2>&1 || { echo "nm не найден"; exit 1; }
	@command -v strace >/dev/null 2>&1 || { echo "strace не найден"; exit 1; }
	@command -v ltrace >/dev/null 2>&1 || { echo "ltrace не найден"; exit 1; }
	@echo "✓ Все инструменты найдены"

.PHONY: all analyze trace demo deps full-analysis clean install-deps help check-tools
