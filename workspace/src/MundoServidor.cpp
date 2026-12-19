// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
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


#include <iostream>

using namespace std;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

void* hilo_comandos(void* );
//void* CMundo::RecibeComandosJugador(void* arg);

CMundo::CMundo()
{
	fd = -1;//FIFO servidor-logger
	
//	fd_2 = -1;//FIFO servidor-cliente
//	
//	fd_3 = -1;//FIFO servidor-cliente
	
	Init();
}

CMundo::~CMundo()
{
	// Cerrar la FIFO servidor-logger
	if (fd != -1)
	{
	close(fd);
	}
	
//	// Liberar la memoria compartida de la comunicacion con BOT
//	if (datos != NULL)
//	{
//	munmap(datos, sizeof(DatosMemCompartida));//deshaces la proyeccion
//	}

//	// Cerrar la FIFO cliente-servidor
//	if (fd_2 != -1)
//	{
//	close(fd_2);
//	unlink("tuberia_2");
//	}
//	
//	// Cerrar la FIFO cliente-servidor
//	if (fd_3 != -1)
//	{
//	close(fd_3);
//	unlink("tuberia_3");
//	}

	//socket
	//socketCliente.Close();
	socketServidor.Close();
	for (int i = 0; i < 2; i++)
    	{
		if (jugadorConectado[i])
		{
		conexiones[i].Close();
		}
    	}
	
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
//la nueva posicion sera despues del tiempo del ontimer 0,025 s 
//porque estoy regenerando y recalculando todo por medio de ese tiempo
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	//Rebote con las raquetas
	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	
	//mensaje al marca punto
	char mensaje[100];
	
	//Si rebota con la pared izquierda es punto para jugador 2
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		
	// Enviar el mensaje al logger
	sprintf(mensaje,"Jugador 2 marca 1 punto, lleva un total de %d puntos.\n",puntos2);
	write(fd, mensaje, strlen(mensaje));	
	
	// Cerrar la FIFO si el jugador 2 alcanza 3 puntos
		if (puntos2 >= 3)
		{
			if (fd != -1)
			{
				close(fd);
				fd =-1;
			}
			exit(0);
	    		
	    	}
	
	}
	
	//Si rebota con la pared derecha es punto para jugador 1
	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;
		
	// Enviar el mensaje al logger
	sprintf(mensaje,"Jugador 1 marca 1 punto, lleva un total de %d puntos.\n",puntos1);
	write(fd, mensaje, strlen(mensaje));	
	
	// Cerrar la FIFO si el jugador 1 alcanza 3 puntos
		if (puntos1 >= 3)
		{
			if (fd != -1)
			{
				close(fd);
				fd =-1;
			}
	    		exit(0);
	    	}
			
	}
		

//// Enviar el mensaje posicion del servidor al cliente por FIFO2
//	char cad_2[200];
//	sprintf(cad_2,"%f %f %f %f %f %f %f %f %f %f %d %d", esfera.centro.x,esfera.centro.y,
//	jugador1.x1,jugador1.y1,jugador1.x2,jugador1.y2
//	,jugador2.x1,jugador2.y1,jugador2.x2,jugador2.y2
//	, puntos1, puntos2);
//	write(fd_2, cad_2, strlen(cad_2));	
	
	// Enviar el mensaje posicion del servidor al cliente por socket
	char cad_2[200];
	sprintf(cad_2,"%f %f %f %f %f %f %f %f %f %f %d %d", esfera.centro.x,esfera.centro.y,
	jugador1.x1,jugador1.y1,jugador1.x2,jugador1.y2,jugador2.x1,jugador2.y1,jugador2.x2,
	jugador2.y2, puntos1, puntos2);
	//socketCliente.Send(cad_2,strlen(cad_2));	
	
	// Recorrer los dos posibles clientes
	for (int i = 0; i < 2; i++)
	{
	    if (jugadorConectado[i])
	    {
		conexiones[i].Send(cad_2, strlen(cad_2));
	    }
	}
	
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
	//se supone que si pulso alguna tecla en servidor no se hace nada en mi servidor, la gestion de teclas es en el lado del cliente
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

//############################# CREAR FIFO 1 LOGGER MODO ESCRITURA - RECEPCION DE PUNTOS DESDE LOGGER ######################################	
	///////////////////// Abrir la FIFO-logger en modo escritura ///////////////////////////
	fd = open("tuberia", O_WRONLY);

	if (fd == -1)
	{
	perror("Error al abrir la FIFO");
	exit(1);
	}
	
	///////////////////// Crear FIFO-CLIENTE en modo escritura ///////////////////////////
	char buffer_2[1024];

	// borrar FIFO 2 por si existiera previamente
	unlink("tuberia_2");

	/* crear el FIFO 2 */
	if (mkfifo("tuberia_2", 0666)<0) {
	perror("No puede crearse el FIFO_2");
	exit(1);
	}

////############################# OPEN FIFO 2 MODO ESCRITURA - ENVIO DE COORDENADAS DE ESFERA Y JUGADORES ######################################
//	/* Abrir el FIFO 2 */
//	fd_2 = open("tuberia_2", O_WRONLY);

//	if (fd_2 < 0) {
//	perror("No puede abrirse el FIFO_2");
//	unlink("tuberia_2");
//	exit(1);
//	}
//	
////############################# OPEN FIFO 3 MODO LECTURA - RECEPCION DE TECLAS PULSADAS POR JUGADOR O BOT ######################################
//	/* Abrir el FIFO 3 */
//	fd_3 = open("tuberia_3", O_RDONLY);
//	if (fd_3 == -1)
//	{
//	perror("Error al abrir la FIFO_3");
//	exit(1);
//	}
//	
//	/* Crear nuevo proceso */
//	pthread_create(&thid1, NULL, hilo_comandos, this);

