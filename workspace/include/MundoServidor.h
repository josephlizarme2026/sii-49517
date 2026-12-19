// Mundo.h: interface for the CMundo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MUNDO_SERVIDOR_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
#define AFX_MUNDO_SERVIDOR_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

#include <vector>
#include "Plano.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Esfera.h"
#include "Raqueta.h"

#include "DatosMemCompartida.h"

#include <pthread.h>

#include "Socket.h"

#include <string>

class CMundo  
{
public:
	void Init();
	CMundo();
	virtual ~CMundo();	
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();	

	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
	
	/*	FIFO servidor-logger*/ //tuberia
	int fd; //descriptor del fifo
	
	
/*	/*	FIFO_2 servidor-cliente*/ //tuberia2*/
/*	int fd_2; //descriptor del servidor-cliente*/
	
	/* FIFO_3 pero de forma de proceso independiente */
	pthread_t thid1; //punter a hilo
	
/*	int fd_3; //descriptor del fifo cliente servidor*/
	
	//void RecibeComandosJugador();
	
	//###########################SOCKETS#########################################
	
	// Socket que escucha las conexiones
	Socket socketServidor;
	//Socket socketCliente;
	
	std::vector<Socket> conexiones;//conexiones de los clientes 
   	std::vector<std::string> nombres;//nombres de los clientes
   	std::vector<pthread_t> hilosClientes; //hilos de los clientes
   	
   	void GestionaConexiones(); //crea los hilos para los clientes y cada cliente llamara a recibeComandos Jugador 
   	
   	static void* RecibeComandosJugador(void* arg);//funcion a llamar en cada elemento del vector hilosClientes para recibir teclas
   			
    	bool jugadorConectado[2] = { false, false };//Nos indicar que los sockets del vector conexiones estan disponibles o no, ocupada o libre
   			
    	// Recibe comandos necesita el indice del socket pero claro el argumento del hilo necesito el puntero this
    	// la idea es pasarselo como un struct que contendra el objeto y tambien el indice
    	struct DatosHilo
    	{
        CMundo* mundo;
        int indice;
    	};		
    		
};

void* hilo_conexiones(void* d);//Este hilo es independiente y llamara a gestiona conexiones.

#endif // !defined(AFX_MUNDO_SERVIDOR_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
