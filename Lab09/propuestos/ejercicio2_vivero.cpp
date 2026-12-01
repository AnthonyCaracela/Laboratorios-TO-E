#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

using namespace std;

class Planta {
protected:
    string nombre, sector;
    double altura, precio;

public:
    Planta(string nombre, string sector, double altura, double precio)
        : nombre(move(nombre)), sector(move(sector)), altura(altura), precio(precio) {}
    virtual ~Planta() = default;
    virtual unique_ptr<Planta> clone() const = 0;

    void setNombre(const string& valor) { nombre = valor; }
    void setAltura(double valor) { altura = valor; }
    void setPrecio(double valor) { precio = valor; }

    void mostrar() const {
        cout << "  [" << sector << "] " << nombre
             << " | altura: " << altura << " m | precio: S/ " << precio
             << " | dir: " << this << '\n';
    }
};

class Trepadora : public Planta {
public:
    using Planta::Planta;
    unique_ptr<Planta> clone() const override { return make_unique<Trepadora>(*this); }
};

class ArbolNormal : public Planta {
public:
    using Planta::Planta;
    unique_ptr<Planta> clone() const override { return make_unique<ArbolNormal>(*this); }
};

class Ornamental : public Planta {
public:
    using Planta::Planta;
    unique_ptr<Planta> clone() const override { return make_unique<Ornamental>(*this); }
};

class Bonsai : public Planta {
public:
    using Planta::Planta;
    unique_ptr<Planta> clone() const override { return make_unique<Bonsai>(*this); }
};

class ViveroFactory {
    unordered_map<string, unique_ptr<Planta>> prototipos;

public:
    ViveroFactory() {
        registrar("trepadora", make_unique<Trepadora>("Buganvilla", "Trepadoras", 3.0, 25));
        registrar("arbol", make_unique<ArbolNormal>("Molle", "Arboles normales", 6.0, 60));
        registrar("ornamental", make_unique<Ornamental>("Geranio", "Ornamentales", 0.4, 8));
        registrar("bonsai", make_unique<Bonsai>("Ficus bonsai", "Bonsais", 0.3, 150));
    }

    void registrar(const string& clave, unique_ptr<Planta> planta) {
        prototipos[clave] = move(planta);
    }

    unique_ptr<Planta> crear(const string& clave) const {
        return prototipos.at(clave)->clone();
    }
};

int main() {
    ViveroFactory vivero;

    cout << "Plantas seleccionadas (clonadas desde prototipos):\n";
    auto p1 = vivero.crear("bonsai");
    auto p2 = vivero.crear("bonsai");
    auto p3 = vivero.crear("trepadora");
    auto p4 = vivero.crear("arbol");
    auto p5 = vivero.crear("ornamental");

    p2->setNombre("Pino bonsai");
    p2->setPrecio(180);
    p4->setNombre("Eucalipto");
    p4->setAltura(10);

    p1->mostrar();
    p2->mostrar();
    p3->mostrar();
    p4->mostrar();
    p5->mostrar();

    cout << "\nUn nuevo bonsai desde el prototipo sigue con los valores originales:\n";
    vivero.crear("bonsai")->mostrar();
}
