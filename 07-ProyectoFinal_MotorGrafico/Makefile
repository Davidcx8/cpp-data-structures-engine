# Proyecto final ITLA (Version para compilar en Windows [MinGW])
LIBS = -L. \
	   -L./lib \
      -lglew32\
	  -lglfw3 \
	  -lopengl32 \
	  -lgdi32

INCLUDES = -I./includes

SRC = motor_grafico/Texture2D.cpp \
	motor_grafico/ShaderProgram.cpp \
	motor_grafico/MeshInterface.cpp \
	motor_grafico/Mesh.cpp \
	motor_grafico/Camera.cpp \
	src/Elemento.cpp \
	src/Lista.cpp \
	src/main.cpp

OBJ = Texture2D.o \
	ShaderProgram.o \
	MeshInterface.o \
	Mesh.o \
	Camera.o \
	Elemento.o \
	Lista.o \
	main.o

WARNINGS=-w

FLAGS=-std=c++17 -m32

all:
	g++ -c $(SRC) $(INCLUDES) $(WARNINGS) $(FLAGS)
	g++ $(OBJ) $(LIBS) $(INCLUDES) -o main.exe $(WARNINGS) $(FLAGS)
