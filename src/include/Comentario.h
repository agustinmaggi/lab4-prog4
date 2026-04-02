#ifndef COMENTARIO_H
#define COMENTARIO_H

#include <string>
#include <map>
#include <tuple>
#include "../datatypes/Date.h"
#include "../datatypes/DTComentario.h"

using namespace std;

class Producto;

class Comentario {
private:
    int id;
    string texto;
    Date fechaPublicado;
    Producto* producto;
    Comentario* origen;
    map<int, Comentario*> respuestas; // <id, Comentario*>
    string nickname;

public:
    // Constructor
    Comentario(int id, string texto, Date fecha, Producto* prod, Comentario* origen, string nicknameUsuario);
   
    // Getters
    string getNickname();
    Comentario* getOrigen();
    map<int, Comentario*> getRespuestas();
    tuple<int, string, Date, Producto*, string> getInfoComentario() const;
    Producto* getProducto();

    int getId();
    string getTexto();

    // Destructor
    void asociarRespuesta(Comentario* comentario);
    void eliminarLinkRespuesta(int id);
    
    void eliminarRespuestas();
    void eliminarComentario();

    ~Comentario();

};

#include "./Producto.h"

#endif
