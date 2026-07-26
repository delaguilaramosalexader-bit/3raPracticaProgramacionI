#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
 
using namespace std;
 
int main() {
    const int PUERTO = 54000;
 
    int servidor = socket(AF_INET, SOCK_STREAM, 0);
 
    if (servidor == -1) {
        cout << "Error al crear el servidor." << endl;
        return 1;
    }
 
    sockaddr_in direccion;
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = INADDR_ANY;
    direccion.sin_port = htons(PUERTO);
 
    int opcion = 1;
    setsockopt(servidor, SOL_SOCKET, SO_REUSEADDR,
               &opcion, sizeof(opcion));
 
    if (bind(servidor,
             reinterpret_cast<sockaddr*>(&direccion),
             sizeof(direccion)) == -1) {
        cout << "Error al utilizar el puerto." << endl;
        close(servidor);
        return 1;
    }
 
    if (listen(servidor, 5) == -1) {
        cout << "Error al iniciar la escucha." << endl;
        close(servidor);
        return 1;
    }
 
    cout << "======================================" << endl;
    cout << " SERVIDOR DE CONTROL DE ACCESO" << endl;
    cout << " Puerto: " << PUERTO << endl;
    cout << " Estado: EN LINEA" << endl;
    cout << "======================================" << endl;
 
    while (true) {
        cout << "\nEsperando un cliente..." << endl;
 
        int cliente = accept(servidor, nullptr, nullptr);
 
        if (cliente == -1) {
            cout << "Error al aceptar el cliente." << endl;
            continue;
        }
 
        char buffer[1024] = {0};
        int recibidos = recv(cliente, buffer,
                             sizeof(buffer) - 1, 0);
 
        if (recibidos <= 0) {
            cout << "No se recibieron datos." << endl;
            close(cliente);
            continue;
        }
 
        string solicitud(buffer);
        size_t separador = solicitud.find('|');
 
        string puerta;
        string codigo;
 
        if (separador != string::npos) {
            puerta = solicitud.substr(0, separador);
            codigo = solicitud.substr(separador + 1);
        }
 
        string respuesta;
 
        if (codigo == "775000001006") {
            respuesta = "PERMITIDO|Ana Torres";
        } else if (codigo == "775000002003") {
            respuesta = "PERMITIDO|Luis Perez";
        } else if (codigo == "775000003000") {
            respuesta = "PERMITIDO|Maria Gomez";
        } else if (codigo == "775000004007") {
            respuesta = "DENEGADO|Codigo inactivo";
        } else {
            respuesta = "DENEGADO|Codigo no registrado";
        }
 
        cout << "Puerta: " << puerta << endl;
        cout << "Codigo: " << codigo << endl;
        cout << "Respuesta: " << respuesta << endl;
 
        send(cliente, respuesta.c_str(),
             respuesta.size(), 0);
 
        close(cliente);
    }
 
    close(servidor);
    return 0;
}

