#include <iostream>
#include <cstdio>

// Глобальные статические переменные - инициализируются до main()
static int global_var = 42;
static const char* global_string = "Hello from global!";

// Статическая переменная с конструктором
class StaticClass {
public:
    StaticClass() {
        printf("StaticClass constructor called!\n");
    }
    ~StaticClass() {
        printf("StaticClass destructor called!\n");
    }
};

static StaticClass static_instance;

// Функция, которая будет вызвана до main()
__attribute__((constructor))
void before_main() {
    printf("Constructor function called before main()!\n");
    printf("Global var = %d\n", global_var);
}

// Функция, которая будет вызвана после main()
__attribute__((destructor))
void after_main() {
    printf("Destructor function called after main()!\n");
}

int main() {
    printf("=== MAIN FUNCTION STARTED ===\n");
    printf("Global variable: %d\n", global_var);
    printf("Global string: %s\n", global_string);
    
    std::cout << "Hello World from C++!" << std::endl;
    
    printf("=== MAIN FUNCTION ENDING ===\n");
    return 0;
}
