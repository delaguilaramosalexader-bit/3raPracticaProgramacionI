#include <iostream>
#include <string>
#include <vector>

using namespace std;

class IInspeccionable {
public:
    virtual void inspeccionar() = 0;
    virtual ~IInspeccionable() {}
};

class Vehiculo : public IInspeccionable {
private:
    string placa; 
    string marca;
    string modelo;
    int anio;
    double tarifaBase;

public:
    Vehiculo(string p, string m, string mod, int a, double tarifa) {
        placa = p;
        marca = m;
        modelo = mod;
        setAnio(a); 
        setTarifaBase(tarifa);
    }

    string getPlaca() const { return placa; }
    string getMarca() const { return marca; }
    void setMarca(string m) { marca = m; }
    int getAnio() const { return anio; }
    
    void setAnio(int a) {
        if (a >= 0 && a <= 2026) {
            anio = a;
        } else {
            cout << "Error: Año no válido. Asignando 2026." << endl;
            anio = 2026;
        }
    }

    double getTarifaBase() const { return tarifaBase; }
    void setTarifaBase(double t) {
        if (t > 0) tarifaBase = t;
    }

    virtual double calcularCosto(int dias) = 0;

    virtual void mostrarInformacion() {
        cout << "Placa: " << placa << " | Marca: " << marca 
             << " | Modelo: " << modelo << " | Año: " << anio 
             << " | Tarifa/Día: S/. " << tarifaBase;
    }
};

class Automovil : public Vehiculo {
public:
    Automovil(string p, string m, string mod, int a, double t) : Vehiculo(p, m, mod, a, t) {}
    double calcularCosto(int dias) override { return getTarifaBase() * dias; }
    void inspeccionar() override { cout << "Inspeccionando Auto: Frenos y aceite." << endl; }
};

class Motocicleta : public Vehiculo {
public:
    Motocicleta(string p, string m, string mod, int a, double t) : Vehiculo(p, m, mod, a, t) {}
    double calcularCosto(int dias) override { return (getTarifaBase() * dias) * 0.90; }
    void inspeccionar() override { cout << "Inspeccionando Moto: Cadena y llantas." << endl; }
};

class Camioneta : public Vehiculo {
private:
    double recargoCarga = 50.0;
public:
    Camioneta(string p, string m, string mod, int a, double t) : Vehiculo(p, m, mod, a, t) {}
    double calcularCosto(int dias) override { return (getTarifaBase() * dias) + recargoCarga; }
    void inspeccionar() override { cout << "Inspeccionando Camioneta: Tolva y tracción." << endl; }
};

int main() {
    vector<Vehiculo*> flota;
    flota.push_back(new Automovil("ABC-123", "Toyota", "Corolla", 2024, 120.0));
    flota.push_back(new Motocicleta("MOT-999", "Honda", "CB190R", 2025, 60.0));
    flota.push_back(new Camioneta("CAM-555", "Nissan", "Frontier", 2027, 200.0)); 

    cout << "\n=== PRUEBA DE FLOTA ===" << endl;
    for (Vehiculo* v : flota) {
        v->mostrarInformacion();
        cout << " | Total 3 dias: S/. " << v->calcularCosto(3) << endl;
        v->inspeccionar();
        cout << "---------------------------------------" << endl;
    }

    for (Vehiculo* v : flota) delete v;
    return 0;
}
