#include <cstdlib>
// utilizada en la generación de números aleatorios para la distribución de repartidores
#include <ctime>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>
#include <list>
#include <map>

// para configurar consola a UTD-8
// Nota: se realizó de esta manera para evitar errores de compatibilidad con Linux y Mac (utilizo Ubuntu)
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

/*
    * Autora: María Martínez V-32.792.066
    * Paradigma: Programación Orientada a Objetos Pura
    * Arquitectura: Modelo Vista Controlador (MVC):
        * Modelo: Sector, Persona, Repartidor, Cliente, Delivery
        * Vista: ClientesCRUD, RepartidoresCRUD, SectoresCRUD, MenuGestion, MenuServicioDiario, MenuPrincipal
        * Controlador: SistemaDelivery;
    * IDE utilizado: CLion
*/

// Sector (clase para ubicaciones de pedidos / repartidores)
class Sector {
    private:
        std::string id;
        std::string nombre;

    public:
        // constructor por defecto
        Sector() {
            this->id = "";
            this->nombre = "";
        }

        // constructor paramétrico
        Sector(const std::string& id, const std::string& nombre) {
            this->id = id;
            this->nombre = nombre;
        }

        // setters
        void setNombre(const std::string& nombre) {
            this->nombre = nombre;
        }

        // getters
        const std::string& getID() const {
            return this->id;
        }
        const std::string& getNombre() const{
            return this->nombre;
        }

};

// Clase Padre para personas de la que heredan: Repartidor y Cliente
class Persona {
    private:
        std::string cedula;
        std::string nombre;

    public:
        // Constructor por defecto
        Persona() = default;

        // Constructor paramétrico
        Persona(const std::string& cedula,const std::string& nombre){
            this->cedula=cedula;
            this->nombre = nombre;
        }

        // setter
        void setNombre(const std::string& nombre) {
            this->nombre = nombre;
        }

        // getters
        const std::string& getCedula() const{
            return this->cedula;
        }
        const std::string& getNombre() const{
            return this->nombre;
        }

        // habilitar polimorfismo en tiempo de ejecución
        // (así Repartidor y Cliente pueden heredar de persona y hacer override a los métodos de ser necesario)
        virtual ~Persona() {}
};

class Repartidor: public Persona {
    private:
        std::string placa;
        std::string modelo;
        int numEntregas;
        bool disponible;
        Sector ubicacion;
        time_t horaLlegada;
    public:

    Repartidor(): Persona() {
        this->placa = "";
        this->modelo = "";
        this->disponible = false;
        this->numEntregas= 0;
        this->horaLlegada= 0;
    }

    Repartidor(const std::string& cedula, const std::string& nombre, const Sector& ubicacion,const  std::string& placa, const std::string& modelo, int numEntregas, bool disponible) :
    Persona(cedula, nombre) {
        this->placa = placa;
        this->modelo = modelo;
        this->disponible = disponible;
        this->numEntregas=numEntregas;
        this->ubicacion = ubicacion;
        this->horaLlegada = 0;
    }

    // setters
    void setPlaca(const std::string& placa) {
        this->placa= placa;
    }
    void setModelo(const std::string& modelo) {
        this->modelo= modelo;
    }
    void setDisponible(bool disponible) {
        this->disponible = disponible;
    }
    void setNumEntregas(int numEntregas) {
        this->numEntregas=numEntregas;
    }
    void setUbicacion(const Sector& ubicacion) {
        this->ubicacion= ubicacion;
    }
    void setHoraLlegada(time_t horaLlegada) {
        this->horaLlegada= horaLlegada;
    }

    //getters
    const std::string& getPlaca() const{
        return this->placa;
    }
    const std::string& getModelo() const{
        return this->modelo;
    }
    bool isDisponible() const{
        return this->disponible;
    }
    int getNumEntregas() const{
        return this->numEntregas;
    }
    const Sector& getUbicacion() const{
        return this->ubicacion;
    }
    time_t getHoraLlegada() const {
        return this->horaLlegada;
    }
};

class Cliente: public Persona {
    private:
        std::string telefono;
        int numPedidos;
    public:
        //
        Cliente(): Persona() {
            this->telefono = "";
            this->numPedidos= 0;
        }
            Cliente(const std::string& cedula,const std::string& nombre, const std::string& telefono, int numPedidos) :
            Persona(cedula,nombre) {
            this->telefono=telefono;
            this->numPedidos=numPedidos;
        }

        // setters
        void setTelefono(const std::string& telefono) {
            this->telefono=telefono;
        }
        void setNumPedidos(int numPedidos){
            this->numPedidos= numPedidos;
        }

        // getters
        const std::string& getTelefono() const{
            return this->telefono;
        }
        int getNumPedidos() const {
            return this->numPedidos;
        }

};

class Delivery {
    private:
        std::string clienteID;
        std::string repartidorID;
        Sector origen;
        Sector destino;
        bool completado;

    public:
        Delivery() = default;

        Delivery(const std::string& clienteID, const std::string& repartidorID, const Sector& origen, const Sector& destino, bool completado) {
            this->clienteID = clienteID;
            this->repartidorID = repartidorID;
            this->origen = origen;
            this->destino = destino;
            this->completado = completado;
        }

        // setters
        void setClienteID(const std::string& clienteID) {
            this->clienteID = clienteID;
        }
        void setRepartidorID(const std::string& repartidorID) {
            this->repartidorID = repartidorID;
        }
        void setOrigen(const Sector& origen) {
            this->origen = origen;
        }
        void setDestino(const Sector& destino) {
            this->destino = destino;
        }
        void setCompletado(bool completado) {
            this->completado = completado;
        }

        // getters
        const std::string& getClienteID() const {
            return clienteID;
        }
        const std::string& getRepartidorID() const {
            return repartidorID;
        }
        const Sector& getOrigen() const {
            return origen;
        }
        const Sector& getDestino() const {
            return destino;
        }
        bool isCompletado() const {
            return completado;
        }
};

