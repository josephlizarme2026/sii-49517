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
	
	void RecibeComandosJugador();
	
	Socket socketServidor;
	//Socket socketCliente;
	
	std::vector<Socket> conexiones;
   	std::vector<std::string> nombres;
   	void GestionaConexiones();
   	void RecibeComandosJugador(int indice);					
};

#endif // !defined(AFX_MUNDO_SERVIDOR_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