////############################# CREAR SOCKET SERVIDOR - ENVIO DE COORDENADAS DE ESFERA Y JUGADORES ######################################
		
	// Reservamos dos posiciones para los jugadores
    	conexiones.resize(2);
    	nombres.resize(2);

    	jugadorConectado[0] = false;
    	jugadorConectado[1] = false;
	
	
	//CREAR SOCKET SERVIDOR
	if (socketServidor.InitServer((char*)"127.0.0.1",5000) < 0)
	{
	    printf("Error al iniciar el servidor socket\n");
	    exit(1);
	}

	// Crear el hilo que gestionará las conexiones
	pthread_t hilo_1;

	int resultado = pthread_create(&hilo_1,NULL,hilo_conexiones,(void*)this);

	if (resultado == 0)
	{
	    pthread_detach(hilo_1);
	}
	else
	{
	    cout << "Error creando el hilo de conexiones" << endl;
	}
}

// Gestiona las conexiones entrantes
void CMundo::GestionaConexiones()
{
    while (1)
    {
        cout << "Esperando conexiones..." << endl;

        // Aceptamos un nuevo cliente
        Socket nuevoCliente = socketServidor.Accept();

        // Buscamos una posición libre
        int indice = -1;

        for (int i = 0; i < 2; i++)
        {
            if (!jugadorConectado[i])
            {
                indice = i;
                break;
            }
        }

        // Si no hay posiciones libres, rechazamos el cliente
        if (indice == -1)
        {
            cout << "Servidor completo" << endl;
            nuevoCliente.Close();
            continue;
        }

        // Guardamos el socket del jugador
        conexiones[indice] = nuevoCliente;

        jugadorConectado[indice] = true;

        cout << "Jugador conectado en posicion "<< indice << endl;

        // Recibimos el nombre del jugador
        char nombre[100] = { 0 };

        int bytes = conexiones[indice].Receive(nombre, sizeof(nombre) - 1);

        if (bytes <= 0)
        {
		cout << "Error recibiendo el nombre del cliente" << endl;
		conexiones[indice].Close();
		jugadorConectado[indice] = false;
		continue;
        }

        nombre[bytes] = '\0';
        nombres[indice] = nombre;

        cout << "Se ha conectado: " << nombres[indice] << endl;

        // Preparamos los datos para el hilo
        DatosHilo* datos = new DatosHilo;

        datos->mundo = this;
        datos->indice = indice;

        // Creamos el hilo del jugador
        pthread_t nuevoHilo;

        int resultado = pthread_create(&nuevoHilo,NULL,RecibeComandosJugador,(void*)datos);

        if (resultado == 0)
        {
		pthread_detach(nuevoHilo);
		hilosClientes.push_back(nuevoHilo);
		cout << "Hilo del jugador creado" << endl;
        }
        else
        {
            cout << "Error creando el hilo" << endl;

            delete datos;

            conexiones[indice].Close();
            jugadorConectado[indice] = false;
        }
    }
}

void* CMundo::RecibeComandosJugador(void* arg)
{   
	DatosHilo* datos = (DatosHilo*)arg;//Dandole formato al argumentoy creando puntero aux para acceder a los datos

	CMundo* mundo = datos->mundo;//Creando puntero aux para copiar el objeto mundo pasado por argumento
	int indice = datos->indice;//variable aux para copiar el indice pasado como arguento

	delete datos;

	char comando[100];
    
	while (1) 
	{
		memset(comando, 0, sizeof(comando));//transformar comando a string

		int bytes = mundo->conexiones[indice].Receive(comando,sizeof(comando));

		if (bytes <= 0)
		{
		    cout << "Jugador desconectado: "<< mundo->nombres[indice] << endl;
		    mundo->conexiones[indice].Close();
		    mundo->jugadorConectado[indice] = false;

		    break;
		}

		cout << "Comando recibido del jugador " << indice << ": " << comando << endl;

		//Interpretar teclas recibidas
		//for (int i = 0; i < n; i++)
		for (int i = 0; i < bytes; i++)
		{
			//		    unsigned char key = cad_3[i];
			unsigned char key = comando[i];
			if (indice == 0)
			{
				// JUGADOR 1 = cliente 1
				if(key=='s')
				mundo->jugador1.velocidad.y=-4;
				if(key=='w')
				mundo->jugador1.velocidad.y=4;
			}
			else if (indice == 1)
			{
				// JUGADOR 2 = cliente2
				if(key=='l')
				mundo->jugador2.velocidad.y=-4;
				if(key=='o')
				mundo->jugador2.velocidad.y=4;
			}
			
			// BOT
			if(key=='t')
			mundo->jugador2.velocidad.y=-4;
			if(key=='u')
			mundo->jugador2.velocidad.y=4;          
		}		
	}
	return NULL;
}


// Hilo que gestiona las conexiones
void* hilo_conexiones(void* d)
{
    CMundo* p = (CMundo*)d;

    p->GestionaConexiones();

    return NULL;
}


//// Hilo que gestiona las conexiones
//void* hilo_comandos(void* d)
//{
//      CMundo* p=(CMundo*) d;
//      
//      p->RecibeComandosJugador();
//      
//}
