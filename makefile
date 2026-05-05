okall: fecha.o dtSocio.o dtClase.o dtEntrenamiento.o dtSpinning.o socio.o clase.o entrenamiento.o spinning.o inscripcion.o main.o
	g++ fecha.o dtSocio.o dtClase.o dtEntrenamiento.o dtSpinning.o socio.o clase.o entrenamiento.o spinning.o inscripcion.o main.o -o programa

# Clases
socio.o: dtSocio.o
	g++ -c socio.cpp

clase.o: dtClase.o
	g++ -c clase.cpp

entrenamiento.o: clase.o dtEntrenamiento.o
	g++ -c entrenamiento.cpp

spinning.o: dtSpinning.o clase.o
	g++ -c spinning.cpp

inscripcion.o: socio.o clase.o
	g++ -c inscripcion.cpp

main.o: socio.o clase.o entrenamiento.o spinning.o inscripcion.o
	g++ -c main.cpp

# Data types

fecha.o:
	g++ -c "DataTypes/fecha.cpp"

dtSocio.o:
	g++ -c "DataTypes/dtSocio.cpp"

dtClase.o:
	g++ -c "DataTypes/dtClase.cpp"

dtEntrenamiento.o: dtClase.o
	g++ -c "DataTypes/dtEntrenamiento.cpp"

dtSpinning.o: dtClase.o
	g++ -c "DataTypes/dtSpinning.cpp"

clean:
	rm -f fecha.o dtSocio.o dtClase.o dtEntrenamiento.o dtSpinning.o socio.o clase.o entrenamiento.o spinning.o inscripcion.o main.o programa
	rm -f *.o *~ programa

run:
	make clean
	make
	clear
	./programa