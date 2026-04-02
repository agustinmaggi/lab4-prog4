#ifndef USUARIO
#define USUARIO

#include <iostream>
#include "map"

#include "../datatypes/Date.h"
#include "../datatypes/DTUsuario.h"

using namespace std;

class Comentario;

class Usuario {
    protected:
        string nickname;
        Date fechaNacimiento;
        string contrasena;
        // <idComentario : int, Comentario : *Comentario>
        map<int, Comentario*> comentarios;
    public:

        Usuario(DTUsuario usuario);
        
        // Getters & Setters
        virtual void setNickname(string nickname);
        virtual string getNickname();
        virtual void setFechaNacimiento(Date fechaNacimiento);
        virtual Date getFechaNacimiento();
        virtual void setContrasena(string contrasena);

        // otras funciones
        const map<int, Comentario*>& getComentarios();
        Comentario* getComentario(int id);
        // Crea un link entre el usuario con el comentario pasado por referencia
        void crearLinkComentario(Comentario* comentario); 
        // Borra el link entre usuario con el comentario indicado por su id
        void eliminarLinkComentario(int idComentario);

        //destructor
        virtual ~Usuario();
};

#include "Comentario.h"

#endif