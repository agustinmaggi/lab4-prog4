#include <iostream>
#include <sstream>
#include <string>
#include <limits>
#include <set>
#include <vector>
#include "src/include/Main.h"

#include <locale>
#include <codecvt>

#include "src/fabrica/Fabrica.h"
#include "src/interfaces/IUsuarioController.h"
#include "src/interfaces/IProductoController.h"
#include "src/interfaces/ICompraController.h"
#include "src/interfaces/ISuscripcionController.h"
#include "src/interfaces/IFechaController.h"

using namespace std;

int main(){

    Fabrica* fabrica = Fabrica::getInstance(); 

    IUsuarioController* uc = fabrica->getIUsuarioController();
    IProductoController* pc = fabrica->getIProductoController();
    ICompraController* cc = fabrica->getICompraController();
    ISuscripcionController* sc = fabrica->getISuscripcionController();
    IFechaController* fc = fabrica->getIFechaController();

    int input;
    
    do{ 
        // Limpio la terminal
        limpiarTerminal();
        // Imprimo el menu principal
        mostrarMenu(fc);
        //Le pido input al usuario
        cout << " ➤ ";
        cin >> input;
        limpiarTerminal();
        // Hago match del input con la operacion correspondiente
        switch (input) {
            case 1:
                altaUsuario(uc);
                break;
            case 2:
                listarUsuarios(uc);
                break;
            case 3:
                altaProducto(uc, pc);
                break;
            case 4:
                consultarProducto(pc);
                break;
            case 5:
                crearPromocion(uc, pc);
                break;
            case 6:
                consultarPromocion(pc);
                break;
            case 7:
                realizarCompra(uc, pc, cc);
                break;
            case 8:
                dejarComentario(uc, pc);
                break;
            case 9:
                eliminarComentario(uc);
                break;
            case 10:
                enviarProducto(uc, pc, cc);
                break;
            case 11:
                expedienteUsuario(uc, pc, cc);
                break;
            case 12:
                suscribirseNotificaciones(sc, uc);
                break;
            case 13:
                consultaNotificaciones(sc, uc);
                break;
            case 14:
                eliminarSuscripciones(sc, uc);
                break;
            case 15:
                cargarDatos(uc, pc, cc, fc);
                break;
            case 16:
                cambiarFecha(fc);
                break;
            case 0:
                // termino el while
                break;
            default:
                cout << "Opcion Invalida" << endl;
                enterParaContinuar();
                break;
        }
        enterParaContinuar();
    }while( input != 0 );

    cout << "Cerrando..." << endl;
    limpiarMemoria(fabrica, uc, pc, cc, fc, sc);
    cout << "Chao :D" << endl;
}

void mostrarMenu(IFechaController* fc){
    cout << "Fecha del sistema: " << fc->getFechaActual().toString() << endl;
    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃                           Mercado Fing                         ┃" << endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┃   1 - Alta Usuario                                             ┃" << endl;
    cout << "┃   2 - Listar Usuarios                                          ┃" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┃   3 - Alta Producto                                            ┃" << endl;
    cout << "┃   4 - Consultar Producto                                       ┃" << endl;
    cout << "┃   5 - Crear Promocion                                          ┃" << endl;
    cout << "┃   6 - Consultar Promocion                                      ┃" << endl;
    cout << "┃   7 - Realizar Compra                                          ┃" << endl;
    cout << "┃   8 - Dejar Comentario                                         ┃" << endl;
    cout << "┃   9 - Eliminar Comentario                                      ┃" << endl;
    cout << "┃  10 - Enviar Producto                                          ┃" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┃  11 - Expediente de Usuario                                    ┃" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┃  12 - Suscribirse a Notificaciones                             ┃" << endl;
    cout << "┃  13 - Consultar de Notifiaciones                               ┃" << endl;
    cout << "┃  14 - Eliminar Suscripciones                                   ┃" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┃  15 - CARGAR DATOS                                             ┃" << endl;
    cout << "┃  16 - CAMBIAR FECHA                                            ┃" << endl;
    cout << "┃                                                                ┃" << endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    cout << "┃   0 - EXIT                                                     ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;
}

void limpiarTerminal(){
    // cout << "\033[H\033[2J\033[3J";
    system("clear");
}

void limpiarMemoria(Fabrica* fabrica, IUsuarioController* uc, IProductoController* pc, ICompraController* cc, IFechaController* fc, ISuscripcionController* sc){
    delete fabrica;
    fabrica = nullptr;
    delete cc;
    cc = nullptr;
    delete uc;
    uc = nullptr;
    delete pc;
    pc = nullptr;
    delete fc;
    fc = nullptr;
    delete sc;
    sc = nullptr;
    cout << "Memoria Limpiada :D" << endl;
}