int leerOpcion() {
    int opcion;

    while (true) {
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada inválida. Ingrese un número." << endl;
            continue; // vuelve a pedir la opción
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return opcion;
    }
}

// Clases para el funcionamiento de la cola de espera de repartidores
struct NodoCola {
    std::string clienteID;
    std::string origenID;
    std::string destinoID;
    NodoCola* sig; // puntero al siguiente nodo

    NodoCola(const std::string& clienteID, const std::string& origenID, const std::string& destinoID) {
        this->clienteID = clienteID;
        this->origenID = origenID;
        this->destinoID = destinoID;
        // Establecemos que el siguiente nodo sea null porque luego se inicializará al sel
        this->sig = nullptr;
    }
};

class Cola {
    private:
        NodoCola* inicio; // primer cliente en llegar
        NodoCola* final;//ultimo cliente en llegar
    public:
    Cola() {
        this->inicio = nullptr;
        this->final = nullptr;
    }

    // Evitar copias accidentales: por constructor o por operador :)

    // Borra el constructor de copia ->para no poder crear nuevas colas copiando otras ya existentes
    Cola (const Cola&) = delete;
    // Borra operador de asignación ->no se puede igalar una copia ya creada a otra
    Cola& operator= (const Cola&) = delete;

    ~Cola() {
        while (!isEmpty()) {
            delete desencolar();
        }
    }

    bool isEmpty() const {
        return inicio == nullptr;
    }

    void encolar(const std::string& clienteID, const std::string& origenID, const std::string& destinoID) {
        NodoCola* nuevo = new NodoCola(clienteID, origenID, destinoID);
        if (isEmpty()) {
            // primer elemento -> inicio y final apuntan a la misma direccion
            this->inicio = final = nuevo;
        } else {
            // el elemento que antes era el ultimo, apunta al nuevo elemento
            this->final->sig = nuevo;
            // el nuevo pasa a ser el ultimo
            this->final = nuevo;
        }
    }

    NodoCola* desencolar() {
        if (!isEmpty()) {
            // referencia al nodo que saldra de la cola
            NodoCola* aux = inicio;
            inicio = inicio->sig;

            // resetear la cola si quedó vacía
            if (inicio == nullptr) {
                final = nullptr;
            }

            // desconectar el nodo que salió de la cola
            aux->sig = nullptr;
            return aux;
        }
        return nullptr;
    }

    NodoCola* getInicio() const {
        return this->inicio;
    }

    NodoCola* getFinal() const {
        return this->final;
    }
};

struct NodoLista {
    Repartidor* repartidor;
    NodoLista* sig;

    NodoLista(Repartidor* repartidor) {
        this->repartidor = repartidor;
        this->sig = nullptr;
    }
};

class ListaRepartidores {
    private:
        NodoLista* inicio;
    public:
        ListaRepartidores() {
            this->inicio = nullptr;
        }

        // Como en los nodos de la clase Cola, para evitar que se creen duplicados...
        // Eliminar constructor
        ListaRepartidores(const ListaRepartidores&) = delete;
        // Eliminar operador de comparación
        ListaRepartidores& operator= (const ListaRepartidores&) = delete;

        // Boorar nodos de la lista
        ~ListaRepartidores() {
            NodoLista* actual = inicio;
            while (actual != nullptr) {
                NodoLista* sig = actual->sig;
                delete actual;
                actual = sig;
            }
            inicio = nullptr;
        }

        bool isEmpty() const {
            return inicio == nullptr;
        }

        // Insertamos de forma ascendente según la hora de llegada del repartidor al sector
        void insertar(Repartidor* r) {
            NodoLista* nuevo = new NodoLista(r);

            // la lista está vacía, o el nuevo repartidor llegó
            if (isEmpty() || inicio->repartidor->getHoraLlegada() >= r->getHoraLlegada()) {
                nuevo->sig = inicio;
                inicio = nuevo;
                return;
            }

            // insertar en algún punto intermedio o al final

            NodoLista* actual = inicio;
            while ((actual->sig != nullptr) && (actual->sig->repartidor->getHoraLlegada() < r->getHoraLlegada())) {
                actual = actual->sig;
            }
            nuevo->sig = actual->sig;
            actual->sig = nuevo;
        }

        void eliminar(const std::string& cedula) {
            if (isEmpty()) {
                return;
            }

            // el nodo a eliminar es el primero
            if (inicio->repartidor->getCedula() == cedula) {
                NodoLista* aux = inicio;
                inicio = inicio->sig;
                delete aux;
                return;
            }

            // buscamos el nodo anterior al que queremos eliminar
            NodoLista* actual = inicio;
            while (actual->sig != nullptr && actual->sig->repartidor->getCedula() != cedula) {
                actual = actual->sig;
            }

            // encontrar el nodo
            if (actual->sig != nullptr) {
                NodoLista* aux = actual->sig;
                // saltar el nodo a eliminar
                actual->sig = aux->sig;
                delete aux;
            }
        }

        // cantidad de repartidores en la lista
        int getTamaño() const {
            int tam = 0;
            NodoLista* actual = inicio;
            while (actual != nullptr) {
                tam++;
                actual = actual->sig;
            }
            return tam;
        }

        // para obtener para la posicion 1-indexada
        Repartidor* getRepartidor(int pos) const {
            NodoLista* actual = inicio;
            int i=1;
            while (actual != nullptr) {
                if (pos == i) {
                    return actual->repartidor;
                }
                actual = actual->sig;
                i++;
            }
            return nullptr;
        }

        void imprimir() const {
            NodoLista* actual = inicio;
            int i=1;
            while (actual != nullptr) {
                cout << i++<< ".-\t"<< actual->repartidor->getNombre()<< "\t"<< actual->repartidor->getModelo()<< "\t"<< actual->repartidor->getPlaca()<<endl;
                actual = actual->sig;
            }
        }
};
// Controlador del sistema
class SistemaDelivery {

