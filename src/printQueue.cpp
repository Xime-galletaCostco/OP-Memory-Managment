#include <iostream>
#include <queue>
#include <stack>
#include "OPMMLib\procesos.hpp"
#include "OPMMLib\config.hpp"

void printQueue(std::queue<Proceso> secondQueue) {
    std::queue<Proceso>copia;
    copia=secondQueue;
    while (!copia.empty()) {
        printProcess(copia.front());
        copia.pop();
    }

}