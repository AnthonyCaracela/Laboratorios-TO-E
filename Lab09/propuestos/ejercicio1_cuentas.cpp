#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct TipoOperacion {
    string nombre;
    double tasaMin, tasaMax;
};

class Cuenta {
protected:
    string id, tipo;
    double saldo, deuda;
    vector<string> titulares;
    vector<TipoOperacion> operaciones;

public:
    Cuenta(string id, string tipo, vector<string> titulares, double saldo, double deuda = 0)
        : id(move(id)), tipo(move(tipo)), saldo(saldo), deuda(deuda), titulares(move(titulares)) {}
    virtual ~Cuenta() = 0;

    const string& getTipo() const { return tipo; }

    bool esTitular(const string& cliente) const {
        for (const auto& titular : titulares) {
            if (titular == cliente) return true;
        }
        return false;
    }

    void agregarOperacion(const TipoOperacion& op) { operaciones.push_back(op); }

    // Factor 0: tasa mínima. Factor 1: tasa máxima.
    double interes(const string& operacion, double monto, double factor = 0.0) const {
        if (!(monto >= 0 && factor >= 0 && factor <= 1)) {
            throw invalid_argument("Monto o factor de calificacion invalido");
        }
        for (const auto& op : operaciones) {
            if (op.nombre == operacion) {
                double tasa = op.tasaMin + (op.tasaMax - op.tasaMin) * factor;
                return monto * tasa / 100.0;
            }
        }
        throw invalid_argument("Operacion no disponible para " + tipo);
    }

    void estado(const string& fechaCorte) const {
        cout << fixed << setprecision(2)
             << "  [" << tipo << "] " << id << " | saldo: " << saldo
             << " | deuda: " << deuda << " | corte: " << fechaCorte
             << " | titulares: " << titulares.size() << '\n';
    }

    void adelantar(double monto) {
        if (!(monto >= 0)) throw invalid_argument("Monto de pago invalido");
        double pago = (monto > deuda) ? deuda : monto;
        if (pago > saldo) throw runtime_error("Saldo insuficiente");
        saldo -= pago;
        deuda -= pago;
    }

    void liquidar() { adelantar(deuda); }
};

Cuenta::~Cuenta() = default;

class CuentaAhorro : public Cuenta {
public:
    CuentaAhorro(string id, vector<string> tit, double saldo)
        : Cuenta(move(id), "Ahorro", move(tit), saldo) {
        agregarOperacion({"Transferencia nacional", 0.5, 4});
    }
};

class CuentaJoven : public Cuenta {
public:
    CuentaJoven(string id, vector<string> tit, double saldo)
        : Cuenta(move(id), "Joven", move(tit), saldo) {
        agregarOperacion({"Transferencia nacional", 0.5, 2});
    }
};

class CuentaPluss : public Cuenta {
public:
    CuentaPluss(string id, vector<string> tit, double saldo)
        : Cuenta(move(id), "Pluss", move(tit), saldo) {
        agregarOperacion({"Prestamo personal", 8, 10});
        agregarOperacion({"Transferencia nacional", 0.5, 4});
    }
};

class CuentaEmpresarial : public Cuenta {
public:
    CuentaEmpresarial(string id, vector<string> tit, double saldo)
        : Cuenta(move(id), "Empresarial", move(tit), saldo) {
        agregarOperacion({"Prestamo personal", 8, 10});
        agregarOperacion({"Transferencia nacional", 0.5, 4});
    }
};

class TarjetaCredito : public Cuenta {
public:
    TarjetaCredito(string id, vector<string> tit, double saldo, double deuda)
        : Cuenta(move(id), "Credito", move(tit), saldo, deuda) {
        agregarOperacion({"Compra con tarjeta", 15, 25});
    }
};

class RepositorioCuentas {
    vector<unique_ptr<Cuenta>> cuentas;