    private:
        // arrays dinámicos que contendrán los datos registrados
        std::vector<Sector> sectores;
        std::list<Repartidor> repartidores;
        std::vector <Cliente> clientes;
        std::vector <Delivery> deliveries;

        std::map<std::string, Cola> colaSector;
        std::map<std::string, ListaRepartidores> repartidoresSector;

    public:

    // constructor por defecto
    SistemaDelivery() = default;

    // constructor paramétrico
    SistemaDelivery(const std::vector<Sector>& sectores, const std::list<Repartidor>& repartidores, const std::vector<Cliente>& clientes, const std::vector<Delivery> deliveries) {
        this->sectores = sectores;
        this->repartidores = repartidores;
        this->clientes = clientes;
        this->deliveries = deliveries;
    }

    Cola& getColaSector(const std::string& sectorID) {
        return this->colaSector[sectorID];
    }

    ListaRepartidores& getRepartidoresSector(const std::string& sectorID) {
        return this->repartidoresSector[sectorID];
    }

    // Búsqueda general por ID -> de retornar nullptr, el objeto buscado no existe

    Sector* buscarSector(const std::string& id) {
        for (Sector& s : this->sectores) {
            if (s.getID() == id) {
                return &s;
            }
        }
        return nullptr;
    };

    Repartidor* buscarRepartidor(const std::string& id) {
        for (Repartidor& r: this->repartidores) {
            if (r.getCedula() == id || r.getPlaca() == id) {
                return &r;
            }
        }
        return nullptr;
    }

    Cliente* buscarCliente(const std::string& id) {
        for (Cliente& c: this->clientes) {
            if (c.getCedula() == id) {
                return &c;
            }
        }
        return nullptr;
    }

    // Funcionalidad # 1: Gestión (CRUD) de clientes

    void agregarCliente() {
        std::string cedula, nombre, telefono;

        bool existe;
        do {
            existe = false;

            cout<<"Cédula: ";
            do {
                getline(std::cin, cedula);
            } while (cedula == "");

            for (const  Cliente& c: this->clientes) {
                if (c.getCedula() == cedula) {
                    existe = true;
                    cout<<"Ya existe un cliente con ese número de cedula."<<endl;
                    break;
                }
            }
        } while (existe);

        cout << "Nombre: "<<endl;
        do {
            std::getline(std::cin, nombre);
        } while (nombre=="");

        cout << "Número de telefono: "<<endl;
        do {
            std::getline(std::cin, telefono);
        } while (telefono=="");

        Cliente c(cedula, nombre, telefono,0);

        clientes.push_back(c);
        cout << "Cliente registrado exitosamente."<<endl;
    }

    void modificarCliente() {
        std::string cedula;

        cout << "Cedula: "<<endl;
        do {
            std::getline(std::cin, cedula);
        } while (cedula == "");

        int opcion;

        Cliente* cliente = buscarCliente(cedula);
        if (cliente==nullptr) {
            cout<< "Cliente no encontrado."<<endl;
            return;
        }

        do {
            cout << "OPCIONES "<<endl;
            cout << "1. Nombre" <<endl;
            cout << "2. Telefono" <<endl;
            cout << "Ingrese la opción que desea modificar: ";

            opcion = leerOpcion();

        } while (opcion<1 || opcion>2);

        switch (opcion) {
            case 1: {
                std::string nombre;

                cout << "Nombre: "<<endl;
                do {
                    std::getline(std::cin, nombre);
                } while (nombre=="");

                (*cliente).setNombre(nombre);

                cout << "Nombre modificado con éxito"<<endl;
                break;
            }

            case 2: {
                std::string telefono;
                cout << "Nuevo número telefónico: "<<endl;
                do {
                    std::getline(std::cin, telefono);
                } while (telefono=="");

                (*cliente).setTelefono(telefono);

                cout << "Nombre modificado con éxito"<<endl;
                break;
            }
        }
    }

    void eliminarCliente() {
        std::string cedula;
        cout<<"ID: ";
        do {
            getline(std::cin, cedula);
        } while (cedula == "");

        Cliente* cliente = buscarCliente(cedula);

        if (cliente==nullptr) {
            cout<< "Cliente no encontrado."<<endl;
            return;
        }

        auto pos = clientes.begin() + (cliente - clientes.data());
        clientes.erase(pos);

        cout<< "Cliente eliminado con éxito."<<endl;
    }

    void consultarCliente() {
        std::string cedula;
        cout<<"ID: ";
        do {
            getline(std::cin, cedula);
        } while (cedula == "");

        Cliente* cliente = buscarCliente(cedula);

        if (cliente==nullptr) {
            cout<< "Cliente no encontrado."<<endl;
            return;
        }

        cout << "Cliente encontrado:"<<endl;
        cout << "Cédula: " << cliente->getCedula() << endl;
        cout << "Nombre: " << cliente->getNombre() << endl;
        cout << "Telefono: " << cliente->getTelefono() << endl;
        cout << "Número de pedidos realizados: "<<cliente->getNumPedidos()<<endl;

        return;
    }

    // Funcionalidad # 2: Gestionar CRUD repartidores

