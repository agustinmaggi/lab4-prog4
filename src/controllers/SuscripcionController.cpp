#include "../controllers/SuscripcionController.h"
#include "../controllers/UsuarioController.h" //es necesario?

SuscripcionController* SuscripcionController::instancia = nullptr;

SuscripcionController::SuscripcionController(){}

SuscripcionController* SuscripcionController::getInstance(){
    if(instancia == nullptr) {
        instancia = new SuscripcionController();
    }
    return instancia;
}

set<string> SuscripcionController::getNoSuscriptos(Cliente* c){
    UsuarioController* UController = UsuarioController::getInstance(); 
    //pido el set de vendedores
    map<string, Vendedor*> vendedores = UController->getVendedores();
    //creo un set vacio
    set<string> noSuscritos;
    //itero sobre los vendedores
    for(pair<string, Vendedor*> ven : vendedores){
        //si el cliente no esta suscrito lo agrego al set de noSuscritos
        if (!ven.second->esSuscriptor(c->getNickname())) 
            noSuscritos.insert(ven.first);
    }
    return noSuscritos;
}

set<string> SuscripcionController::listarVendedoresSuscrito(Cliente* c){
    UsuarioController* UController = UsuarioController::getInstance(); 
    map<string, Vendedor*> vendedores = UController->getVendedores();
    set<string> suscriptores;
    for (pair<string, Vendedor*> ven : vendedores) {
        if (ven.second->esSuscriptor(c->getNickname()))
            suscriptores.insert(ven.first);
    }
    return suscriptores;
}

set<Notificacion*> SuscripcionController::listarNotificaciones(Cliente* c){
    return c->getNotificaciones();
}

void SuscripcionController::agregarSuscripciones(set<string>& vendedores, Cliente* c){
    UsuarioController* UController = UsuarioController::getInstance(); 
    for (string nickname : vendedores) {
        Vendedor* ven = UController->getVendedor(nickname);
        ven->agregarSuscriptor(c->getNickname(), c);
    }
}

void SuscripcionController::eliminarSuscripciones(set<string>& vendedores, Cliente* c){
    UsuarioController* UController = UsuarioController::getInstance();
    for (string nickname : vendedores) {
        Vendedor* ven = UController->getVendedor(nickname);
        ven->eliminarSuscriptor(c->getNickname());
    }
}

void SuscripcionController::eliminarNotificaciones(Cliente* &c){
    c->eliminarNotificaciones();
}

SuscripcionController::~SuscripcionController(){

}
