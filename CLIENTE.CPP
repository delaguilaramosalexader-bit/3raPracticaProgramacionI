#include <iostream>
#include <string>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
 
using namespace std;
 
int main() {
    const int PUERTO = 54000;
    const string IP = "127.0.0.1";
 
    string puerta;
    string codigo;
 
    cout << "==================================" << endl;
    cout << " TERMINAL CLIENTE " << endl;
    cout << "==================================" << endl;
 
    cout << "Ingrese el punto de acceso: ";
    getline(cin, puerta);
 
    cout << "Ingrese el codigo: ";
    getline(cin, codigo);
 
    int cliente = socket(AF_INET, SOCK_STREAM, 0);
 
    if (cliente == -1) {
        cout << "Error al crear el socket." << endl;
        return 1;
    }
 
    sockaddr_in servidor;
    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(PUERTO);
 
    inet_pton(AF_INET, IP.c_str(), &servidor.sin_addr);
 
    if (connect(cliente,
                reinterpret_cast<sockaddr*>(&servidor),
                sizeof(servidor)) == -1) {
        cout << "No se pudo conectar al servidor." << endl;
        close(cliente);
        return 1;
    }
 
    string mensaje = puerta + "|" + codigo;
 
    send(cliente, mensaje.c_str(),
         mensaje.size(), 0);
 
    char buffer[1024] = {0};
 
    int recibidos = recv(cliente, buffer,
                         sizeof(buffer), 0);
 
    if (recibidos > 0) {
        cout << endl;
        cout << "Respuesta del servidor:" << endl;
        cout << buffer << endl;
    } else {
        cout << "El servidor no envio respuesta." << endl;
    }
 
    close(cliente);
    return 0;
}
