// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include <fcntl.h>
#include <unistd.h>


#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "Socket.h"


//#include <iostream>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	//FIFO
	fd = -1;
	
	//MEMORIA COMPARTIDA BOT	
	datos = NULL; //Siempre inicializas el puntero datos 
	
//	//FIFO_2 servidor-ciente
//	fd_2 = -1;
//	
//	//FIFO_3 servidor-ciente
//	fd_3 = -1;	
	
	Init();
}

CMundo::~CMundo()
{
//	// Cerrar la FIFO
//	if (fd != -1)
//	{
//	close(fd);
//	}
	
	// Liberar la memoria compartida de la comunicacion con BOT
	if (datos != NULL)
	{
	munmap(datos, sizeof(DatosMemCompartida));//deshaces la proyeccion
	}
	
//	//Cerrar la FIFO_2 servidor-ciente
//	if (fd_2 != -1)
//	{
//		close(fd_2);
//		//unlink("tuberia_2");
//	}
//	
//	//Cerrar la FIFO_3 cliente-servidor
//	if (fd_3 != -1)
//	{
//		close(fd_3);
//		//unlink("tuberia_3");
//	}	
	
	//Conexion Socket de cliente a servidor
	socketServidor.Close();

	
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

//funcion global, usamos funciones de open gl incluidas en la libreria glut
//para pintar el nombre de los jugadores
void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();
		
	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{	
//Yo no actualizo movimientos en mundocliente  o realizo interacciones ahora todo sera gestionado del lado del servidor
//atraves del fifo 2
	
//############################# Comunicacion con BOT ####################################
	// Actualizar los datos que observará el robot
	// porque necesito saber el estado actual para poder actuar en funcion subir o bajar
	datos->esfera = esfera;
	datos->raqueta1 = jugador1;

	// Leer la acción del robot y controlar jugador 2
	if (datos->accion == 1)
	{
		//jugador2.velocidad.y = 4;
		OnKeyboardDown(0, 0, 1);
	}
	else if (datos->accion == -1)
	{
		//jugador2.velocidad.y = -4;
		OnKeyboardDown(0, 0, -1);
	}

////############################# READ FIFO 2 - RECIBIR COORDENADAS DE RAQUETAS Y ESFERAS ######################################
//	char cad_2[200];
//	int n = read(fd_2, cad_2, sizeof(cad_2)-1);
//	sscanf(cad_2,"%f %f %f %f %f %f %f %f %f %f %d %d", &esfera.centro.x,&esfera.centro.y,
//	&jugador1.x1,&jugador1.y1,&jugador1.x2,&jugador1.y2,
//	&jugador2.x1,&jugador2.y1,&jugador2.x2,&jugador2.y2, &puntos1, &puntos2);
	
//############################# CONEXION SOCKET DE CLIENTE A SERVIDOR - RECIBIR COORDENADAS DE RAQUETAS Y ESFERAS ######################################	
	//Despues de hacer conexion recibo datos
	char cad_2[200];
	int n = socketServidor.Receive(cad_2, sizeof(cad_2)-1);
	
	if (n > 0)
	{
	    cad_2[n] = '\0';
	    sscanf(cad_2,"%f %f %f %f %f %f %f %f %f %f %d %d",
		&esfera.centro.x,&esfera.centro.y,
		&jugador1.x1,&jugador1.y1,
		&jugador1.x2,&jugador1.y2,
		&jugador2.x1,&jugador2.y1,
		&jugador2.x2,&jugador2.y2,
		&puntos1,&puntos2);
	}

}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
	
	char cad_3[200]; //buffer FIFO3 //ENVIO POR SOCKET
	
	//printf("Tecla pulsada: %c\n", key);
	switch(key)
	{
	//jugador
	//Con el teclado le cambio la velocidad si quiero lo puedo hacer mas rapido o lento
	//Cliente 1
	case 's':
		//jugador1.velocidad.y=-4;
		sprintf(cad_3,"%c" , key); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3
		socketServidor.Send(cad_3,strlen(cad_3)); //ENVIO POR SOCKET
		
		//	close(fd_3);
		//	unlink("tuberia_3");

		break;
		
	case 'w':
		//jugador1.velocidad.y=4;
		sprintf(cad_3,"%c" , key); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3 
		socketServidor.Send(cad_3,strlen(cad_3)); //ENVIO POR SOCKET
		//	close(fd_3);
		//	unlink("tuberia_3");
		
		break;
	//Cliente2
		
	case 'l':
		//jugador2.velocidad.y=-4;
		sprintf(cad_3,"%c" , key); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3 
		socketServidor.Send(cad_3,strlen(cad_3)); //ENVIO POR SOCKET
		//	close(fd_3);
		//	unlink("tuberia_3");
		
		break;
		
	case 'o':
		//jugador2.velocidad.y=4;
		sprintf(cad_3,"%c" , key); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3 
		socketServidor.Send(cad_3,strlen(cad_3)); //ENVIO POR SOCKET
		//	close(fd_3);
		//	unlink("tuberia_3");
		
		break;
	}
	//bot	
    	if (y == 1){
    		unsigned char caracter_test_1='t';
		//jugador2.velocidad.y=-4;
		sprintf(cad_3,"%c" , caracter_test_1); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3 
		socketServidor.Send(cad_3,strlen(cad_3));
		//printf(cad_3,"%c" , caracter_test_1);
	}
    		
    	if (y ==-1){
    		unsigned char caracter_test_1='u';
		//jugador2.velocidad.y=4;
		sprintf(cad_3,"%c" , caracter_test_1); //FIFO3 
		//write(fd_3, cad_3, strlen(cad_3)); //FIFO3 
		socketServidor.Send(cad_3,strlen(cad_3));
		//printf(cad_3,"%c" , caracter_test_1);
	}
}

