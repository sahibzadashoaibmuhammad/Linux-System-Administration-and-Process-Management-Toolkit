#include <iostream>
#include <unistd.h>

int main(int argc, char* argv[]) {
    std::cout << "Hello from the executed program!" << std::endl;
    std::cout << "[Helper Program] Running with PID: " << getpid() << std::endl;
    if (argc > 1) {
        std::cout << "[Helper Program] Received argument: " << argv[1] << std::endl;
    }
    return 0;
}
