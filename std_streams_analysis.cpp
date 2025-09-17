#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

// Демонстрация работы со стандартными потоками на низком уровне
class StreamAnalyzer {
private:
    int original_stdin;
    int original_stdout;
    int original_stderr;
    
public:
    StreamAnalyzer() {
        // Сохраняем оригинальные дескрипторы
        original_stdin = dup(STDIN_FILENO);
        original_stdout = dup(STDOUT_FILENO);
        original_stderr = dup(STDERR_FILENO);
        
        printf("=== ИНИЦИАЛИЗАЦИЯ СТАНДАРТНЫХ ПОТОКОВ ===\n");
        printf("STDIN_FILENO: %d\n", STDIN_FILENO);
        printf("STDOUT_FILENO: %d\n", STDOUT_FILENO);
        printf("STDERR_FILENO: %d\n", STDERR_FILENO);
        printf("Оригинальные дескрипторы сохранены: %d, %d, %d\n", 
               original_stdin, original_stdout, original_stderr);
    }
    
    ~StreamAnalyzer() {
        // Восстанавливаем оригинальные дескрипторы
        dup2(original_stdin, STDIN_FILENO);
        dup2(original_stdout, STDOUT_FILENO);
        dup2(original_stderr, STDERR_FILENO);
        
        close(original_stdin);
        close(original_stdout);
        close(original_stderr);
        
        printf("=== ВОССТАНОВЛЕНИЕ СТАНДАРТНЫХ ПОТОКОВ ===\n");
    }
    
    void analyzeStreams() {
        printf("\n=== АНАЛИЗ СТАНДАРТНЫХ ПОТОКОВ ===\n");
        
        // Проверяем, являются ли потоки терминалами
        printf("STDIN является терминалом: %s\n", 
               isatty(STDIN_FILENO) ? "ДА" : "НЕТ");
        printf("STDOUT является терминалом: %s\n", 
               isatty(STDOUT_FILENO) ? "ДА" : "НЕТ");
        printf("STDERR является терминалом: %s\n", 
               isatty(STDERR_FILENO) ? "ДА" : "НЕТ");
        
        // Получаем информацию о файлах
        struct stat stdin_stat, stdout_stat, stderr_stat;
        fstat(STDIN_FILENO, &stdin_stat);
        fstat(STDOUT_FILENO, &stdout_stat);
        fstat(STDERR_FILENO, &stderr_stat);
        
        printf("\nИнформация о файлах:\n");
        printf("STDIN:  dev=%ld, ino=%ld, mode=%o\n", 
               stdin_stat.st_dev, stdin_stat.st_ino, stdin_stat.st_mode);
        printf("STDOUT: dev=%ld, ino=%ld, mode=%o\n", 
               stdout_stat.st_dev, stdout_stat.st_ino, stdout_stat.st_mode);
        printf("STDERR: dev=%ld, ino=%ld, mode=%o\n", 
               stderr_stat.st_dev, stderr_stat.st_ino, stderr_stat.st_mode);
    }
    
    void demonstrateRedirection() {
        printf("\n=== ДЕМОНСТРАЦИЯ ПЕРЕНАПРАВЛЕНИЯ ===\n");
        
        // Создаем временные файлы
        int input_fd = open("temp_input.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        int output_fd = open("temp_output.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        int error_fd = open("temp_error.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        
        if (input_fd == -1 || output_fd == -1 || error_fd == -1) {
            perror("Ошибка создания файлов");
            return;
        }
        
        // Записываем тестовые данные во входной файл
        write(input_fd, "Тестовые данные для ввода\n", 27);
        close(input_fd);
        
        // Перенаправляем потоки
        dup2(open("temp_input.txt", O_RDONLY), STDIN_FILENO);
        dup2(output_fd, STDOUT_FILENO);
        dup2(error_fd, STDERR_FILENO);
        
        printf("Потоки перенаправлены!\n");
        fprintf(stderr, "Это сообщение в stderr\n");
        
        // Читаем из stdin
        char buffer[256];
        if (fgets(buffer, sizeof(buffer), stdin)) {
            printf("Прочитано из stdin: %s", buffer);
        }
        
        close(output_fd);
        close(error_fd);
    }
    
    void demonstrateBuffering() {
        printf("\n=== ДЕМОНСТРАЦИЯ БУФЕРИЗАЦИИ ===\n");
        
        // Демонстрируем разные типы буферизации
        printf("1. Полная буферизация (для файлов):\n");
        setvbuf(stdout, NULL, _IOFBF, 1024);
        printf("Это сообщение может быть задержано...\n");
        fflush(stdout); // Принудительная очистка буфера
        
        printf("2. Построчная буферизация (для терминалов):\n");
        setvbuf(stdout, NULL, _IOLBF, 0);
        printf("Это сообщение с \\n в конце\n");
        
        printf("3. Без буферизации (для stderr):\n");
        setvbuf(stderr, NULL, _IONBF, 0);
        fprintf(stderr, "Это сообщение выводится немедленно\n");
    }
};

// Глобальная переменная для демонстрации инициализации
static StreamAnalyzer* global_analyzer = nullptr;

// Конструктор, вызываемый до main()
__attribute__((constructor))
void init_analyzer() {
    printf("=== КОНСТРУКТОР ВЫЗВАН ДО MAIN() ===\n");
    global_analyzer = new StreamAnalyzer();
}

// Деструктор, вызываемый после main()
__attribute__((destructor))
void cleanup_analyzer() {
    printf("=== ДЕСТРУКТОР ВЫЗВАН ПОСЛЕ MAIN() ===\n");
    if (global_analyzer) {
        delete global_analyzer;
        global_analyzer = nullptr;
    }
}

int main() {
    printf("\n=== MAIN() ФУНКЦИЯ НАЧАЛАСЬ ===\n");
    
    if (global_analyzer) {
        global_analyzer->analyzeStreams();
        global_analyzer->demonstrateRedirection();
        global_analyzer->demonstrateBuffering();
    }
    
    printf("\n=== MAIN() ФУНКЦИЯ ЗАВЕРШАЕТСЯ ===\n");
    return 0;
}