void enterParaContinuar(){
    cout << "Enter para continuar ...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


// C++ string::lenght cuenta bytes, nosotros queremos contar letras nomas
int largoPalabra(string palabra){
    wstring_convert<codecvt_utf8_utf16<wchar_t>> converter;
    wstring wide_titulo = converter.from_bytes(palabra); 
    return wide_titulo.length();
}

void imprimirTitulo(string titulo){
        wstring_convert<codecvt_utf8_utf16<wchar_t>> converter;
        wstring wide_titulo = converter.from_bytes(titulo); 
        int len = wide_titulo.length();

        int spacing = 64 - len;
        int left = spacing / 2;
        int right = spacing - left;

        titulo.insert(titulo.begin(), left, ' ');
        titulo.insert(titulo.end(), right, ' ');
        
        cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
        cout << "┃"<<                           titulo                         <<"┃" << endl;
        cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;
}


Date convertirStringFecha(string input) {
    std::stringstream ss(input);
    std::string diaStr, mesStr, anioStr;

    //separa la fecha
    getline(ss, diaStr, '/');
    getline(ss, mesStr, '/');
    getline(ss, anioStr);
    if (stoi(diaStr) >= 1 && stoi(diaStr) <= 31 && stoi(mesStr) >= 1 && stoi(mesStr) <= 12){
        Date fecha = Date(stoi(diaStr), stoi(mesStr), stoi(anioStr));
        return fecha;
    }
    
    //fecha incorrecta
    return Date(0,0,0);
}



// ############# 
// CASOS DE USO 
// ############# 

void altaUsuario(IUsuarioController* uc){
    imprimirTitulo("Alta Usuario");

    string nickname;
    string contrasena;

    cout << "Ingresar nickname usuario : ";
    cin.ignore();
    getline(cin, nickname);
    if ( uc->getUsuario(nickname) != nullptr){
        std::cerr << "Error: El nickname ingresado ya está en uso." << std::endl;
        return;
    }

    cout << "Ingresar contraseña usuario (6 o mas caracteres) : ";
    cin.ignore();
    getline(cin, contrasena);

    if (largoPalabra(contrasena) < 6){
        cout << "La contrasena debe tener 6 o mas caracteres : " << endl;
        return;
    }

    string fechaNacInput;
    Date fechaNac;
    cout << "Ingresar fecha nacimiento en formato dd/mm/aaaa: ";
    try {
        getline(cin, fechaNacInput);
        fechaNac = convertirStringFecha(fechaNacInput);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "La fecha ingresada es invalida." << std::endl;
        return;
    }

    DTUsuario dtuser = DTUsuario(nickname, fechaNac, contrasena);
    uc->ingresarDatosUsuario(dtuser);

    limpiarTerminal();

    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃                           Tipo de Usuario                      ┃" << endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    cout << "┃  1 -  Cliente                                                  ┃" << endl;
    cout << "┃  2 -  Vendedor                                                 ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

    int input;
    cin >> input;

    limpiarTerminal();

    if (input == 1){
        imprimirTitulo("Cliente");
        string calle;
        int numPuerta;
        string ciudadResidencia;

        cout << "Ingresar calle : ";
        cin.ignore();
        getline(cin, calle);

        cout << "Ingresar numero de puerta : ";
        cin >> numPuerta;

        cout << "Ingresar ciudad de residencia : ";
        cin.ignore();
        getline(cin, ciudadResidencia);

        DTDireccion direccion = DTDireccion(calle, numPuerta);
        uc->crearCliente(direccion, ciudadResidencia);
    }else{
        imprimirTitulo("Vendedor");
        string RUT;

        cout << "Ingresar RUT del vendedor (12 caracteres) : ";
        cin.ignore();
        getline(cin, RUT);

        if(largoPalabra(RUT) != 12){
            cout << "El RUT debe ser de 12 caracteres" << endl;
            return;
        }

        uc->crearVendedor(RUT);
    }

}

void imprimirUsuario(Usuario* usuario, string pre){
    Date fecha = usuario->getFechaNacimiento();
    // Esto no va, Date deberia tener un override al operador <<
    string fecha_str = to_string(fecha.getDia()) + "/" + to_string(fecha.getMes()) + "/" + to_string(fecha.getAnio());
    cout << "________________________________" << endl;
    cout << pre << ": " << usuario->getNickname() << endl;
    cout << "Fecha Nacimiento: " << fecha_str << endl;
}
void imprimirCliente(Cliente* cliente){
    imprimirUsuario(cliente, "Cliente");
    cout << "Dirección: " << cliente->getDireccion() << endl;
    cout << "Ciudad de Residencia: " << cliente->getCiudadResidencia() << endl;
}

void imprimirVendedor(Vendedor* vendedor){
    imprimirUsuario(vendedor, "Vendedor");
    cout << "RUT : " << vendedor->getRUT() << endl;
}

void listarUsuarios(IUsuarioController* uc){
    const map<string, Cliente*> clientes = uc->getClientes();
    const map<string, Vendedor*> vendedores = uc->getVendedores();

    for(const pair<string, Cliente*> cliente : clientes){
        imprimirCliente(cliente.second);
    }
    for(const pair<string, Vendedor*> vendedor : vendedores){
        imprimirVendedor(vendedor.second);
    }

}

void altaProducto(IUsuarioController* userC, IProductoController* prodC ){
    imprimirTitulo("Alta Producto");
    cout<<endl;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    set<string> vendedores = userC->obtenerNicknameVendedores();
    

    //listo los nick del vendedor
    cout << "   Lista de Vendedores:"<<endl;
    for(string nickname : vendedores){
        cout << nickname << endl;
    }

    //el usuario elige el vendedor
    cout << "Ingresar Nickname del Vendedor: "<<endl;
    string vendedor;
    getline(cin, vendedor);

    if ( userC->getUsuario(vendedor) == nullptr){
        std::cerr << "Error: El vendedor ingresado no existe." << std::endl;
        return;
    }
    limpiarTerminal();
    imprimirTitulo("Alta Producto");
    cout<<endl;
    //se selecciona el vendedor
    prodC->seleccionarVendedorProducto(vendedor);
    //el usuario elige el producto
    cout << "Ingresar Nombre del Producto: ";
    string nombre;
    getline(cin, nombre);

    cout << "Ingresar Stock del Producto: ";
    int stock;
    cin >> stock;

    cout << "Ingresar Precio del Producto: ";
    int precio;
    cin >> precio;

    cout << "Ingresar Descripcion del Producto: ";
    string descripcion;
    cin.ignore();
    getline(cin, descripcion);

    cout << "Ingresar la Categoria del Producto: " <<endl;
    int categoria_int;
    cout << "1 - Ropa" <<endl;;
    cout << "2 - Electrodomesticos" <<endl;;
    cout << "3 - Otros" <<endl;;
    Categoria categoria;
    cin >> categoria_int;
    switch (categoria_int){
        case 1:
            categoria = Categoria::Ropa;
            break;
        case 2:
            categoria = Categoria::Electrodomesticos;
            break;
        case 3:
            categoria = Categoria::Otros;
            break;
        
        default:
            categoria = Categoria::Otros;
            break;
    }
    
    prodC->crearProducto(nombre, stock, precio, descripcion, categoria);
}

void consultarProducto(IProductoController* prodC){
    imprimirTitulo("Consultar Producto");
    cout<<endl;

    //listar los productos
    const set<Producto*> productos = prodC->listarProductos();

    for(Producto* producto : productos){
        cout << "Producto: " << producto->getCodigo() << endl;
        cout << producto->getNombre() << endl;
        cout << "________________________________" << endl;
    }
    //el usuario elige el producto
    cout << "Ingresar codigo del Producto: ";
    int codigo;
    cin >> codigo;
    
    try {
        Producto* producto = prodC->getProducto(codigo);
        if (!producto) {
            throw std::invalid_argument("El producto con el código proporcionado no existe.");
        }
        Vendedor* vendedor = producto->getVendedor();
        //se "muestra" el producto
        limpiarTerminal();
        imprimirTitulo("Producto");
        cout << "Nombre: " << producto->getNombre() << endl;
        cout << "Stock: " << producto->getStock()<< endl;
        cout << "Precio: " << producto->getPrecio() << endl;
        cout << "Descripción: " << producto->getDescripcion() << endl;
        cout << "Categoría: " <<  categoriaToString(producto->getCategoria()) << endl;
        cout << "Vendedor: " <<  vendedor->getNickname() << endl;
    }
    catch ( const std::invalid_argument& e ){
        std::cerr << "Error: " << e.what() << std::endl;
    }

    
}

void crearPromocion(IUsuarioController* userC, IProductoController* prodC){
    imprimirTitulo("Crear Promocion");
    cout<<endl;

    set<string> vendedores = userC->obtenerNicknameVendedores();
    
    //el usuario elige la promocion
    cout << "Ingresar Nombre de la Promoción: ";
    string nombre;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nombre);
    
    //verifica que no exista una promocion con el mismo nombre
    if(prodC->getPromocion(nombre) != nullptr ) {
        cout << "Ya existe una promocion con el mismo nombre" << endl;
        return;
    }

    string fechaIngresada;
    Date fecha;
    cout << "Ingresar fecha en formato dd/mm/aaaa: ";
    try {
        getline(cin, fechaIngresada);
        fecha = convertirStringFecha(fechaIngresada);
    }
    catch (const invalid_argument& e) {
        cerr << "La fecha ingresada es invalida." << endl;
        return;
    }

    cout << "Ingresar la Descripción de la Promoción: ";
    string descripcion;
    getline(cin, descripcion);

    cout << "Ingresar el Descuento de la Promocion: ";
    int descuento;
    cin >> descuento;

    //se crea la promocion
    prodC->crearPromocion(nombre, descuento, fecha, descripcion);

    limpiarTerminal();
    imprimirTitulo("Seleccionar Vendedor");
    cout<<endl;
    //listo los nick del vendedor aka obtener
    for(string nickname : vendedores){
        cout << nickname << endl;
    }
    cout<<endl;
    //el usuario elige el vendedor
    cout << "Ingresar Nickname del Vendedor: ";
    string vendedor;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, vendedor);
    
    //se selecciona el vendedor y lo asocia a la promocion
    prodC->seleccionarVendedorPromocion(vendedor);

    int codigo;
    do{
        // El sistema lista el codigo y el nombre de todos los productos discponibles asociados al vendedor seleccionado
        limpiarTerminal();
        imprimirTitulo("Seleccionar Productos");
        cout<<endl;
        //lista todos los productos no pertenecientes a una promo vigente
        for (pair<int, Producto*> prod: userC->obtenerProductos(vendedor)) {
            bool pertenece = false;
            for(Promocion* promo: prodC->listarPromocionesVigentes()){//promo va viendo cada promocion
                for(Producto* prodPromo: promo->getProductosPromocion()){
                    if(prod.second == prodPromo){
                        pertenece = true;
                        break;
                    }
                }
                if(pertenece) break;
            }
            if(!pertenece){
                cout << prod.second->toString() << endl;
            }
        }

        //el usuario elige el producto por su codigo
        cout << "Ingresar el Código del Producto (ingresar -1 para finalizar): ";
        cin >> codigo;
        //se selecciona el producto indicado por el usuario
        prodC->seleccionarProducto(codigo);
        //si el producto no esta en promocion vigente
        bool existe = false;
        for(Promocion* promo: prodC->listarPromocionesVigentes()){//promo va viendo cada promocion
            for(Producto* prod: promo->getProductosPromocion()){
                if(prod->getCodigo() == codigo){
                    existe = true;
                    break;
                }
            }
            if(existe) break;
        }

        if(!existe && codigo != -1){
            cout << "Ingresar la Cantidad Mínima del Producto: ";
            int cantMin;
            cin >> cantMin;
            if (cantMin > 0)
                prodC->agregarProducto(cantMin);
            else {
                cout << "Cantidad invalida" << endl;
                return;
            }
        }

    }while (codigo != -1);
    prodC->altaPromocion();
}

