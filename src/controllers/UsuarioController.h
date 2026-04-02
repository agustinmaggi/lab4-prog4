#ifndef USUARIOCONTROLLER
#define USUARIOCONTROLLER

#include "../interfaces/IUsuarioController.h"

using namespace std;

class UsuarioController : public IUsuarioController{
    private:
        static UsuarioController* instancia;
        UsuarioController();

        map<string, Cliente*> clientes;
        map<string, Vendedor*> vendedores;

        DTUsuario usuarioNuevo;
        Usuario* usuarioRecordado;
        Comentario* comentarioRecordado;

        int ultimoIdComentario = 0;
        
        void eliminarCom(Comentario* c);
        Comentario* crearComentario(string texto, Producto* producto, Comentario* origen, string nickUsuario);
    public:
        static UsuarioController* getInstance();

        void seleccionarUsuario(string nickname) override;

        void ingresarDatosUsuario(DTUsuario usuario) override;
        void crearCliente(DTDireccion direccion, string ciudadResidencia) override;
        void crearVendedor(string RUT) override;
        set<string> obtenerNicknameVendedores() override;
        const map<int, Producto*>& obtenerProductos(string nickVendedor) override;
        set<string> listarNicknames() override;
        Usuario* getUsuario(string nickname) override;

        Cliente* getCliente(string nickname) override;
        Vendedor* getVendedor(string nickname) override;
        const map<string, Vendedor*>& getVendedores() override;
        const map<string, Cliente*>& getClientes() override;
        // Comentarios
        const map<int, Comentario*>& listarComentariosUsuario() override;
        const map<int, Comentario*>& listarComentariosProducto(Producto* producto) override;

        Comentario* getComentario(Usuario* user, int idComentario) override;
        void eliminarComentario() override;

        void seleccionarComentario(Comentario* comentario) override;
        void altaComentarioNuevo(string texto, Producto* producto) override;
        void altaComentarioRespuesta(string texto) override;


        virtual ~UsuarioController();
};

#endif