    void agregarRepartidor() {
        std::string cedula, nombre, modelo, placa, sectorID;
        Sector* sector;

        bool existe;
        do {
            existe = false;

            cout<<"Cédula: ";
            do {
                getline(std::cin, cedula);
            } while (cedula == "");

            for (const  Repartidor& r: this->repartidores) {
                if (r.getCedula() == cedula) {
                    existe = true;
                    cout<<"Ya existe un repartidor con ese número de cedula."<<endl;
                    break;
                }
            }
        } while (existe);


        cout << "Nombre: ";
        do {
            std::getline(std::cin, nombre);
        } while (nombre=="");

        cout<< "Modelo de vehículo: ";
        do {
            std::getline(std::cin, modelo);
        } while (modelo=="");

        do {
            existe = false;

            cout<< "Placa: ";
            do {
                std::getline(std::cin, placa);
            } while (placa=="");


            for (const  Repartidor& r: this->repartidores) {
                if (r.getPlaca() == placa) {
                    existe = true;
                    cout<<"Ya existe un repartidor con esa placa de vehículo."<<endl;
                    break;
                }
            }
        } while (existe);

        do {
            cout << "ID del sector: ";
            do {
                std::getline(std::cin, sectorID);
            } while (sectorID=="");

            sector = buscarSector(sectorID);

            if (sector==nullptr) {
                cout<< "Sector no encontrado."<<endl;
            }
        } while (sector==nullptr);

        Repartidor r(cedula,nombre,*sector,placa,modelo,0,true);

        // Inicializar hora de llegada del repartidor
        r.setHoraLlegada(time(0));

        // Agregar al sector a la lista de SistemaDelivery
        repartidores.push_back(r);

        // Insertar repartidor en la lista por sector
        getRepartidoresSector(sector->getID()).insertar(&repartidores.back());

        cout<< "Repartidor registrado con éxito."<<endl;
    }

    void modificarRepartidor() {

        int opcion;

        std::string id;
        cout << "Ingrese cedula o placa del repartidor: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Repartidor* r = buscarRepartidor(id);

        if (r==nullptr) {
            cout<< "Repartidor no encontrado."<<endl;
            return;
        }

        do {
            cout << "OPCIONES "<<endl;
            cout << "1. Nombre" <<endl;
            cout << "2. Modelo de vehículo"<<endl;
            cout << "3. Placa de vehiculo"<<endl;
            cout << "4. Disponibilidad" <<endl;
            cout << "Ingrese la opción que desea modificar: ";
            opcion = leerOpcion();

        } while (opcion<1 || opcion>4);

        switch (opcion) {
            case 1: {
                std::string nombre;

                cout << "Nuevo nombre: "<<endl;
                do {
                    std::getline(std::cin, nombre);
                } while (nombre=="");

                (*r).setNombre(nombre);

                cout << "Nombre modificado con éxito"<<endl;
                break;
            }

            case 2: {
                std::string modelo;
                cout << "Nuevo modelo de vehículo: "<<endl;
                do {
                    getline(std::cin, modelo);
                } while (modelo=="");

                (*r).setModelo(modelo);

                cout << "Modificación exitosa."<<endl;
                break;
            }
            case 3: {
                std::string placa;
                cout << "Nueva placa de vehículo: "<<endl;
                do {
                    getline(std::cin, placa);
                } while (placa=="");

                (*r).setPlaca(placa);

                cout << "Modificación exitosa."<<endl;
                break;
            }
            case 4: {
                std::string res;
                cout << "Estado actual: "<< (r->isDisponible() ? "Disponible" : "Ocupado") << endl;

                do {
                    cout << "¿Desea modificarlo?: (S/N)";
                    do {
                        getline(std::cin, res);
                    } while (res=="");

                    for (char &c : res) {
                        c = toupper(c);
                    }

                } while (res != "S" && res != "N");

                if (res == "N") {
                    return;
                }

                r->setDisponible(!r->isDisponible());

                if (r->isDisponible()) {
                    r->setHoraLlegada(time(0));
                    // ahora está disponible, agregar a la cola de su sector
                    getRepartidoresSector(r->getUbicacion().getID()).insertar(r);
                } else {
                    // dejó de estar disponible, agregarlo a la lista de su sector
                    getRepartidoresSector(r->getUbicacion().getID()).eliminar(r->getCedula());
                }
                break;
            }
        }
    }

    void eliminarRepartidor() {
        std::string id;

        cout << "Ingrese cedula o placa del repartidor: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Repartidor* r = buscarRepartidor(id);

        if (r==nullptr) {
            cout<< "Repartidor no encontrado."<<endl;
            return;
        }

        // no permitir que se elimine un repartidor que ya está ocupado
        if (!r->isDisponible()) {
            cout << "No se puede eliminar. El repartidor tiene una entrega en curso." << endl;
            return;
        }

        // eliminar de la lista de repartidores disponibles
        getRepartidoresSector(r->getUbicacion().getID()).eliminar(r->getCedula());

        // iteramos por la lista hasta conseguir el repartidor
        for (auto i = repartidores.begin(); i != repartidores.end(); ++i) {
            if (i->getCedula() == r->getCedula()) {
                repartidores.erase(i);
                break;
            }
        }
        cout <<"Repartidor eliminado con éxito."<<endl;
    }

    void consultarRepartidor() {
        std::string id;

        cout << "Ingrese cedula o placa del repartidor: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Repartidor* r = buscarRepartidor(id);

        if (r==nullptr) {
            cout<< "Repartidor no encontrado."<<endl;
            return;
        }

        cout << "Repartidor encontrado. "<<endl;
        cout << "Nombre: " << r->getNombre() << endl;
        cout << "Cedula: " << r->getCedula() << endl;
        cout << "Placa: " << r->getPlaca() << endl;
        cout << "Modelo del vehículo: " << r->getModelo() << endl;
        cout << "Ubicación actual: " << r->getUbicacion().getNombre() << endl;
        cout << "N° Entregas realizadas: " << r->getNumEntregas() << endl;
    }

    // Funcionalidad # 3: Gestión CRUD de sectores

    void agregarSector() {
        std::string id;
        std::string nombre;
        bool existe;
        do {
            existe = false;

            cout << "ID: "<<endl;
            do {
                std::getline(std::cin, id);
            } while (id=="");

            cout << "Nombre: "<<endl;
            do {
                std::getline(std::cin, nombre);
            } while (nombre=="");

            for (const  Sector& s: this->sectores) {
                if (s.getID() == id) {
                    existe = true;
                    cout<<"ID ocupado."<<endl;
                    break;
                }
                if (s.getNombre() == nombre) {
                    existe = true;
                    cout<<"Sector ya existente."<<endl;
                    break;
                }
            }
        } while (existe);

        Sector s(id,nombre);
        sectores.push_back(s);
    }

