#include <iostream>
#include <queue>
#include <stack>
#include "..\Lib\procesos.hpp"
#include "..\Lib\config.hpp"

void printQueue(std::queue<Proceso> secondQueue) {
    std::queue<Proceso>copia;
    copia=secondQueue;
    while (!copia.empty()) {
        printProcess(copia.front());
        copia.pop();
    }

}