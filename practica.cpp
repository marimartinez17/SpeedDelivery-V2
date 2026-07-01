#include <fstream>
#include <iostream>

using namespace std;

// Sector (clase para ubicaciones)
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

        void setNombre(const std::string& nombre) {
            this->nombre = nombre;
        }

        const std::string& getID() const {
            return this->id;
        }
        const std::string& getNombre() const{
            return this->nombre;
        }

        void imprimir() const{
            cout<<"\t"<<this->id<<"\t"<<this->nombre<<endl;
        };
};

// Clase Padre para personas
class Persona {
    private:
        std::string cedula;
        std::string nombre;
        Sector sector;

    public:
        Persona() : sector() {
            this->cedula = "";
            this->nombre = "";
        }

        Persona(const std::string& cedula,const std::string& nombre, const Sector& sector) : sector(sector){
            this->cedula=cedula;
            this->nombre = nombre;
        }
        void setNombre(const std::string& nombre) {
            this->nombre = nombre;
        }

        void setSector(const Sector& sector) {
            this->sector = sector;
        }

        const std::string& getCedula() const{
            return this->cedula;
        }
        const std::string& getNombre() const{
            return this->nombre;
        }

        const Sector& getSector() const {
            return this->sector;
        }

        virtual void imprimir() const {
            cout<<"\t"<<this->cedula<<"\t"<<this->nombre<<"\t"<<this->getSector().getNombre();
        }

        virtual ~Persona() {}
};

class Repartidor: public Persona {
    private:
        std::string placa;
        std::string modeloMoto;
        bool disponible;
    public:

    Repartidor(): Persona() {
        this->placa = "";
        this->modeloMoto = "";
        this->disponible = false;
    }

    Repartidor(const std::string& cedula, const std::string& nombre, const Sector& sector,const  std::string& placa, const std::string& modeloMoto, bool disponible) :
    Persona(cedula, nombre, sector) {
        this->placa = placa;
        this->modeloMoto = modeloMoto;
        this->disponible = disponible;
    }

    // setters
    void setPlaca(const std::string& placa) {
        this->placa= placa;
    }
    void setModeloMoto(const std::string& modeloMoto) {
        this->modeloMoto= modeloMoto;
    }
    void setDisponible(bool disponible) {
        this->disponible = disponible;
    }

    //getters
    const std::string& getPlaca() const{
        return this->placa;
    }
    const std::string& getModeloMoto() const{
        return this->modeloMoto;
    }
    bool isDisponible() const{
        return this->disponible;
    }

    // método de salida
    void imprimir() const override {
        Persona::imprimir();
        cout<<"\t"<<this->placa<<"\t"<<this->modeloMoto<<"\t"<<(this->disponible ? "Disponible" : "Ocupado")<<endl;
    }
};

class Cliente: public Persona {
    private:
    std::string telefono;
    public:
    Cliente(): Persona() {
        this->telefono = "";
    }
        Cliente(const std::string& cedula,const std::string& nombre, const Sector& sector, const std::string& telefono) :
        Persona(cedula,nombre,sector) {
        this->telefono=telefono;
    }

    void setTelefono(const std::string& telefono) {
        this->telefono=telefono;
    }

    const std::string& getTelefono() const{
        return this->telefono;
    }

    void imprimir() const override {
        Persona::imprimir();
        cout<<"\t"<<this->telefono<<endl;
    }
};

int main() {

};