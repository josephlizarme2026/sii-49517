CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
PROJECT (TENIS)

INCLUDE_DIRECTORIES(${PROJECT_SOURCE_DIR}/include)

SET(COMMON_SRCS
	src/Esfera.cpp
	src/Plano.cpp
	src/Raqueta.cpp
	src/Vector2D.cpp
	src/Socket.cpp
)

# Ejecutable del juego
#ADD_EXECUTABLE(tenis src/tenis.cpp ${COMMON_SRCS})

#TARGET_LINK_LIBRARIES(servidor glut GL GLU)

# Ejecutable del logger
ADD_EXECUTABLE(logger src/logger.cpp)

# Ejecutable del bot
ADD_EXECUTABLE(bot src/bot.cpp)


#TARGET_LINK_LIBRARIES(servidor glut GL GLU)

# Ejecutable del cliente
#ADD_EXECUTABLE(cliente src/cliente.cpp ${COMMON_SRCS})

# Ejecutable del servidor (con su propio MundoServidor.cpp y librerías gráficas)
ADD_EXECUTABLE(servidor src/servidor.cpp src/MundoServidor.cpp ${COMMON_SRCS})
TARGET_LINK_LIBRARIES(servidor glut GL GLU)

# Ejecutable del cliente (con su propio MundoCliente.cpp y librerías gráficas)
ADD_EXECUTABLE(cliente1 src/cliente1.cpp src/MundoCliente1.cpp ${COMMON_SRCS})
TARGET_LINK_LIBRARIES(cliente1 glut GL GLU)

# Ejecutable del cliente (con su propio MundoCliente.cpp y librerías gráficas)
ADD_EXECUTABLE(cliente2 src/cliente2.cpp src/MundoCliente2.cpp ${COMMON_SRCS})
TARGET_LINK_LIBRARIES(cliente2 glut GL GLU)
