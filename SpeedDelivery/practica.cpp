#include <cstring>
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

class Estudiante {
private:
    char id[15];
    char nombre[30];
    int edad;
    int total_uc;
    double promedio;

public:

    // Constructor por defecto vacio
    Estudiante() {
        id[0] = '\0';
        nombre[0] = '\0';
        edad = 0;
        promedio = 0;
        total_uc = 0;
    };

    // Constructir parametrico
    Estudiante(char *id, char *nombre, int edad, double promedio, int total_uc){
        strcpy(this->id, id);
        strcpy(this->nombre, nombre);
        this->edad = edad;
        this->total_uc = total_uc;
        this->promedio = promedio;
    }

    // Getters
    char* get_id() {return id;}
    char* get_nombre() {return nombre;}
    int get_edad() {return edad;}
    int get_total_uc() {return total_uc;}
    double get_promedio() {return promedio;}

    // Setters
    void set_nombre(char *nombre) {strcpy(this->nombre, nombre);}
    void set_edad(int edad) {this->edad = edad;}
    void set_total_uc(int total_uc) {this->total_uc = total_uc;}
    void set_promedio(double promedio) {this->promedio = promedio;}

    // Método de impresion
    void imprimir() { cout <<id<<"\t"<<nombre<<"\t"<<edad<<"\t"<<promedio<<"\t"<<total_uc<<endl;}

};

