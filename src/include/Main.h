#ifndef MAIN
#define MAIN

#include <iostream>
#include <vector>
#include <tuple>
#include <set>
#include <map>
#include "Producto.h"
#include "../datatypes/Date.h"
#include "../datatypes/Categoria.h"
#include "../interfaces/IUsuarioController.h"
#include "../interfaces/IProductoController.h"
#include "../interfaces/ICompraController.h"
#include "../interfaces/ISuscripcionController.h"
#include "../interfaces/IFechaController.h"
#include "../fabrica/Fabrica.h"

// Muestra el menu principal del programa
void mostrarMenu(IFechaController* fc);

// Limpia la terminal. Equivale a un "clear" en bash
void limpiarTerminal();

// Borra todas las alocaciones de memoria dinamica del programa (heap)
void limpiarMemoria(Fabrica* fabrica, IUsuarioController* uc, IProductoController* pc, ICompraController* cc, IFechaController* fc, ISuscripcionController* sc);

void enterParaContinuar();

void imprimirTitulo(string titulo);

Date convertirStringFecha(string input);

// ############# 
// CASOS DE USO 
// ############# 


void altaUsuario(IUsuarioController* uc);


void listarUsuarios(IUsuarioController* uc);


void altaProducto(IUsuarioController* uc, IProductoController* pc);


void consultarProducto(IProductoController* pc);


void crearPromocion(IUsuarioController* uc, IProductoController* pc);


void consultarPromocion(IProductoController* pc);


void realizarCompra(IUsuarioController *uc, IProductoController* pc, ICompraController * cc);


void dejarComentario( IUsuarioController* uc, IProductoController* pc);


void eliminarComentario( IUsuarioController * uc) ;


void enviarProducto(IUsuarioController* uc, IProductoController* pc, ICompraController* cc);


void expedienteUsuario(IUsuarioController* uc, IProductoController* pc, ICompraController* cc);


void suscribirseNotificaciones(ISuscripcionController* sc, IUsuarioController* uc);


void consultaNotificaciones(ISuscripcionController* sc, IUsuarioController* uc);


void eliminarSuscripciones(ISuscripcionController* sc, IUsuarioController* uc);


void cargarDatos(IUsuarioController* uc, IProductoController* pc, ICompraController* cc, IFechaController* fc);


void cambiarFecha(IFechaController* fc);

#endif