void consultarPromocion(IProductoController* prodcont){
    string opcionConsultarPromo;
    do {
        limpiarTerminal();
        cout << endl;
        imprimirTitulo("Consultar Promocion");
        cout << "Ingrese el nombre de una Promoción:" << endl;
        cout << endl;
        
        for (Promocion* promo: prodcont->listarPromocionesVigentes()) {
            cout << promo->toString() << endl;
            cout << endl;
        }

        cout << endl;
        cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
        cout << "┃  0 -  BACK                                                     ┃" << endl;
        cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

        cout << " ➤ ";
        getline(cin, opcionConsultarPromo);

        //nombre de promocion seleccionada es valida
        if (opcionConsultarPromo != "0" && prodcont->getPromocion(opcionConsultarPromo) != NULL){
            Promocion* promoSel = prodcont->getPromocion(opcionConsultarPromo);
            limpiarTerminal();
            imprimirTitulo(opcionConsultarPromo);
            cout << "Vendedor: " << promoSel->getNicknameVendedor() << endl;
            cout << "Descripción: " << promoSel->getDescripcion() << endl;
            cout << "Descuento de: " << promoSel->getDescuento() << "%" << endl;
            cout << "Válido hasta: " << promoSel->getFechaVencimiento().toString() << endl;
            cout << endl;
            cout << "Productos: " << endl;
            cout << endl;
            for(Producto* prod : promoSel->getProductosPromocion()) {
                cout << prod->toString() << endl;
                cout << "Cantidad necesaria: " << promoSel->getCantMinima(prod) << endl;
                cout << endl; 
            }
            enterParaContinuar();
        }
    } while(opcionConsultarPromo != "0");
}