    RepositorioCuentas() { cout << ">> Repositorio creado (una sola vez)\n"; }

public:
    RepositorioCuentas(const RepositorioCuentas&) = delete;
    RepositorioCuentas& operator=(const RepositorioCuentas&) = delete;

    static RepositorioCuentas& getInstance() {
        static RepositorioCuentas instancia;
        return instancia;
    }

    void agregar(unique_ptr<Cuenta> cuenta) { cuentas.push_back(move(cuenta)); }

    vector<Cuenta*> cuentasDe(const string& cliente) {
        vector<Cuenta*> resultado;
        for (const auto& cuenta : cuentas) {
            if (cuenta->esTitular(cliente)) resultado.push_back(cuenta.get());
        }
        return resultado;
    }
};

class SesionCliente {
    string cliente;

public:
    explicit SesionCliente(string cliente) : cliente(move(cliente)) {}

    void estadoGlobal(const string& fecha) const {
        cout << "Estado global de " << cliente << ":\n";
        for (auto* cuenta : RepositorioCuentas::getInstance().cuentasDe(cliente)) {
            cuenta->estado(fecha);
        }
    }

    void estadoPorTipo(const string& tipo, const string& fecha) const {
        cout << "Estado de " << cliente << " (" << tipo << "):\n";
        for (auto* cuenta : RepositorioCuentas::getInstance().cuentasDe(cliente)) {
            if (cuenta->getTipo() == tipo) cuenta->estado(fecha);
        }
    }

    void adelantarDeuda(double monto) {
        for (auto* cuenta : RepositorioCuentas::getInstance().cuentasDe(cliente)) {
            if (cuenta->getTipo() == "Credito") cuenta->adelantar(monto);
        }
    }

    void liquidarDeuda() {
        for (auto* cuenta : RepositorioCuentas::getInstance().cuentasDe(cliente)) {
            if (cuenta->getTipo() == "Credito") cuenta->liquidar();
        }
    }
};

int main() {
    auto& repo = RepositorioCuentas::getInstance();
    repo.agregar(make_unique<CuentaAhorro>("AH-001", vector<string>{"Ana"}, 1500));
    repo.agregar(make_unique<CuentaJoven>("JV-002", vector<string>{"Luis"}, 300));
    repo.agregar(make_unique<CuentaPluss>("PL-003", vector<string>{"Ana", "Luis"}, 5000));
    repo.agregar(make_unique<CuentaEmpresarial>("EM-004", vector<string>{"Ana"}, 20000));
    repo.agregar(make_unique<TarjetaCredito>("TC-005", vector<string>{"Ana"}, 1500, 800));

    SesionCliente ana("Ana"), luis("Luis");
    ana.estadoGlobal("30/11/2026");
    cout << '\n';
    luis.estadoGlobal("30/11/2026");
    cout << '\n';
    ana.estadoPorTipo("Credito", "30/11/2026");

    cout << "\nIntereses:\n" << fixed << setprecision(2);
    CuentaPluss prueba("X", {"Ana"}, 0);
    cout << "  Prestamo personal 10000 (califica bien, 8%): "
         << prueba.interes("Prestamo personal", 10000, 0.0) << '\n';
    cout << "  Prestamo personal 10000 (calificacion baja, 10%): "
         << prueba.interes("Prestamo personal", 10000, 1.0) << '\n';
    TarjetaCredito tc("Y", {"Ana"}, 0, 0);
    cout << "  Compra con tarjeta 1000 (25%): "
         << tc.interes("Compra con tarjeta", 1000, 1.0) << '\n';

    cout << "\nAna adelanta 300 y luego liquida la deuda:\n";
    ana.adelantarDeuda(300);
    ana.estadoPorTipo("Credito", "01/12/2026");
    ana.liquidarDeuda();
    ana.estadoPorTipo("Credito", "02/12/2026");

    cout << "\n¿Misma instancia? "
         << (&RepositorioCuentas::getInstance() == &repo ? "Si" : "No") << '\n';
}