    void modificarSector() {
        std::string nombre;
        std::string id;
        cout << "ID: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Sector* sector = buscarSector(id);
        if (sector==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        cout<< "Ingrese nuevo nombre del sector: "<<endl;
        do {
            std::getline(std::cin, nombre);
        } while (nombre=="");

        sector->setNombre(nombre);
        cout<<"Modificación exitosa"<<endl;
    }

    void eliminarSector() {
        std::string id;
        cout << "ID: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Sector* sector = buscarSector(id);
        if (sector==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        for (const Repartidor& r: repartidores) {
            if (r.getUbicacion().getID() == sector->getID()) {
                cout<<"No se puede eliminar. Hay repartidores asignados."<<endl;
                return;
            }
        }

        // Determinar índice del objeto en el vector
        auto pos = sectores.begin() + (sector - sectores.data());
        sectores.erase(pos);

        cout << "Sector eliminado con éxito"<<endl;
        return;
    }

    void consultarSector() {
        std::string id;
        cout << "ID: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Sector* sector = buscarSector(id);
        if (sector==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        cout << "Sector encontrado:"<<endl;
        cout << "ID: "<<sector->getID()<<endl;
        cout << "Nombre: "<<sector->getNombre()<<endl;
    }

    // Funcionalidad # 4: Actualizar ubicación del repartidor

    void actualizarUbicacionRepartidor() {
        std::string id;

        cout << "Ingrese cedula o placa del repartidor: "<<endl;
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Repartidor* r = buscarRepartidor(id);

        if (r==nullptr) {
            cout<< "Repartidor no encontrado."<<endl;
            return;
        }

        std::string idSector;
        cout << "Ingrese ID del nuevo sector: ";
        do {
            std::getline(std::cin, idSector);
        } while (idSector=="");

        Sector* sector = buscarSector(idSector);
        if (sector==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        // si está disponible el repartidor, eliminarlo de la cola del sector
        if (r->isDisponible()) {
            getRepartidoresSector(r->getUbicacion().getID()).eliminar(r->getCedula());
        }

        r->setUbicacion(*sector);
        r->setHoraLlegada(time(0));
        cout << "Modificación exitosa."<<endl;

        if (r->isDisponible()) {
            getRepartidoresSector(sector->getID()).insertar(r);
            atenderDelivery(*sector, *r);
        }
    }

    void atenderDelivery(Sector& s, Repartidor& r) {
        Cola& cola = getColaSector(s.getID());

        // funciona mientras hayan clientes esperando y el repartidor este disponible
        while (!cola.isEmpty() && r.isDisponible()) {

            // apuntamos al primer elemento
            NodoCola* inicio = cola.getInicio();

            // preguntamos si el cliente sigue requeriendo el servicio
            std::string res;
            cout <<"Cliente [" << inicio->clienteID << "] está esperando un delivery en este sector."<< endl;

            do {
                cout << "¿Todavía necesita el servicio? (S/N)"<<endl;

                do {
                    getline(std::cin, res);
                } while (res=="");

                for (char &c : res) {
                    c = toupper(c);
                }
            } while (res != "S" || res != "N");

            NodoCola* atendido = cola.desencolar();

            if (res=="S") {
                // buscamos cliente y sector destino a partir
                Cliente* cliente = buscarCliente(atendido->clienteID);
                Sector* destino = buscarSector(atendido->destinoID);

                if (cliente != nullptr && destino != nullptr) {
                    // cambiamos el estado del repartidor a ocupado
                    r.setDisponible(false);
                    getRepartidoresSector(s.getID()).eliminar(r.getCedula());

                    // se crea el registro del delivery
                    Delivery d(cliente->getCedula(),r.getCedula(), s, *destino,false);
                    deliveries.push_back(d);
                    cliente->setNumPedidos(cliente->getNumPedidos()+1);
                    cout << "Delivery asignado desde la cola de espera." << endl;
                } else {
                    cout << "Cliente removido de la cola de espera." << endl;
                }
            }

            //liberamos la memoria del nodo
            delete atendido;
        }
    }

    void distribuirRepartidores() {

        if (sectores.empty()) {
            cout<< "No hay sectores registrados"<<endl;
            return;
        }

        if (repartidores.empty()) {
            cout<< "No hay repartidores registrados"<<endl;
            return;
        }

        // limpia las listas por sector de la jornada anterior
        repartidoresSector.clear();

        for (Repartidor& r: repartidores) {
            // generar indice random de sector
            int randSector = rand() % sectores.size();
            r.setUbicacion(sectores[randSector]);

            // establecer que la hora de llegada sea ahora mismo
            r.setHoraLlegada(time(0));

            if (r.isDisponible()) {
                // agregamos solo repartidores disponibles a la lista segun sector
                getRepartidoresSector(sectores[randSector].getID()).insertar(&r);
            }
        }

        cout<< "Repartidores distribuidos con éxito."<<endl;
    }

    void solicitarDelivery() {
        std::string cedula;
        std::string origenID;
        std::string destinoID;

        cout<<"Ingrese número de cédula: ";
        cin >> cedula;

        Cliente* cliente = buscarCliente(cedula);
        if (cliente==nullptr) {
            cout<< "Cliente no encontrado. Debe registrarse primero"<<endl;
            return;
        }

        cout<< "Ingrese ID del sector de origen: ";
        do {
            std::getline(std::cin, origenID);
        } while (origenID=="");
        Sector* origen = buscarSector(origenID);
        if (origen==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        cout<< "Ingrese ID del sector de destino: ";
        do {
            std::getline(std::cin, destinoID);
        } while (destinoID=="");
        Sector* destino = buscarSector(destinoID);
        if (destino==nullptr) {
            cout<< "Sector no encontrado."<<endl;
            return;
        }

        ListaRepartidores& lista = getRepartidoresSector(origen->getID());

        if (lista.isEmpty()) {
            getColaSector(origen->getID()).encolar(cliente->getCedula(), origen->getID(), destino->getID());
            cout<< "No hay repartidores disponibles en este momento. Añadiendo solicitud a la cola de espera ..."<<endl;
            return;
        }

        seleccionarRepartidor(*cliente,*origen,*destino);
    }

    // Como ahora los repartidores se organizan según la hora de llegada, la función que creé para la primera unidad ya no es necesaria

    // retorna vector con los repartidores disponibles en un sector
    std::vector<Repartidor*> verRepartidoresDisponibles(const Sector& sector) {
        std::vector<Repartidor*> rDisponibles;
        for (Repartidor& r: repartidores) {
            if (r.isDisponible() && (r.getUbicacion().getID() == sector.getID())) {
                rDisponibles.push_back(&r);
            }
        }
        return rDisponibles;
    }

    void seleccionarRepartidor(Cliente& cliente, const Sector& origen, const Sector& destino) {

        ListaRepartidores& lista = getRepartidoresSector(origen.getID());

        if (lista.isEmpty()) {
            cout << "No hay repartidores disponibles en el sector."<<endl;
            return;
        }

        cout<< "Repartidores disponibles: "<<endl;
        cout<< "\t" << "NOMBRE" << "\t" << "MODELO VEHÍCULO" << "\t" << "PLACA" << endl;
        lista.imprimir();

        int nRepartidores = lista.getTamaño();
        int res;

        do {
            cout << "Elija un repartidor: ";
            cin >> res;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada inválida. Ingrese un número." << endl;
                continue;
            }
        } while (res < 1 || res > nRepartidores);

        Repartidor* rSeleccionado = lista.getRepartidor(res);
        rSeleccionado->setDisponible(false);
        lista.eliminar(rSeleccionado->getCedula());

        Delivery d(cliente.getCedula(),rSeleccionado->getCedula(),origen,destino,false);
        deliveries.push_back(d);

        cliente.setNumPedidos(cliente.getNumPedidos()+1);
    }

    void generarReporte() {
        std::ofstream reporte ("reporte_estadisticas.txt");

        if (!reporte.is_open()) {
            cout << "Error al abrir/crear archivo"<<endl;
        } else {
            reporte << "ESTADISTICAS DE LA JORNADA - SPEED DELIVERY" << endl;

            // generar vector de repartidores en orden descendente según el número de entregas

            std::list<Repartidor> rOrdenados = repartidores;

            rOrdenados.sort([](const Repartidor& r1, const Repartidor& r2) {
                return r1.getNumEntregas() > r2.getNumEntregas();
            });

            // generar vector de clientes en orden descendente según el número de pedidos que han realizado
            std::vector<Cliente>cOrdenados = clientes;

            std::sort(cOrdenados.begin(), cOrdenados.end(), [](const Cliente& c1, const Cliente& c2) {
                return c1.getNumPedidos() > c2.getNumPedidos();
            });

            reporte << left << "\n\nREPARTIDORES MÁS SELECCIONADOS:"<<endl;
            reporte << left << "|" << setfill('-') << setw(63) << right << "|" << endl ;
            reporte << left << setfill(' ') << "|" << setw(16) << "CÉDULA" << "|" << setw(30) << "NOMBRE"  << "|" << setw(16) << "N° ENTREGAS" << "|" << endl;
            reporte << left << "|" << setfill('-') << setw(63) << right << "|" << endl ;
            for (Repartidor& r: rOrdenados) {
                reporte << "|" << setfill(' ') << setw(15) << r.getCedula() << "|" << setw(30) << r.getNombre() << "|" << setw(15) << r.getNumEntregas() << "|" << endl;
            }
            reporte << "|" << setfill('-') << setw(63) << right << "|" << endl ;

            reporte << left << "\n\nCLIENTES FRECUENTES:"<<endl;
            reporte << left << "|" << setfill('-') << setw(63) << right << "|" << endl ;
            reporte << left << setfill(' ') << "|" << setw(16) << "CÉDULA" << "|" << setw(30) << "NOMBRE"  << "|" << setw(16) << "N° PEDIDOS" << "|" << endl;
            reporte << left << "|" << setfill('-') << setw(63) << right << "|" << endl ;
            for (Cliente& c: cOrdenados) {
                reporte << left << "|" << setfill(' ') << setw(15) << c.getCedula() << "|" << setw(30) << c.getNombre() << "|" << setw(15) << c.getNumPedidos() << "|" << endl;
            }
            reporte << left << "|" << setfill('-') << setw(63) << right << "|" << endl ;

            cout << "Reporte generado con éxito" << endl;
        }
        reporte.close();
    }

    void finalizarEntrega() {
        bool existe = false;
        std::string id;
        cout<<"Ingrese placa del vehículo o ID del repartidor: ";
        do {
            std::getline(std::cin, id);
        } while (id=="");

        Repartidor* r = buscarRepartidor(id);

        if (r==nullptr) {
            cout<< "Repartidor no encontrado."<<endl;
            return;
        }


        Sector destino;
        for (Delivery& d: deliveries ) {
            if (d.getRepartidorID() == r->getCedula() && !d.isCompletado()) {
                d.setCompletado(true);
                destino = d.getDestino();
                existe = true;
                break;
            }
        }

        if (!existe) {
            cout << "El repartidor no tiene entregas asignadas."<<endl;
            return;
        }

        r->setDisponible(true);
        r->setUbicacion(destino);
        r->setHoraLlegada(time(0));
        r->setNumEntregas(r->getNumEntregas()+1);
        cout<< "La entrega ha sido completada con éxito."<<endl;

        // insertamos en la lista de repartidores
        getRepartidoresSector(destino.getID()).insertar(r);
        // llamamos a la función auxiliar que revisa si, ahora que hay un repartidor disponible, pueda realizar un delivery
        // que se encuentre en la cola de espera si el sector coincide
        atenderDelivery(destino, *r);
    }

    // PERSISTENCIA DE DATOS

    void guardarClientes() {
        ofstream arc("clientes.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir/crear archivo" <<endl;
            return;
        }

        for (Cliente& c: clientes) {
            arc <<c.getCedula() << "|" <<  c.getNombre() << "|" << c.getTelefono() << "|"<< c.getNumPedidos() << endl;
        }
        arc.close();
    }

    void cargarClientes() {
        ifstream arc("clientes.txt");

        if (!arc.is_open()) {

            cout << "Error al abrir archivo" <<endl;
            return;
        }

        string linea;

        while (getline(arc, linea)) {
            stringstream ss(linea);
            string parte;
            std::string array[4];

            int i = 0;
            while (getline(ss, parte, '|')) {
                array[i] = parte;
                i++;
            }

            // Convertir la cadena de texto que contiene el número de pedidos a un entero
            int numPedidos = std::stoi(array[3]);
            Cliente c(array[0],array[1],array[2],numPedidos);
            clientes.push_back(c);
        }
    }

    void guardarRepartidores() {

        ofstream arc("repartidores.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir/crear archivo" <<endl;
            return;
        }

        for (Repartidor& r: repartidores) {
            arc << r.getCedula()<< "|" << r.getNombre() << "|" << r.getUbicacion().getID() << "|" << r.getPlaca() << "|" << r.getModelo() << "|" << r.getNumEntregas() << "|" << (r.isDisponible() ? "Disponible" : "Ocupado")<< endl;
        }
        arc.close();
    }


    void cargarRepartidores() {
        ifstream arc("repartidores.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir archivo" <<endl;
            return;
        }

        string linea;

        while (getline(arc, linea)) {
            stringstream ss(linea);
            string parte;
            std::string array[7];

            int i = 0;
            while (getline(ss, parte, '|')) {
                array[i] = parte;
                i++;
            }

            // Convertir la cadena de texto que contiene el número de pedidos a un entero
            int numEntregas = std::stoi(array[5]);

            bool disponible;
            if (array[6] == "Disponible") {
                disponible = true;
            } else {
                disponible = false;
            }

            Sector* sector = buscarSector(array[2]);
            if (sector == nullptr) {
                continue; // saltar esta línea
            }

            Repartidor r(array[0],array[1],*sector,array[3],array[4],numEntregas,disponible);
            repartidores.push_back(r);
        }
    }

    void guardarSectores() {
        ofstream arc("sectores.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir/crear archivo" <<endl;
            return;
        }

        for (Sector& s: sectores) {
            arc << s.getID() << "|" << s.getNombre() << endl;
        }
        arc.close();
    }

    void cargarSectores() {
        ifstream arc("sectores.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir archivo" <<endl;
            return;
        }

        string linea;

        while (getline(arc, linea)) {
            stringstream ss(linea);
            string parte;
            std::string array[2];

            int i = 0;
            while (getline(ss, parte, '|')) {
                array[i] = parte;
                i++;
            }
            Sector s(array[0],array[1]);
            sectores.push_back(s);
        }
        arc.close();
    }

    void guardarDeliveries() {
        ofstream arc("deliveries.txt");

        if (!arc.is_open()) {
            cout << "Error al abrir/crear archivo" <<endl;
            return;
        }

        for (Delivery& d: deliveries) {
            arc << d.getClienteID() << "|" << d.getRepartidorID() << "|" << d.getOrigen().getID() <<"|"<< d.getDestino().getID() << "|"<<(d.isCompletado() ? 1 : 0) <<endl;
        }
        arc.close();
    }

    void cargarDeliveries() {
        ifstream arc("deliveries.txt");
        if (!arc.is_open()) {
            cout << "Error al abrir archivo" <<endl;
            return;
        }

        string linea;
        while (getline(arc, linea)) {
            stringstream ss(linea);
            string parte;
            std::string array[5];
            int i = 0;
            while (getline(ss, parte, '|')) {
                array[i] = parte;
                i++;
            }

            Sector* origen = buscarSector(array[2]);
            if (origen == nullptr) {
                cout << "Error en el sector" <<endl;
                continue;
            }

            Sector* destino= buscarSector(array[3]);
            if (destino == nullptr) {
                cout << "Error en el sector" <<endl;
                continue;
            }

            bool completado = false;
            if (array[4] == "1") {
                completado = true;
            } else {
                completado = false;
            }

            Delivery d(array[0],array[1],*origen,*destino,completado);
            deliveries.push_back(d);
        }
    }

    bool sinDatos() const {
        return sectores.empty() && repartidores.empty() && clientes.empty();
    }

    void cargarDatosEjemplo() {

        // Sectores
        sectores.push_back(Sector("S1", "Barrio Obrero"));
        sectores.push_back(Sector("S2", "Pirineos"));
        sectores.push_back(Sector("S3", "Centro"));
        sectores.push_back(Sector("S4", "La Concordia"));
        sectores.push_back(Sector("S5", "Pueblo Nuevo"));

        // Repartidores
        repartidores.push_back(Repartidor("V1111111", "Carlos Ramirez", sectores[0], "ABC123", "Yamaha YBR", 0, true));
        repartidores.push_back(Repartidor("V2222222", "Luis Mendoza",sectores[1], "DEF456", "Suzuki AX100", 0, true));
        repartidores.push_back(Repartidor("V3333333", "Pedro Gomez",sectores[2], "GHI789", "Honda CG150", 0, true));
        repartidores.push_back(Repartidor("V4444444", "Andres Rojas",sectores[3], "JKL012", "Bera BR150", 0, true));
        repartidores.push_back(Repartidor("V5555555", "Tom Holland",sectores[4], "MNO345", "Yamaha Crypton", 0, true));
        repartidores.push_back(Repartidor("V6666666", "Jose Duran",sectores[0],"PQR678", "Empire Keeway", 0, true));
        repartidores.push_back(Repartidor("V7777777", "Ricardo Paez",sectores[1], "STU901", "Suzuki GN125", 0, true));
        repartidores.push_back(Repartidor("V8888888", "Daniel Sanchez",sectores[2], "VWX234", "Honda XR150", 0, true));

        // Clientes
        clientes.push_back(Cliente("V9999999", "Maria Martinez","04121234567", 0));
        clientes.push_back(Cliente("V1010101", "Taylor Swift","04147654321", 0));
        clientes.push_back(Cliente("V1212121", "Camila Carlosama","04248889999", 0));

        cout << "Datos de ejemplo precargados: " << sectores.size() << " sectores, " << repartidores.size() << " repartidores, " << clientes.size() << " clientes." << endl;
    }
};


// MENÚS

void menuServicioDiario(SistemaDelivery& sistema) {
    int opcion;
    sistema.distribuirRepartidores();

    do {

        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << "SPEED DELIVERY - SERVICIO DIARIO" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(40) << left << " 1. Actualizar ubicación de repartidor" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(40) << left << " 2. Solicitar envío" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Finalizar entrega" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 4. Volver" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;

        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                sistema.actualizarUbicacionRepartidor();
                break;
            } case 2: {
                sistema.solicitarDelivery();
                break;
            } case 3: {
                sistema.finalizarEntrega();
                break;
            } case 4: {
                break;
            } default:{
                cout<< "Opcion invalida"<<endl;
                break;
            }
        }

    } while (opcion != 4);
}

void clientesCRUD(SistemaDelivery& sistema) {

    int opcion;
    do {
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << "SPEED DELIVERY - CLIENTES" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 1. Agregar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 2. Modificar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Consultar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 4. Eliminar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 5. Volver" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;

        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                sistema.agregarCliente();
                break;
            } case 2: {
                sistema.modificarCliente();
                break;
            } case 3: {
                sistema.consultarCliente();
                break;
            } case 4: {
                sistema.eliminarCliente();
                break;
            } case 5: {
                break;
            } default: {
                cout<< "Opcion invalida"<<endl;
                break;
            }
        }
    } while (opcion != 5);
}

