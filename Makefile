lab4: main.o
	g++ build/*.o main.o -o lab4


main.o: main.cpp datatypes.o clases.o interfaces.o controllers.o fabrica.o
	g++ -c main.cpp -Wall

datatypes.o: src/datatypes/Date.h src/datatypes/Date.cpp src/datatypes/DTDireccion.h src/datatypes/DTDireccion.cpp src/datatypes/Categoria.h src/datatypes/DTProducto.h src/datatypes/DTProducto.cpp src/datatypes/DTUsuario.h src/datatypes/DTUsuario.cpp src/datatypes/DTPromo.h src/datatypes/DTPromo.cpp
	g++ -c src/datatypes/Date.cpp -o build/Date.o -Wall
	g++ -c src/datatypes/DTDireccion.cpp -o build/DTDireccion.o -Wall
	g++ -c src/datatypes/Categoria.h
	g++ -c src/datatypes/DTProducto.cpp -o build/DTProducto.o -Wall
	g++ -c src/datatypes/DTUsuario.cpp -o build/DTUsuario.o -Wall
	g++ -c src/datatypes/DTPromo.cpp -o build/DTPromo.o -Wall

clases.o: src/include/Compra.h src/cpp/Compra.cpp src/include/Producto.h src/cpp/Producto.cpp src/include/Cliente.h src/cpp/Cliente.cpp src/include/Vendedor.h src/cpp/Vendedor.cpp src/include/Promocion.h src/cpp/Promocion.cpp src/include/Comentario.h src/cpp/Comentario.cpp src/include/Compra.h src/cpp/Compra.cpp src/include/Envio.h src/cpp/Envio.cpp src/include/Notificacion.h src/cpp/Notificacion.cpp src/include/IObserver.h datatypes.o
	mkdir -p build/
	g++ -c src/cpp/Usuario.cpp -o build/Usuario.o -Wall
	g++ -c src/cpp/Producto.cpp -o build/Producto.o -Wall
	g++ -c src/cpp/Promocion.cpp -o build/Promocion.o -Wall
	g++ -c src/cpp/Comentario.cpp -o build/Comentario.o -Wall
	g++ -c src/cpp/Compra.cpp -o build/Compra.o -Wall
	g++ -c src/cpp/Envio.cpp -o build/Envio.o -Wall
	g++ -c src/cpp/Notificacion.cpp -o build/Notificacion.o -Wall
	g++ -c src/include/IObserver.h
	g++ -c src/cpp/Cliente.cpp -o build/Cliente.o -Wall
	g++ -c src/cpp/Vendedor.cpp -o build/Vendedor.o -Wall

interfaces.o: src/interfaces/*.h clases.o datatypes.o
	g++ -c -fPIC src/interfaces/*.h


controllers.o: src/controllers/UsuarioController.h src/controllers/UsuarioController.cpp interfaces.o clases.o datatypes.o src/controllers/FechaController.h src/controllers/FechaController.cpp src/controllers/CompraController.h src/controllers/CompraController.cpp src/controllers/ProductoController.h src/controllers/ProductoController.cpp  src/controllers/SuscripcionController.h src/controllers/SuscripcionController.cpp
	g++ -c -fPIC src/controllers/FechaController.cpp -o build/FechaController.o -Wall
	g++ -c -fPIC src/controllers/UsuarioController.cpp -o build/UsuarioController.o -Wall
	g++ -c -fPIC src/controllers/CompraController.cpp -o build/CompraController.o -Wall
	g++ -c -fPIC src/controllers/ProductoController.cpp -o build/ProductoController.o -Wall
	g++ -c -fPIC src/controllers/SuscripcionController.cpp -o build/SuscripcionController.o -Wall

fabrica.o: src/fabrica/Fabrica.h src/fabrica/Fabrica.cpp interfaces.o controllers.o clases.o datatypes.o
	g++ -c src/fabrica/Fabrica.cpp -o build/Fabrica.o

clean:
	-rm -f main.o
	-rm -f *.o
	-rm -f build/*.o
	-rm -f src/datatypes/*.o
	-rm -f src/datatypes/*.gch
	-rm -f src/include/*.gch
	-rm -f src/interfaces/*.gch
	-rm -f lab4
	
rebuild:
	make clean
	make
