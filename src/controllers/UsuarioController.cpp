#include "UsuarioController.h"
#include "FechaController.h"

UsuarioController* UsuarioController::instancia = nullptr;

UsuarioController::UsuarioController(){}

UsuarioController* UsuarioController::getInstance(){
    if(instancia == nullptr) {
        instancia = new UsuarioController();
    }
    return instancia;
}


void UsuarioController::seleccionarUsuario(string nickname){
    this->usuarioRecordado = this->getUsuario(nickname);
}

void UsuarioController::ingresarDatosUsuario(DTUsuario usuario){
    this->usuarioNuevo = usuario;
}

void UsuarioController::crearCliente(DTDireccion direccion, string ciudadResidencia){
    Cliente * c = new Cliente(this->usuarioNuevo, direccion, ciudadResidencia); //arreglar en cliente.h y cpp
    this->clientes[c->getNickname()] = c;
}

void UsuarioController::crearVendedor(string RUT){
    Vendedor * v = new Vendedor(this->usuarioNuevo, RUT); //arreglar en cliente.h y cpp
    this->vendedores[v->getNickname()] = v;
}

set<string> UsuarioController::obtenerNicknameVendedores(){
    set<string> nicksVen;
    
    for(const pair<string, Vendedor*> ven : this->vendedores){
        nicksVen.insert(ven.second->getNickname());
    }
    return nicksVen;
}

const map<int, Producto*>& UsuarioController::obtenerProductos(string nickVendedor){
    Vendedor * ven = vendedores[nickVendedor];
    return ven->getProductos();
}   

set<string> UsuarioController::listarNicknames(){
    set<string> nicknames;
    //para no almacenar ademas un set entero de todos los usuarios
    for(const pair<string, Cliente*> cliente : this->clientes){
        nicknames.insert(cliente.second->getNickname());
    }
    for(const pair<string, Vendedor*> vendedor : this->vendedores){
        nicknames.insert(vendedor.second->getNickname());
    }
    return nicknames;
}

Usuario* UsuarioController::getUsuario(string nickname){
    Usuario* usuario = nullptr;

    std::map<std::string, Vendedor*>::iterator itVendedor = vendedores.find(nickname);
    if (itVendedor != vendedores.end()) {
        usuario = itVendedor->second;
    } else {
        std::map<std::string, Cliente*>::iterator itCliente = clientes.find(nickname);
        if (itCliente != clientes.end()) {
            usuario = itCliente->second;
        }
    }

    return usuario;
}

const map<int, Comentario*>& UsuarioController::listarComentariosUsuario(){
    return usuarioRecordado->getComentarios();
}

Comentario* UsuarioController::getComentario(Usuario* user, int idComentario){
    return user->getComentario(idComentario);
}


void UsuarioController::seleccionarComentario(Comentario* comentario){
    this->comentarioRecordado = comentario;
}

void UsuarioController::eliminarComentario(){
    eliminarCom(this->comentarioRecordado);
    this->comentarioRecordado = nullptr;
}

void UsuarioController::eliminarCom(Comentario* c){
    Usuario* usuario = getUsuario(c->getNickname());
    usuario->eliminarLinkComentario(c->getId());
    c->getProducto()->eliminarLinkComentario(c->getId());

    if (c->getOrigen() != nullptr){
        c->getOrigen()->eliminarLinkRespuesta(c->getId());
    }
    for(const pair<int, Comentario*> respuesta : c->getRespuestas()){
        eliminarCom(respuesta.second);
    }
    delete c;
    
}

Cliente* UsuarioController::getCliente(string nickname){
    map<string, Cliente*>::iterator it = this->clientes.find(nickname);
    if(it != this->clientes.end()) {
        return this->clientes[ nickname ];
    }
        return nullptr;
}

Vendedor* UsuarioController::getVendedor(string nickname){
    map<string, Vendedor*>::iterator it = this->vendedores.find(nickname);
    if(it != this->vendedores.end()) {
        return this->vendedores[ nickname ];
    }
        return nullptr;
}

const map<string, Vendedor*>& UsuarioController::getVendedores(){
    return this->vendedores;
}

const map<string, Cliente*>& UsuarioController::getClientes(){
    return this->clientes;
}

Comentario* UsuarioController::crearComentario(string texto, Producto* producto, Comentario* origen, string nickUsuario){
    static FechaController* fc = FechaController::getInstance();
    int id = this->ultimoIdComentario + 1;
    this->ultimoIdComentario++;
    Comentario *comentario = new Comentario( id, texto, fc->getFechaActual(), producto, origen, nickUsuario);
    return comentario;
}

void UsuarioController::altaComentarioNuevo(string texto, Producto* producto){
    Comentario* comentario = crearComentario(texto, producto, nullptr, this->usuarioRecordado->getNickname());
    this->usuarioRecordado->crearLinkComentario(comentario);
    producto->crearLinkComentario(comentario);
}
// usa el comentario recordado
void UsuarioController::altaComentarioRespuesta(string texto){
    Comentario* comentario = crearComentario(texto, comentarioRecordado->getProducto(), comentarioRecordado, this->usuarioRecordado->getNickname());
    this->usuarioRecordado->crearLinkComentario(comentario);
    comentarioRecordado->getProducto()->crearLinkComentario(comentario);
    this->comentarioRecordado->asociarRespuesta(comentario);
} 


const map<int, Comentario*>& UsuarioController::listarComentariosProducto(Producto* producto){
    return producto->getComentarios();
}

UsuarioController::~UsuarioController(){
    for (pair<string, Cliente*> it : this->clientes) {
        delete it.second; //eliminar el objeto Cliente apuntado por el iterador
    }
    clientes.clear(); //limpiar el map después de eliminar los elementos

    for (pair<string, Vendedor*> it : this->vendedores) {
        delete it.second; //eliminar el objeto Vendedor apuntado por el iterador
    }
    vendedores.clear(); //limpiar el map después de eliminar los elementos
}