void realizarCompra( IUsuarioController *uc, IProductoController * pc, ICompraController * cc){
    limpiarTerminal();
    imprimirTitulo("Realizar Compra");

    cout << "   Seleccione un cliente por nickname :" << endl;

    //Listar nicknames de usuarios
    map<string, Cliente*>  nicknames = uc->getClientes();         
    for (map<string, Cliente*>::iterator it = nicknames.begin(); it != nicknames.end(); ++it) {
        string nickname = it->first;
        cout << "     " << nickname << "\n";
    }   

    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃  0 - BACK                                                      ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

    string nicknameSeleccionado;
    cin.ignore();
    getline(cin, nicknameSeleccionado);
    
    if (nicknameSeleccionado != "0" && uc->getUsuario( nicknameSeleccionado) == nullptr){
        std::cerr << "Error: El cliente ingresado no existe." << std::endl;
        return;
    }
    //back
    if (nicknameSeleccionado == "0") {
        return;
    }

    cc->seleccionarCliente(nicknameSeleccionado);

    cc->iniciarCompra();

    limpiarTerminal();
    imprimirTitulo("Realizar Compra");
    cout << "   Productos disponibles: " << endl;

    //Listar productos disponibles
    for ( Producto * producto : pc->listarProductos()){
        if(producto->getStock() > 0){
            cout << producto->getCodigo() << ". "
            << "Nombre: " << producto->getNombre()
            << ", Stock: " << producto->getStock()
            << ", Precio: " << producto->getPrecio() <<endl
            << "Descripción: " << producto->getDescripcion() <<endl
            << "Categoría: " <<  categoriaToString(producto->getCategoria()) << endl;
            cout << "________________________________" << endl;
        }
    }

    cout<<endl;
    imprimirTitulo("¿Desea agregar productos a la compra?");
    cout << "   1 - Si" << endl;
    cout << "   2 - No" << endl;
    cout << " ➤ ";

    int agregarCompra = 1;
    cin >> agregarCompra;   

    while (agregarCompra != 2) {
        int codigo, cantidad;
        limpiarTerminal();
        imprimirTitulo("Agregar producto a la compra");
        cout << "   Productos disponibles:" << endl;

        for (Producto* producto : pc->listarProductos()) {
            //evalua si hay stock para ver si es un producto disponible
            if(producto->getStock() > 0) {
                cout << producto->getCodigo() << ". "
                << "Nombre: " << producto->getNombre()
                << ", Stock: " << producto->getStock()
                << ", Precio: " << producto->getPrecio() <<endl
                << "Descripción: " << producto->getDescripcion() <<endl
                << "Categoría: " <<  categoriaToString(producto->getCategoria()) << endl;
                cout << "________________________________" << endl;
            }
        }

        cout<<endl;
        cout << "Ingrese el código del producto"<<endl;
        cout << " ➤ ";
        cin >> codigo;

        limpiarTerminal();
        imprimirTitulo("Agregar producto a la compra");
        cout << "   Ingrese la cantidad del producto:" << endl;
        cout << " ➤ ";
        cin >> cantidad;

        Producto* producto = pc->getProducto(codigo);
        if (producto == nullptr){
            std::cout << "Producto no encontrado con el código: " << codigo << std::endl;
            enterParaContinuar();
            continue;
        }

        if (cc->getCompraActual()->productoPertenece(producto)) {
            cout << "No se puede agregar un producto más de una vez" << endl;
            enterParaContinuar();
            continue;
        }


        if (cantidad > producto->getStock()) {
            cout << "No hay stock suficiente" << endl;
            enterParaContinuar();
            continue;
        }

       
        cc->agregarProducto(codigo, cantidad);

        limpiarTerminal();
        imprimirTitulo(" ¿Desea agregar productos a la compra?");
        cout << "   1 - Si" << endl;
        cout << "   2 - No" << endl;
        cout << " ➤ ";
        cin >> agregarCompra;
    }

    int confirmar = 1;
    limpiarTerminal();
    imprimirTitulo("Detalles de la Compra");
    //Mostrar detalles compra
    cc->aplicarDescuento();

    Compra* compraActual = cc->getCompraActual();
    float montoFinal = compraActual->getMontoFinal();
    Date fechaCompra = compraActual->getFechaCompra();
    std::string fecha = fechaCompra.toString();

    cout << endl;
    cout << "Fecha de compra: " << fecha << endl;
    cout << "Monto Final: " << montoFinal << endl;

    std::set<Envio*> envios = compraActual->getEnvios();

    cout << "Datos productos: " << endl;

    for (Envio * envio : envios){
        envio->getProducto()->imprimirDatosProducto();
        int cantProd = envio->getCantProd();
        std::cout<< "Cantidad: " << cantProd << endl;
    }

    imprimirTitulo(" ¿Desea confirmar la compra?");
    cout << "   1 - Si" << endl;
    cout << "   2 - No" << endl;
    cout << " ➤ ";
    cin >> confirmar;

    if (confirmar == 1){
        cc->registrarCompra();
    }
    else {
        cc->cancelarCompra();
    }
}

void dejarComentario( IUsuarioController* uc, IProductoController* pc){
    //cin.ignore(numeric_limits<streamsize>::max(), '\n');
    limpiarTerminal();
    imprimirTitulo("Dejar Comentario");
    cout << "   Seleccione un usuario por nickaname:" << endl;

    // Listar nicknames de usuarios
    set<string> nicknames = uc->listarNicknames();      
    for (const string& nickname : nicknames) {
        cout <<"      " <<nickname << "\n";
    }                                                                                  
    cout<<endl;
    cout << " ➤ ";
    string nickname;
    cin.ignore();
    getline(cin, nickname);


    // Usuario Controller recuerda el usuario seleccionado
    uc->seleccionarUsuario(nickname);


    limpiarTerminal();
    imprimirTitulo("Dejar Comentario");
    cout << "   Seleccione un producto por codigo:" << endl;

    // Listar productos disponibles
    set<Producto*> productos = pc->listarProductos();
    for (Producto * producto : productos) {
        cout << "      " << producto->getCodigo() << ". " << producto->getNombre() << "\n";
    }

    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃  0 - BACK                                                      ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

        
    // El Administrador selecciona un producto
    int codigoSeleccionado;
    cin >> codigoSeleccionado;

    // Obtener el producto seleccionado
    Producto * productoSeleccionado = pc->getProducto(codigoSeleccionado);
    if(productoSeleccionado == nullptr){
        cout<<"Producto Inválido"<<endl;
        return;
    }

    int opcionComentario = -1;
    limpiarTerminal();
    imprimirTitulo("Dejar Comentario");
    cout << "   1 - Nuevo Comentario" << endl;
    cout << "   2 - Responder a Comentario" << endl;
    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃  0 - BACK                                                       ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;
    cout << " ➤ ";
    cin >> opcionComentario;

    switch (opcionComentario) {
        case 1: {
            // Nuevo Comentario
            limpiarTerminal();
            string comentarioTexto;
            imprimirTitulo("Dejar Comentario");
            cout << "       Ingrese su comentario:" << endl;
            cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
            cout << "┃  0 - BACK                                                      ┃" << endl;
            cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

            cin.ignore();
            getline(cin, comentarioTexto);
            uc->altaComentarioNuevo(comentarioTexto, productoSeleccionado);
            break;
        }
        case 2: {
            // Responder a un Comentario

            limpiarTerminal();
            string texto;
            imprimirTitulo("Dejar Comentario");
            cout << "       Seleccione un comentario por ID :" << endl;
            cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
            cout << "┃  0 - BACK                                                      ┃" << endl;
            cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;
              
            map<int, Comentario*> comentarios = uc->listarComentariosProducto(productoSeleccionado);
            for (const std::pair<const int, Comentario*> comentarioPair : comentarios) {
                Comentario* comentario = comentarioPair.second;
                std::cout << comentario->getId() << ". " << comentario->getTexto() << "\n";
            }

            // El Administrador selecciona un comentario
            int indiceComentario;
            cin >> indiceComentario;

            // Encuentra el comentario seleccionado por el ID
            std::map<int, Comentario*>::iterator it = comentarios.find(indiceComentario);
            Comentario * comentarioSeleccionado = it->second;

            // Usuario Controller recuerda el comentario seleccionado
            uc->seleccionarComentario(comentarioSeleccionado);
                

            limpiarTerminal();
            imprimirTitulo("Dejar Comentario");
            cout << "       Ingrese su respuesta:" << endl;
            cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
            cout << "┃  0 - BACK                                                      ┃" << endl;
            cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

            string textoRespuesta;
            cin.ignore();
            getline(cin, textoRespuesta);

            uc->altaComentarioRespuesta(textoRespuesta);    

            break;
        }
    }        

}

