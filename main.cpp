
#include "printf.h"
#include <vector>
#include <string>

int main() {
    using namespace sjtu;
    
    // Test basic functionality
    printf("Hello, World!\n");
    
    // Test %s with different string types
    printf("String test: %s\n", std::string("C++"));
    printf("String view test: %s\n", std::string_view("modern"));
    printf("C-string test: %s\n", "printf");
    
    // Test %d with signed integers
    printf("Signed int: %d\n", 42);
    printf("Signed long: %d\n", -1234567890L);
    printf("Signed short: %d\n", static_cast<short>(32767));
    
    // Test %u with unsigned integers
    printf("Unsigned int: %u\n", 42U);
    printf("Unsigned long: %u\n", 1234567890UL);
    printf("Unsigned short: %u\n", static_cast<unsigned short>(65535));
    
    // Test %% escape
    printf("Escape test: 100%% complete\n");
    
    // Test %_ with vectors
    std::vector<int> vec = {1, 2, 3, 4, 5};
    printf("Vector test: %_\n", vec);
    
    std::vector<std::string> str_vec = {"hello", "world", "test"};
    printf("String vector: %_\n", str_vec);
    
    // Test %_ with default formatting
    printf("Default int: %_\n", 42);
    printf("Default unsigned: %_\n", 42U);
    printf("Default string: %_\n", std::string("default"));
    
    // Test mixed format
    printf("Mixed: %s %d %u %% %_\n", std::string("mixed"), -42, 42U, vec);
    
    return 0;
}
