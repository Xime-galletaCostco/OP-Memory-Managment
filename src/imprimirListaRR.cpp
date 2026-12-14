#include <iostream>
#include <queue>
#include "..\Lib\procesos.hpp"
#include "..\Lib\printQueue.hpp"
void imprimirListaRR(std::queue<Proceso>copiamain){
    if(!copiamain.empty()){
        printQueue(copiamain);
    }
}