void eliminarComentario( IUsuarioController * uc) {
    //cin.ignore(numeric_limits<streamsize>::max(), '\n');
    limpiarTerminal();
    imprimirTitulo("Eliminar Comentario");
    cout << "   Seleccione un usuario por nickname:" << endl;
     // Listar nicknames de usuarios
    set<string> nicknames = uc->listarNicknames();      
    for (const string& nickname : nicknames) {
        cout <<"      "<<nickname << "\n";
    }
    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃  0 - BACK                                                      ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;
                                                                                  
    string nickname;
    cout << " ➤ ";
    cin.ignore();
    getline(cin, nickname);

    //fix para el back y precondicion de usuario valido
    if (nickname == "0" || uc->getUsuario(nickname) == nullptr) {
        return;
    }

    // Usuario Controller recuerda el usuario seleccionado
    uc->seleccionarUsuario(nickname);

    limpiarTerminal();
    imprimirTitulo("Eliminar Comentario");
    cout << "   Seleccione un comentario por numero:" << endl;
    map<int, Comentario*> comentarios = uc->listarComentariosUsuario( );
    for (const std::pair<const int, Comentario*> comentarioPair : comentarios) {
        std::cout << comentarioPair.first << ". " << comentarioPair.second->getTexto() << "\n";
    }
    cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
    cout << "┃  0 - BACK                                                      ┃" << endl;
    cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

    // El Administrador selecciona un comentario
    int indiceComentario;
    cout << " ➤ ";
    cin >> indiceComentario;

    //comentario valido
    if (uc->getComentario(uc->getUsuario(nickname), indiceComentario) == nullptr) {
        return;
    }
    //fix para el back
    if(indiceComentario == 0) {
        return;
    }

    // Encuentra el comentario seleccionado por el ID
    map<int, Comentario*>::iterator it = comentarios.find(indiceComentario);
    Comentario* comentarioSeleccionado = it->second;


    // Usuario Controller recuerda el comentario seleccionado
    uc->seleccionarComentario(comentarioSeleccionado);
    
    // Usuario Controller elimina el comentario seleccionado
    uc->eliminarComentario();

}

void enviarProducto(IUsuarioController* UController, IProductoController* PController, ICompraController* CController){
    
    imprimirTitulo("Enviar Producto");
    cout<<"   Seleccione un Vendedor:"<<endl;

    //LISTAR VENDEDORES
    set<string> vendedores = UController->obtenerNicknameVendedores();
    for (string ven : vendedores)
        cout <<"      "<<ven << endl;
    
    //SELECCIONAR VENDEDOR
    string nickname;
    cout << "Ingrese el nickname del vendedor que desea seleccionar: "<<endl;
    cout << " ➤ ";
    cin >> nickname;
    Vendedor* v = UController->getVendedor(nickname);

    limpiarTerminal();
    imprimirTitulo("Productos No Enviados");

    //LISTAR NO ENVIADOS
    set<Producto*> noEnviados = v->getNoEnviados();
    for(Producto* p : noEnviados){
        cout << p->toString() << endl;
    }

    //SELECCIONAR PRODUCTO
    cout << "Ingrese el codigo del producto que desea seleccionar: " << endl;
    int codigo;
    cout << " ➤ ";
    cin >> codigo;
    Producto* prod = PController->getProducto(codigo);

    limpiarTerminal();
    imprimirTitulo("Compras Asociadas");
    cout<<endl;

    //LISTAR COMPRAS
    set<Compra*> compras = CController->getComprasProd(prod);
    vector<Compra*> aux(compras.size());
    int i = 1;
    for(Compra* c : compras){
        cout << i << ". Comprador: " << c->getComprador()->getNickname() << endl;
        cout << "Fecha de compra: " << c->getFechaCompra().toString() << endl;
        cout << endl;
        aux[i-1] = c;
        i++;
    }

    //SELECCIONAR PAR
    cout << "Introduzca el numero de la compra que desea seleccionar: "<<endl;
    cout << " ➤ ";
    cin >> i;

    //MARCAR COMO ENVIADO
    Compra* compra = aux[i-1];
    set<Envio*> envios = compra->getEnvios();
    for (Envio* e : envios)
        if (e->getProducto() == prod)
            e->setEnviado(true);
}

void expedienteUsuario(IUsuarioController* UController, IProductoController* PController, ICompraController* cc){
    string nickSel;

    do {
        limpiarTerminal();
        cout << endl;
        imprimirTitulo("Expediente de Usuario");
        cout << "Seleccione un usuario:" << endl;
        cout << endl;

        cout << "Usuarios:" << endl;
        cout << endl;
        for(string nick: UController->listarNicknames()) { //lista los nicknames
            cout << nick << endl;
        }

        cout << endl;
        cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << endl;
        cout << "┃  0 -  BACK                                                     ┃" << endl;
        cout << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << endl;

        cout << " ➤ ";
        getline(cin, nickSel);

        if (nickSel == "0"){
            return;
        }
        Usuario * usuario = UController->getUsuario(nickSel);

        if (usuario != NULL) { // si existe el usuario
            limpiarTerminal();
            imprimirTitulo(nickSel);
            cout << "Fecha de Nacimiento: "<< usuario->getFechaNacimiento().toString() << endl;

            cout << endl;
            if (UController->getVendedor(nickSel) != NULL) { // si es vendedor
                cout << "Promociones vigentes del vendedor:" << endl;
                cout << endl;
                
                for(Promocion* promo : PController->listarPromocionesVigentes()) {
                    if (promo->getNicknameVendedor() == nickSel) 
                        cout << promo->toString() << endl;
                }

                cout << "Productos del vendedor:" << endl;
                cout << endl;
                
                for(const pair<int, Producto*> prod : UController->getVendedor(nickSel)->getProductos()) {
                    cout << prod.second->toString() << endl;
                }
                
            } else { // si es cliente
                cout << "Compras del cliente:" << endl;
                cout << endl;
                for(Compra* compra : UController->getCliente(nickSel)->getCompras()) {
                        cout << "Fecha de compra: " << compra->getFechaCompra().toString() << endl;
                        cout << "Monto final: " << compra->getMontoFinal() << endl;
                        cout << endl;
                        cout << "Productos: " << endl;
                        for(Producto* prod : compra->getProductosCompra()) {
                            cout << prod->toString() << endl;
                        }
                        cout << endl;
                        cout << "________________________________" << endl;
                }
            }
            cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
            enterParaContinuar();
        }
    } while (nickSel != "0");
}