int main() {
    Estudiante buf;
    fstream arc, temp;

    // Mostrar menu principal
    int ancho=36;
    int opcion;
    do {
        // Mostrar menu
        cout << "|"<< setfill('-')<< std::setw(36) << right <<"|"<< endl;
        cout << "|"<< left << setfill(' ') << std::setw(ancho-1)<< " == REGISTRO ESTUDIANTIL - UNET ==" << right <<"|"<< endl;
        cout << left << "|"<< setfill('-')<< std::setw(ancho)                                     << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ') << std::setw(ancho-1) << " 1. Crear archivo vacio"   << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 2. Agregar"                << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 3. Consultar"              << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 4. Listar"                 << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 5. Modificar"              << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 6. Eliminar"               << right<<"|"<< endl;
        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " 7. Salir"                  << right<<"|"<< endl;
        cout << "|"<< setfill('-')<< std::setw(36) << right <<"|"<< endl;

        cout << "Ingresar opcion: ";
        cin >> opcion;
        cin.ignore();
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1: {
                // Crear archivo
                arc.clear();
                arc.open("estudiantes.dat", ios::binary | ios::out);

                if (!arc.is_open()) {
                    cout << "Error al abrir/crear archivo"<<endl;
                    break;
                } else {
                    cout << "El archivo vacio ha sido creado con exito."<<endl;
                    arc.close();
                }
                break;
            }
            case 2: {
                // Registrar estudiante
                arc.clear();
                arc.open("estudiantes.dat", ios::binary | ios::app);

                char id[15];
                char nombre[30];
                int edad;
                int total_uc;
                double promedio;

                cout << "A continuacion ingrese los datos del estudiante ..."<<endl;

                cout << "ID: ";
                cin >> id;
                cin.ignore();

                cout << "Nombre: ";
                cin.getline(nombre,30);

                cout << "Edad: ";
                cin >> edad;

                cout << "Promedio: ";
                cin >> promedio;

                cout << "Total UC Aprobadas: ";
                cin >> total_uc;

                Estudiante buf = Estudiante(id, nombre, edad, promedio, total_uc);

                if (arc.is_open()) {

                    arc.write((char*)&buf, sizeof(buf));
                    arc.close();

                    system("cls");

                    cout << "El estudiante ha sido registrado con éxito." << endl;

                } else {
                    cout << "Error al abrir/crear archivo"<<endl;
                }
                system("pause");
                break;
            }
            case 3: {
                // Consultar
                arc.clear();
                char id_consulta[15];
                bool existe = false;

                cout << "Ingresar ID: ";
                cin >> id_consulta;

                arc.open("estudiantes.dat", ios::binary | ios::in);

                if (!arc.is_open()) {
                    cout << "Error al abrir/crear archivo"<<endl;
                    system("pause");
                    break;
                }

                while (arc.read((char*)&buf, sizeof(buf))) {
                    if (strcmp(id_consulta, buf.get_id()) == 0) {
                        existe = true;
                        cout << left << "|"<< setfill('-')<< std::setw(ancho) << right <<"|"<< endl;
                        cout << left << "|"<< setfill(' ')<< std::setw(ancho-1) << " DATOS ACADEMICOS"<< right <<"|"<< endl;
                        cout << left << "|"<< setfill('-')<< std::setw(ancho) << right <<"|"<< endl;
                        cout << left << "| "<< setfill(' ') << std::setw(ancho-6) << "ID: " << buf.get_id()  << right<<" |"<< endl;
                        cout << left << "| "<< setfill(' ') << std::setw(ancho-6) << "Nombre: " << buf.get_nombre()  << right<<" |"<< endl;
                        cout << left << "| "<< setfill(' ') << std::setw(ancho-5) << "Edad: " << buf.get_edad()<< right<<" |"<< endl;
                        cout << left << "| "<< setfill(' ') << std::setw(ancho-7) << "Indice Academico: " << buf.get_promedio()  << right<<" |"<< endl;
                        cout << left << "| "<< setfill(' ') << std::setw(ancho-5) << "UC Aprobadas: "<< buf.get_total_uc() << right<<" |"<< endl;
                        cout << left << "|"<< setfill('-')<< std::setw(ancho) << right <<"|"<< endl;
                    }
                }

                if (!existe) {
                    cout << "Estudiante no encontrado."<<endl;
                }
                arc.close();
                system("pause");
                system("cls");
                break;
            }
            case 4: {
                //listar

                arc.clear();
                arc.open("estudiantes.dat", ios::binary | ios::in);

                if (!arc.is_open()) {
                    cout << "Error al abrir/crear archivo"<<endl;
                    system("pause");
                    break;
                }

                cout <<"id"<<"\t"<<"nombre"<<"\t"<<"edad"<<"\t"<<"promedio"<<"\t"<<"total_uc"<<endl;
                while (arc.read((char*)&buf, sizeof(buf))) {
                    buf.imprimir();
                }

                arc.close();
                system("pause");
                break;
            }

            case 5: {
                // Modificar registro
                arc.clear();

                char id[15];
                char nombre[30];
                int edad;
                int total_uc;
                double promedio;

                bool encontrado = false;

                char id_modificar[15];
                cout << "Ingrese el ID del estudiante a modificar: ";

                cin >> id_modificar;
                cin.getline(nombre,30);
                cin.ignore();

                arc.open("estudiantes.dat", ios::binary | ios::in | ios::out);

                if (!arc.is_open()) {
                    cout << "Error al abrir/crear archivo"<<endl;
                }

                while (arc.read((char*)&buf, sizeof(buf))) {
                    if (strcmp(id_modificar, buf.get_id()) == 0) {
                        encontrado = true;

                        cout << "A continuacion ingrese los datos del estudiante ..."<<endl;

                        cout << "Nombre: ";
                        cin.getline(nombre,30);
                        buf.set_nombre(nombre);

                        cout << "Edad: ";
                        cin >> edad;
                        buf.set_edad(edad);

                        cout << "Promedio: ";
                        cin >> promedio;
                        buf.set_promedio(promedio);

                        cout << "Total UC Aprobadas: ";
                        cin >> total_uc;
                        buf.set_total_uc(total_uc);

                        arc.seekp(-(long) sizeof(buf), ios::cur);
                        arc.write((char*) &buf, sizeof(buf));
                        break;
                    }
                }

                if (!encontrado) {
                    cout <<"No se ha encontrado el estudiante."<< endl;
                } else {
                    cout << "Los datos del estudiante han sido modificados exitosamente"<<endl;
                }
                arc.close();
                system("pause");
                break;
            }

            case 6:
                // eliminar
                arc.clear();

                char id_consulta[15];
                bool existe = false;
                cout << "Ingrese el ID del estudiante a consultar: ";
                cin >> id_consulta;
                cin.ignore();

                arc.open("estudiantes.dat", ios::binary | ios::in);
                temp.open("temp.dat", ios::binary | ios::out);

                while (arc.read((char*)&buf, sizeof(buf))) {
                    if (strcmp(id_consulta, buf.get_id()) != 0) {
                        temp.write((char*) &buf, sizeof(buf));
                    }
                }

                arc.close();
                temp.close();

                remove("estudiantes.dat");
                rename("temp.dat", "estudiantes.dat");

                cout <<"El estudiante ha sido eliminado."<<endl;
                system("pause");
                break;
            }

    } while (opcion !=7);
};