#include "FechaController.h"

FechaController* FechaController::instancia = nullptr;

FechaController* FechaController::getInstance() {
    if (instancia == nullptr) {
        instancia = new FechaController();
    }
    return instancia;
}

Date FechaController::getFechaActual(){
    return this->fechaActual;
}

void FechaController::setFechaActual(Date fecha){
    this->fechaActual = fecha;
}

int FechaController::compararFechas(Date primero, Date segundo){
    int res = 0;
    // 1 si primero es mas viejo a segundo, 0 si son iguales, -1 si primero es mas nuevo a segundo
    if (primero < segundo) {
        res = 1;
    } else if (segundo < primero){
        res = -1;
    }
    return res;
}

FechaController::~FechaController(){

}