void suscribirseNotificaciones(ISuscripcionController* SController, IUsuarioController* UController){
    imprimirTitulo("Suscribirse a Notificaciones");
    
    //LISTAR CLIENTES
    cout<<"   Clientes:"<<endl;
    map<string, Cliente*> clientes = UController->getClientes();
    for (pair<string, Cliente*> c : clientes)
        cout << "      "<<c.first << endl;

    cout << endl;

    //SELECCIONAR CLIENTE
    cout << "Introduzca nickname: "<<endl;
    string nickname;
    cout << " ➤ ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nickname);
    Cliente* c = UController->getCliente(nickname);
    
    limpiarTerminal();
    //LISTAR VENDEDORES A LOS Q NO ESTA SUSCRITO
    imprimirTitulo("Usted No Esta Suscripto a:");
    set<string> noSus = SController->getNoSuscriptos(c);
    for (string ns : noSus)
        cout << ns << endl;
    
    //INDICAR SUSCRIPCIONES
    cout<<"Indique a los vendedores a los que desea suscribirse"<<endl;
    set<string> vendedores;
    string v = "";
    while (v != "-1"){
        cout << "Para terminar la seleccion ingrese -1" << endl;
        cout << " ➤ ";
        getline(cin, v);
        if (v != "-1" && UController->getVendedor(v) != nullptr)
            vendedores.insert(v);
    }

    //AGREGAR SUSCRIPCIONES
    SController->agregarSuscripciones(vendedores, c);
}

void consultaNotificaciones(ISuscripcionController* SController, IUsuarioController* UController){
    imprimirTitulo("Consultar Notificaciones");
    
    //LISTAR CLIENTES
    cout<<"Clientes:"<<endl;
    map<string, Cliente*> clientes = UController->getClientes();
    for (pair<string, Cliente*> c : clientes)
        cout << c.first << endl;

    //SELECCIONAR CLIENTE
    cout << "Introduzca nickname: "<<endl;
    string nickname;
    cout << " ➤ ";
    cin.ignore();
    getline(cin, nickname);
    Cliente* c = UController->getCliente(nickname);

    limpiarTerminal();
    //LISTAR NOTIFICACIONES
    imprimirTitulo("Notificaciones");
    set<Notificacion*> notificaciones = SController->listarNotificaciones(c);
    for (Notificacion* n : notificaciones)
        cout << n->toString() << endl;

    //ELIMINAR NOTIFICACIONES
    SController->eliminarNotificaciones(c);
}

void eliminarSuscripciones(ISuscripcionController* SController, IUsuarioController* UController){
    imprimirTitulo("Eliminar Suscripciones");
    
    //LISTAR CLIENTES
    cout<<"   Clientes:"<<endl;
    map<string, Cliente*> clientes = UController->getClientes();
    for (pair<string, Cliente*> c : clientes)
        cout <<"      "<<c.first << endl;
    
    //SELECCIONAR CLIENTE
    cout << "Introduzca nickname: "<<endl;
    string nickname;
    cout << " ➤ ";
    cin.ignore();
    getline(cin, nickname);
    Cliente* c = UController->getCliente(nickname);

    //LISTAR VENDEDORES A LOS Q NO ESTA SUSCRITO
    limpiarTerminal();
    imprimirTitulo("Usted Esta Suscripto a");
    set<string> susana = SController->listarVendedoresSuscrito(c);
    for (string s : susana)
        cout << "   "<<s << endl;

    //SELECCIONAR DESUSCRIPCIONES
    cout<<"Indique a los vendedores a los que desea desuscribirse"<<endl;
    set<string> vendedores;
    string v = "";
    while (v != "-1"){
        cout << "Para terminar la seleccion ingrese -1" << endl;
        cout << " ➤ ";
        getline(cin, v);
        if (v != "-1" && UController->getVendedor(v) != nullptr)
            vendedores.insert(v);
    }

    //ELIMINAR SUSCRIPCIONES
    SController->eliminarSuscripciones(vendedores, c);
}

