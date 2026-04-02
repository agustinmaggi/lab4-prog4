#ifndef IUSUARIOCONTROLLER
#define IUSUARIOCONTROLLER

#include <iostream>
#include <set>

#include "../datatypes/DTUsuario.h"

#include "../include/Usuario.h"
#include "../include/Vendedor.h"
#include "../include/Cliente.h"
#include "../include/Producto.h"
#include "../include/Comentario.h"

using namespace std;

class IUsuarioController {
    public:
        static IUsuarioController* getInstance();

        virtual void seleccionarUsuario(string nickname) = 0;

        virtual void ingresarDatosUsuario(DTUsuario usuario) = 0;
        virtual void crearCliente(DTDireccion direccion, string ciudadResidencia) = 0;
        virtual void crearVendedor(string RUT) = 0;
        virtual set<string> obtenerNicknameVendedores() = 0;
        virtual const map<int, Producto*>& obtenerProductos(string nickVendedor) = 0;
        virtual set<string> listarNicknames() = 0;
        virtual Usuario* getUsuario(string nickname) = 0;
        virtual Cliente* getCliente(string nickname) = 0 ;
        virtual Vendedor* getVendedor(string nickname) = 0 ;
        virtual const map<string, Vendedor*>& getVendedores() = 0 ;
        virtual const map<string, Cliente*>& getClientes() = 0;

        // Comentarios
        virtual const map<int, Comentario*>& listarComentariosUsuario() = 0;
        virtual const map<int, Comentario*>& listarComentariosProducto(Producto* producto) = 0;

        virtual Comentario* getComentario(Usuario* user, int idComentario) = 0;
        virtual void eliminarComentario() = 0;

        virtual void seleccionarComentario(Comentario* comentario) = 0;
        virtual void altaComentarioNuevo(string texto, Producto* producto) = 0;
        virtual void altaComentarioRespuesta(string texto) = 0;

        virtual ~IUsuarioController(){}

};

#endif