void sectoresCRUD(SistemaDelivery& sistema) {

    int opcion;
    do {
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << "SPEED DELIVERY - SECTORES" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 1. Agregar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 2. Modificar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Consultar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 4. Eliminar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 5. Volver" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                sistema.agregarSector();
                break;
            } case 2: {
                sistema.modificarSector();
                break;
            } case 3: {
                sistema.consultarSector();
                break;
            } case 4: {
                sistema.eliminarSector();
                break;
            } case 5: {
                break;
            } default: {
                cout<< "Opcion invalida"<<endl;
                break;
            }
        }

    } while (opcion != 5);
}

void repartidoresCRUD(SistemaDelivery& sistema) {

    int opcion;
    do {

        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << "\tSPEED DELIVERY - REPARTIDORES" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 1. Agregar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 2. Modificar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Consultar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 4. Eliminar" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 5. Volver" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;

        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                sistema.agregarRepartidor();
                break;
            } case 2: {
                sistema.modificarRepartidor();
                break;
            } case 3: {
                sistema.consultarRepartidor();
                break;
            } case 4: {
                sistema.eliminarRepartidor();
                break;
            } case 5: {
                break;
            } default: {
                cout<< "Opcion invalida"<<endl;
                break;
            }
        }

    } while (opcion != 5);

}