// TODO
void cargarDatos(IUsuarioController* uc, IProductoController* pc, ICompraController* cc, IFechaController* fc){
    //creacion de usuarios

    //US1
    uc->ingresarDatosUsuario(DTUsuario("ana23", Date(15,5,1988),"qwer1234"));
    uc->crearVendedor("212345678001");

    //US2
    uc->ingresarDatosUsuario(DTUsuario("carlos78", Date(18,6,1986),"asdfghj"));
    uc->crearVendedor("356789012345");

    //US3
    uc->ingresarDatosUsuario(DTUsuario("diegom", Date(28,7,1993),"zxcvbn"));
    uc->crearVendedor("190123456789");

    //US4
    uc->ingresarDatosUsuario(DTUsuario("juan87", Date(20,10,1992),"1qaz2wsx"));
    uc->crearCliente(DTDireccion("Av. 18 de Julio", 456), "Melo");

    //US5
    uc->ingresarDatosUsuario(DTUsuario("laura", Date(22,9,1979),"3edc4rfv"));
    uc->crearCliente(DTDireccion("Rondeau", 1617), "Montevideo");

    //US6
    uc->ingresarDatosUsuario(DTUsuario("maria01", Date(25,3,1985),"5tgb6yhn"));
    uc->crearVendedor("321098765432");

    //US7
    uc->ingresarDatosUsuario(DTUsuario("natalia", Date(14,4,1982),"poiuyt"));
    uc->crearCliente(DTDireccion("Paysandú", 2021), "Salto");

    //US8
    uc->ingresarDatosUsuario(DTUsuario("pablo10", Date(30,11,1995),"lkjhgv"));
    uc->crearCliente(DTDireccion("Av. Rivera", 1819), "Mercedes");

    //US9
    uc->ingresarDatosUsuario(DTUsuario("roberto", Date(12,8,1990),"mnbvcx"));
    uc->crearCliente(DTDireccion("Av. Brasil", 1011), "Montevideo");

    //US10
    uc->ingresarDatosUsuario(DTUsuario("sofia25", Date(7,12,1983),"1234asdf"));
    uc->crearVendedor("445678901234");

    cout << "Creacion de usuarios check" << endl;

    //creacion de productos
    // Producto

    /*
    US1-ana23
    US2-carlos78
    US3-diegom
    US6-maria01
    US10-sofia25
    */

    // PR1
    pc->seleccionarVendedorProducto("carlos78");
    pc->crearProducto("Camiseta Azul", 50, 1400.00f, "Camiseta de poliéster, color azul", Categoria::Ropa);

    // PR2
    pc->seleccionarVendedorProducto("ana23");
    pc->crearProducto("Televisor LED", 30, 40500.00f, "Televisor LED 55 pulgadas", Categoria::Electrodomesticos);

    // PR3
    pc->seleccionarVendedorProducto("carlos78");
    pc->crearProducto("Chaqueta de Cuero", 20, 699.99f, "Chaqueta de cuero, color negro", Categoria::Ropa);

    // PR4
    pc->seleccionarVendedorProducto("ana23");
    pc->crearProducto("Microondas Digital", 15, 1199.99f, "Microondas digital, 30L", Categoria::Electrodomesticos);

    // PR5
    pc->seleccionarVendedorProducto("diegom");
    pc->crearProducto("Luz LED", 40, 599.99f, "Luz Bluetooth LED", Categoria::Otros);

    // PR6
    pc->seleccionarVendedorProducto("carlos78");
    pc->crearProducto("Pantalones Vaqueros", 25, 60.00f, "Pantalones vaqueros, talla 32", Categoria::Ropa);

    // PR7
    pc->seleccionarVendedorProducto("diegom");
    pc->crearProducto("Auriculares Bluetooth", 35, 199.99f, "Auriculares bluetooth para celular", Categoria::Otros);

    // PR8
    pc->seleccionarVendedorProducto("ana23");
    pc->crearProducto("Refrigerador", 10, 15499.00f, "Refrigerador de doble puerta", Categoria::Electrodomesticos);

    // PR9
    pc->seleccionarVendedorProducto("ana23");
    pc->crearProducto("Cafetera", 50, 23000.00f, "Cafetera de goteo programable", Categoria::Electrodomesticos);

    // PR10
    pc->seleccionarVendedorProducto("carlos78");
    pc->crearProducto("Zapatillas Deportivas", 20, 5500.00f, "Zapatillas para correr, talla 42", Categoria::Ropa);

    // PR11
    pc->seleccionarVendedorProducto("carlos78");
    pc->crearProducto("Mochila", 30, 9000.00f, "Mochila de viaje, 40L", Categoria::Otros);

    // PR12
    pc->seleccionarVendedorProducto("diegom");
    pc->crearProducto("Plancha de Ropa", 25, 2534.00f, "Plancha a vapor, 1500W", Categoria::Electrodomesticos);

    // PR13
    pc->seleccionarVendedorProducto("sofia25");
    pc->crearProducto("Gorra", 50, 200.00f, "Gorra para deportes, color rojo", Categoria::Ropa);

    // PR14
    pc->seleccionarVendedorProducto("diegom");
    pc->crearProducto("Tablet", 15, 15000.00f, "Tablet Android de 10 pulgadas", Categoria::Electrodomesticos);

    // PR15
    pc->seleccionarVendedorProducto("sofia25");
    pc->crearProducto("Reloj de Pared", 20, 150.50f, "Reloj de pared vintage", Categoria::Otros);

    cout << "Creacion de productos check" << endl;

    //creacion de promociones
    //PM1
    pc->crearPromocion("Casa nueva", 30, Date(25,10,2024), "Para que puedas ahorrar en la casa nueva");
    pc->seleccionarVendedorPromocion("ana23");

    pc->seleccionarProducto(2);
    pc->agregarProducto(1);
    pc->seleccionarProducto(4);
    pc->agregarProducto(1);
    pc->seleccionarProducto(8);
    pc->agregarProducto(1);
    pc->altaPromocion();

    //PM2
    pc->crearPromocion("Fiesta", 20, Date(26,10,2024), "Para que no te quedes sin ropa para las fiestas");
    pc->seleccionarVendedorPromocion("carlos78"); //2

    pc->seleccionarProducto(3);
    pc->agregarProducto(2);
    pc->seleccionarProducto(6);
    pc->agregarProducto(3);
    pc->altaPromocion();

    //PM3
    pc->crearPromocion("Domotica", 10, Date(26,10,2024), "Para modernizar tu casa");
    pc->seleccionarVendedorPromocion("diegom");

    pc->seleccionarProducto(5);
    pc->agregarProducto(2);
    pc->altaPromocion();

    //PM4
    pc->crearPromocion("Liquidacion", 10, Date(26,3,2024), "Hasta agotar stock");
    pc->seleccionarVendedorPromocion("diegom");

    pc->seleccionarProducto(14);
    pc->agregarProducto(1);
    pc->altaPromocion();

    cout << "Creacion de promociones check" << endl;

    //creacion de compras
    // Compras 

    // Asumiendo que existe un objeto pc que maneja los productos y una función getProducto(int codigo) que devuelve el objeto Producto*

    // Compra CO1
    cc->seleccionarCliente("juan87");
    fc->setFechaActual(Date(1, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(2, 2);  // PR2
    cc->setEnviadoProd(pc->getProducto(2), true); // Enviado

    cc->agregarProducto(4, 1);  // PR4
    cc->setEnviadoProd(pc->getProducto(4), false); // No enviado

    cc->agregarProducto(8, 1);  // PR8
    cc->setEnviadoProd(pc->getProducto(8), false); // No enviado
    cc->aplicarDescuento();
    cc->registrarCompra();      // Registrar compra CO1

    // Compra CO2
    cc->seleccionarCliente("juan87");
    fc->setFechaActual(Date(1, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(5, 1);  // PR5
    cc->setEnviadoProd(pc->getProducto(5), true); // Enviado

    cc->aplicarDescuento();
    cc->registrarCompra();      // Registrar compra CO2

    // Compra CO3
    cc->seleccionarCliente("laura");
    fc->setFechaActual(Date(15, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(14, 10); // PR14
    cc->setEnviadoProd(pc->getProducto(14), true); // Enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO3

    // Compra CO4
    cc->seleccionarCliente("natalia");
    fc->setFechaActual(Date(25, 4, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(11, 1);  // PR11
    cc->setEnviadoProd(pc->getProducto(11), true); // Enviado

    cc->agregarProducto(12, 1);  // PR12
    cc->setEnviadoProd(pc->getProducto(12), true); // Enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO4

    // Compra CO5
    cc->seleccionarCliente("juan87");
    fc->setFechaActual(Date(20, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(13, 1);  // PR13
    cc->setEnviadoProd(pc->getProducto(13), true); // Enviado

    cc->agregarProducto(6, 3);   // PR6
    cc->setEnviadoProd(pc->getProducto(6), false); // No enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO5

    // Compra CO6
    cc->seleccionarCliente("laura");
    fc->setFechaActual(Date(12, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(1, 2);   // PR1
    cc->setEnviadoProd(pc->getProducto(1), true); // Enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO6

    // Compra CO7
    cc->seleccionarCliente("natalia");
    fc->setFechaActual(Date(13, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(12, 3);  // PR12
    cc->setEnviadoProd(pc->getProducto(12), true); // Enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO7

    // Compra CO8
    cc->seleccionarCliente("pablo10");
    fc->setFechaActual(Date(14, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(4, 1);   // PR4
    cc->setEnviadoProd(pc->getProducto(4), false); // No enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO8

    // Compra CO9
    cc->seleccionarCliente("roberto");
    fc->setFechaActual(Date(15, 5, 2024));
    cc->iniciarCompra();

    cc->agregarProducto(5, 5);   // PR5
    cc->setEnviadoProd(pc->getProducto(5), false); // No enviado

    cc->aplicarDescuento();
    cc->registrarCompra();       // Registrar compra CO9

    cout << "Creacion de compras check" << endl;

 
    //creacion de comentarios

    //----------------------------------------------------1
    fc->setFechaActual(Date(1,6,2024));
    uc->seleccionarUsuario("juan87");
    Producto* productoSeleccionado = pc->getProducto(1);

    uc->altaComentarioNuevo("¿La camiseta azul esta disponible en talla M?", productoSeleccionado);

    //----------------------------------------------------2
    fc->setFechaActual(Date(1,6,2024));
    uc->seleccionarUsuario("carlos78");
    productoSeleccionado = pc->getProducto(1);

    map<int, Comentario*> comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    map<int, Comentario*>::iterator it = comentarios.find(1);
    Comentario* comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, tenemos la camiseta azul en talla M.");
    
    //----------------------------------------------------3
    fc->setFechaActual(Date(2,6,2024));
    uc->seleccionarUsuario("laura");
    productoSeleccionado = pc->getProducto(1);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(2);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Es de buen material? Me preocupa la durabilidad.");
    
    //----------------------------------------------------4
    fc->setFechaActual(Date(2,6,2024));
    uc->seleccionarUsuario("juan87");
    productoSeleccionado = pc->getProducto(1);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(3);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("He comprado antes y la calidad es buena.");

    //----------------------------------------------------5
    fc->setFechaActual(Date(2,6,2024));
    uc->seleccionarUsuario("natalia");
    productoSeleccionado = pc->getProducto(1);

    uc->altaComentarioNuevo("¿Como es el ajuste? ¿Es ajustada o holgada?", productoSeleccionado);

    //----------------------------------------------------6
    fc->setFechaActual(Date(2,6,2024));
    uc->seleccionarUsuario("laura");
    productoSeleccionado = pc->getProducto(2);

    uc->altaComentarioNuevo("¿Cual es la resolucion del Televisor LED?", productoSeleccionado);

    //----------------------------------------------------7
    fc->setFechaActual(Date(2,6,2024));
    uc->seleccionarUsuario("ana23");
    productoSeleccionado = pc->getProducto(2);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(6);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("El televisor LED tiene una resolucion de 4K UHD.");

    //----------------------------------------------------8
    fc->setFechaActual(Date(3,6,2024));
    uc->seleccionarUsuario("pablo10");
    productoSeleccionado = pc->getProducto(2);

    uc->altaComentarioNuevo("¿Tiene soporte para HDR10?", productoSeleccionado);

    //----------------------------------------------------9
    fc->setFechaActual(Date(3,6,2024));
    uc->seleccionarUsuario("ana23");
    productoSeleccionado = pc->getProducto(2);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(8);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, soporta HDR10.");

    //----------------------------------------------------10
    fc->setFechaActual(Date(3,6,2024));
    uc->seleccionarUsuario("natalia");
    productoSeleccionado = pc->getProducto(3);

    uc->altaComentarioNuevo("¿La chaqueta de cuero es resistente al agua?", productoSeleccionado);

    //----------------------------------------------------11
    fc->setFechaActual(Date(3,6,2024));
    uc->seleccionarUsuario("carlos78");
    productoSeleccionado = pc->getProducto(3);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(10);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("No, la chaqueta de cuero no es resistente al agua.");

    //----------------------------------------------------12
    fc->setFechaActual(Date(4,6,2024));
    uc->seleccionarUsuario("laura");
    productoSeleccionado = pc->getProducto(3);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(10);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Viene en otros colores?");

    //----------------------------------------------------13
    fc->setFechaActual(Date(4,6,2024));
    uc->seleccionarUsuario("carlos78");
    productoSeleccionado = pc->getProducto(3);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(12);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, tambien esta disponible en marron.");

    //----------------------------------------------------14
    fc->setFechaActual(Date(4,6,2024));
    uc->seleccionarUsuario("roberto");
    productoSeleccionado = pc->getProducto(3);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(10);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Es adecuada para climas frios?");

    //----------------------------------------------------15
    fc->setFechaActual(Date(4,6,2024));
    uc->seleccionarUsuario("pablo10");
    productoSeleccionado = pc->getProducto(4);

    uc->altaComentarioNuevo("¿El microondas digital tiene funcion de descongelacion rapida?", productoSeleccionado);

    //----------------------------------------------------16
    fc->setFechaActual(Date(4,6,2024));
    uc->seleccionarUsuario("ana23");
    productoSeleccionado = pc->getProducto(4);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(15);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, el microondas digital incluye una funcion de descongelacion rapida.");

    //----------------------------------------------------17
    fc->setFechaActual(Date(5,6,2024));
    uc->seleccionarUsuario("natalia");
    productoSeleccionado = pc->getProducto(4);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(15);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Cuantos niveles de potencia tiene?");

    //----------------------------------------------------18
    fc->setFechaActual(Date(5,6,2024));
    uc->seleccionarUsuario("ana23");
    productoSeleccionado = pc->getProducto(4);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(17);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Tiene 10 niveles de potencia.");

    //----------------------------------------------------19
    fc->setFechaActual(Date(5,6,2024));
    uc->seleccionarUsuario("roberto");
    productoSeleccionado = pc->getProducto(4);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(15);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Es facil de limpiar?");

    //----------------------------------------------------20
    fc->setFechaActual(Date(5,6,2024));
    uc->seleccionarUsuario("roberto");
    productoSeleccionado = pc->getProducto(5);

    uc->altaComentarioNuevo("¿La luz LED se puede controlar con una aplicacion movil?", productoSeleccionado);
    
    //----------------------------------------------------21
    fc->setFechaActual(Date(5,6,2024));
    uc->seleccionarUsuario("diegom");
    productoSeleccionado = pc->getProducto(5);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(20);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, la luz LED se puede controlar a traves de una aplicacion movil.");

    //----------------------------------------------------22
    fc->setFechaActual(Date(6,6,2024));
    uc->seleccionarUsuario("pablo10");
    productoSeleccionado = pc->getProducto(5);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(20);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Es compatible con Alexa o Google Home?");

    //----------------------------------------------------23
    fc->setFechaActual(Date(6,6,2024));
    uc->seleccionarUsuario("diegom");
    productoSeleccionado = pc->getProducto(5);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(22);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("Si, es compatible con ambos.");

    //----------------------------------------------------24
    fc->setFechaActual(Date(6,6,2024));
    uc->seleccionarUsuario("natalia");
    productoSeleccionado = pc->getProducto(5);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(20);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿Cuanto dura la bateria?");

    //----------------------------------------------------25
    fc->setFechaActual(Date(7,6,2024));
    uc->seleccionarUsuario("pablo10");
    productoSeleccionado = pc->getProducto(5);

    comentarios = uc->listarComentariosProducto(productoSeleccionado);
    // Encuentra el comentario seleccionado por el ID
    it = comentarios.find(20);
    comentarioSeleccionado = it->second;

    uc->seleccionarComentario(comentarioSeleccionado);
    uc->altaComentarioRespuesta("¿La aplicacion movil es facil de usar?");
    //---------------------------------------------------

    cout << "Creacion de comentarios check" << endl;
}

void cambiarFecha(IFechaController* fc) {
    limpiarTerminal();
    string fecha;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Ingresar fecha en formato dd/mm/aaaa: ";
    getline(cin, fecha);
    fc->setFechaActual(convertirStringFecha(fecha));

    cout << "Fecha modificada! " << endl;
}
