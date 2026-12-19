	// Mundo.h: interface for the CMundo class.
	//
	//////////////////////////////////////////////////////////////////////

	#if !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
	#define AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

	#include <vector>
	#include "Plano.h"

	#if _MSC_VER > 1000
	#pragma once
	#endif // _MSC_VER > 1000

	#include "Esfera.h"
	#include "Raqueta.h"

	#include "DatosMemCompartida.h"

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
		
		int fd; //descriptor del fifo 
		
		//como accedes a los datos de la memoria compartida, tendras que crearte un mecanismo, este caso 
		//puntero de tipo a la clase que quiere acceder
		DatosMemCompartida* datos; //despues de hacer la proyeccion con este puntero
					   //apuntaremos al objeto de la misma clase proyectado

	/*	/*	FIFO servidor-cliente*/ //tuberia2							*/
	/*	int fd_2; //descriptor del fifo_2	*/
	/*	*/
	/*	/*	FIFO cliente-servidor*/ //tuberia3							*/
	/*	int fd_3; //descriptor del fifo_3*/
		
		//Conexion Socket de cliente a servidor
		Socket socketServidor;
								
									
	};

	#endif // !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