void CMundo::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
		
//############################# COMUNICACION CON BOT - PROYECCION DE MEMORIA O MEMORIA COMPARTIDA ######################################		
	// Crear el fichero de memoria compartida
	// importante guarda el nombre de memoria.dat porque bot utilizara el mismo archivo
	int fdMem = open("memoria.dat", O_RDWR | O_CREAT, 0666);

	if (fdMem == -1)
	{
		perror("Error al crear el fichero de memoria compartida");
		exit(1);
	}

	// Establecer el tamaño del fichero segun los datos que voy a compartir
	// ftruncate devuelve el tamaño en bytes que ocupa la estructura DatosMemCompartida.h
	if (ftruncate(fdMem, sizeof(DatosMemCompartida)) == -1)
	{
		perror("Error en ftruncate");
		close(fdMem);
		exit(1);
	}

	// Proyectar el fichero en memoria 
	datos = (DatosMemCompartida*)mmap(NULL,sizeof(DatosMemCompartida),
		PROT_READ | PROT_WRITE,MAP_SHARED,fdMem,0);

	if (datos == MAP_FAILED)
	{
		perror("Error en mmap");
		datos = NULL;
		close(fdMem);
		exit(1);
	}

	// Cerrar el descriptor del fichero
	close(fdMem);

	// Accedo a los datos compartidos y los modifico
	// Inicializar los datos compartidos
	datos->esfera = esfera;
	datos->raqueta1 = jugador1;
	datos->accion = 0;
	
	
////############################# OPEN FIFO 2 MODO LECTURA - RECEPCION COORDENADAS DE ESFERA Y JUGADORES ######################################
//	fd_2 = open("tuberia_2", O_RDONLY);

//	if (fd_2 == -1)
//	{
//	perror("Error al abrir la FIFO_2");
//	exit(1);
//	}
//	
////############################# CREACION FIFO 3 MODO ESCRITURA - ENVIO DE TECLAS PULSADAS POR JUGADOR O BOT######################################	
//	char buffer_3[1024];

//	// borrar FIFO 3 por si existiera previamente
//	unlink("tuberia_3");

//	/* crear el FIFO 3 */
//	if (mkfifo("tuberia_3", 0666)<0) {
//	perror("No puede crearse el FIFO_3");
//	exit(1);
//	}

//	/* Abrir el FIFO 3 */
//	fd_3 = open("tuberia_3", O_WRONLY);

//	if (fd_3 < 0) {
//	perror("No puede abrirse el FIFO_3");
//	unlink("tuberia_3");
//	exit(1);
//	}

//############################# CONEXION SOCKET DE CLIENTE CON SERVIDOR - RECEPCION COORDENADAS DE ESFERA Y JUGADORES Y ENVIO DE TECLAS ######################################
	//Hago conexion
	if (socketServidor.Connect((char*)"127.0.0.1",5000) < 0)
	{
	    printf("Error al conectar con el servidor\n");
	    exit(1);
	}

	printf("Cliente conectado al servidor\n");
	
	//ENVIO NOMBRE CLIENTE
	char cad_4[100]="cliente1";
	
	socketServidor.Send(cad_4,strlen(cad_4));
	
	
	
	
}