void menuGestion(SistemaDelivery& sistema) {
    int opcion;
    do {
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(40) << left << "SPEED DELIVERY - GESTIÓN" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 1. Clientes" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 2. Repartidores" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Sectores" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 4. Volver" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                clientesCRUD(sistema);
                break;
            } case 2: {
                repartidoresCRUD(sistema);
                break;
            } case 3: {
                sectoresCRUD(sistema);
                break;
            } case 4: {
                break;
            } default: {
                cout<< "Opcion inválida"<<endl;
            }
        }

    } while (opcion != 4);
}

void menuPrincipal(SistemaDelivery& sistema) {
    int opcion;

    // cargar datos de los archivos de texto
    sistema.cargarSectores();
    sistema.cargarClientes();
    sistema.cargarRepartidores();
    sistema.cargarDeliveries();

    // cargar datos
    if (sistema.sinDatos()) {
        sistema.cargarDatosEjemplo();
    }

    do {
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(40) << left << "SPEED DELIVERY - MENÚ PRINCIPAL" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 1. Servicio Diario" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(40) << left << " 2. Gestión" << right <<"|" << endl ;
        cout << "|" << setfill(' ') << setw(39) << left << " 3. Salir" << right <<"|" << endl ;
        cout << "|" << setfill('-') << setw(40) << right <<"|" << endl ;
        cout << "Elija la operación a realizar: ";
        opcion = leerOpcion();

        switch (opcion) {
            case 1: {
                menuServicioDiario(sistema);
                break;
            } case 2: {
                menuGestion(sistema);
                break;
            } case 3: {
                // guardar datos
                sistema.guardarSectores();
                sistema.guardarClientes();
                sistema.guardarRepartidores();
                sistema.guardarDeliveries();

                // generar txt de reporte
                sistema.generarReporte();
                cout << setfill('-') << setw(40) << "" << endl ;
                cout << "Gracias por usar el programa!" << endl;
                cout << setfill('-') << setw(40) << "" << endl ;
                break;
            } default: {
                cout<< "Opcion invalida"<<endl;
                break;
            }
        }

    } while (opcion != 3);
}



int main() {

    // sembrar semilla para generar números aleatorios
    srand(time(0));

    // Configurar consola a UTF-8 para que imprima acentos y caracteres especiales
    #ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);
    #endif

    // Crear objeto de la clase SistemaDelivery que contiene la lógica relacionada a los envíos
    SistemaDelivery sistema;

    // Mostrar menú principal
    menuPrincipal(sistema);

    return 0;
};