#include <iostream>

using namespace std;

void registrarCliente(int* codigos, int* edades, int* membresias,
    int* asistencias, int& cantidadClientes, int maxClientes);

void mostrarClientes(int* codigos, int* edades, int* membresias,
    int* asistencias, int cantidadClientes);

void mostrarHorarios(int** horarios, int cantidadHorarios);

void registrarIngreso(int* codigos, int* asistencias,
    int cantidadClientes, int** horarios, int cantidadHorarios);

void horarioMasConcurrido(int** horarios, int cantidadHorarios);

void clientesActivos(int* codigos, int* asistencias,
    int cantidadClientes);

void promedioAsistencia(int* asistencias, int cantidadClientes);

void reporteAsistenciaDiaria(int* codigos, int* asistencias,
    int cantidadClientes, int** horarios, int cantidadHorarios);

void horariosDisponibles(int** horarios, int cantidadHorarios);

void totalClientes(int cantidadClientes);

int main()
{
    int maxClientes;

    cout << "=====================================\n";
    cout << " SISTEMA INTELIGENTE DE GIMNASIO\n";
    cout << "=====================================\n";

   do {
    cout << "\nIngrese cantidad maxima de clientes: ";
    cin >> maxClientes;
    } while (maxClientes <= 0);

    int* codigos = new int[maxClientes];
    int* edades = new int[maxClientes];
    int* membresias = new int[maxClientes];
    int* asistencias = new int[maxClientes];

    int cantidadClientes = 0;

    int cantidadHorarios;
    do {
    cout << "Ingrese cantidad de horarios: ";
    cin >> cantidadHorarios;
    } while (cantidadHorarios <= 0);

    int** horarios = new int*[cantidadHorarios];

    for (int i = 0; i < cantidadHorarios; i++)
        horarios[i] = new int[3];

    cout << "\n===== REGISTRO DE HORARIOS =====\n";

    for (int i = 0; i < cantidadHorarios; i++)
    {
    cout << "\nHorario " << i + 1 << endl;

    do {
        cout << "Ingrese hora: ";
        cin >> horarios[i][0];
    } while (horarios[i][0] < 0 || horarios[i][0] > 23);

    do {
        cout << "Ingrese capacidad maxima: ";
        cin >> horarios[i][1];
    } while (horarios[i][1] <= 0);

    horarios[i][2] = 0;
    }

    int opcion;

    do
    {
        cout << "\n\n=====================================\n";
        cout << "          MENU PRINCIPAL\n";
        cout << "=====================================\n";
        cout << "1. Registrar cliente\n";
        cout << "2. Mostrar clientes\n";
        cout << "3. Mostrar matriz de horarios\n";
        cout << "4. Registrar ingreso\n";
        cout << "5. Horario mas concurrido\n";
        cout << "6. Clientes activos\n";
        cout << "7. Promedio de asistencia\n";
        cout << "8. Reporte asistencia diaria\n";
        cout << "9. Horarios disponibles\n";
        cout << "10. Total clientes\n";
        cout << "0. Salir\n";

        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            registrarCliente(codigos, edades, membresias, asistencias,
                cantidadClientes, maxClientes);
            break;
        case 2:
            mostrarClientes(codigos, edades, membresias, asistencias,
                cantidadClientes);
            break;
        case 3:
            mostrarHorarios(horarios, cantidadHorarios);
            break;
        case 4:
            registrarIngreso(codigos, asistencias, cantidadClientes,
                horarios, cantidadHorarios);
            break;
        case 5:
            horarioMasConcurrido(horarios, cantidadHorarios);
            break;
        case 6:
            clientesActivos(codigos, asistencias, cantidadClientes);
            break;
        case 7:
            promedioAsistencia(asistencias, cantidadClientes);
            break;
        case 8:
            reporteAsistenciaDiaria(codigos, asistencias, cantidadClientes,
                horarios, cantidadHorarios);
            break;
        case 9:
            horariosDisponibles(horarios, cantidadHorarios);
            break;
        case 10:
            totalClientes(cantidadClientes);
            break;
        case 0:
            cout << "\nCerrando sistema...\n";
            break;
        default:
            cout << "\nOpcion incorrecta.\n";
        }

    } while (opcion != 0);

    delete[] codigos;
    delete[] edades;
    delete[] membresias;
    delete[] asistencias;

    for (int i = 0; i < cantidadHorarios; i++)
        delete[] horarios[i];

    delete[] horarios;

    cout << "\nPrograma finalizado.\n";
    return 0;
}

void registrarCliente(int* codigos, int* edades, int* membresias,
    int* asistencias, int& cantidadClientes, int maxClientes)
{
    if (cantidadClientes >= maxClientes)
    {
        cout << "\nNo se pueden registrar mas clientes.\n";
        return;
    }

    int codigo;
    int edad;
    int membresia;
    int repetido = 0;

    cout << "\n===== REGISTRO DE CLIENTE =====\n";
    cout << "Ingrese codigo del cliente: ";
    cin >> codigo;

    for (int i = 0; i < cantidadClientes; i++)
    {
        if (codigos[i] == codigo)
        {
            repetido = 1;
        }
    }

    if (repetido == 1)
    {
        cout << "El codigo ya se encuentra registrado.\n";
        return;
    }

    cout << "Ingrese edad: ";
    cin >> edad;

    if (edad <= 0)
    {
        cout << "Edad incorrecta.\n";
        return;
    }

    cout << "\nTIPO DE MEMBRESIA\n";
    cout << "1. Mensual\n";
    cout << "2. Trimestral\n";
    cout << "3. Anual\n";
    cout << "Seleccione: ";
    cin >> membresia;

    if (membresia < 1 || membresia > 3)
    {
        cout << "Tipo de membresia incorrecto.\n";
        return;
    }

    codigos[cantidadClientes] = codigo;
    edades[cantidadClientes] = edad;
    membresias[cantidadClientes] = membresia;
    asistencias[cantidadClientes] = 0;

    cantidadClientes++;
    cout << "\nCliente registrado correctamente.\n";
}

void mostrarClientes(int* codigos, int* edades, int* membresias,
    int* asistencias, int cantidadClientes)
{
    if (cantidadClientes == 0)
    {
        cout << "\nNo existen clientes registrados.\n";
        return;
    }

    cout << "\n===== LISTA DE CLIENTES =====\n";

    for (int i = 0; i < cantidadClientes; i++)
    {
        cout << "\nCliente " << i + 1 << endl;
        cout << "Codigo: " << codigos[i] << endl;
        cout << "Edad: " << edades[i] << endl;
        cout << "Membresia: ";

        if (membresias[i] == 1)
            cout << "Mensual";
        else if (membresias[i] == 2)
            cout << "Trimestral";
        else
            cout << "Anual";

        cout << endl;
        cout << "Asistencias: " << asistencias[i] << endl;
    }
}

void mostrarHorarios(int** horarios, int cantidadHorarios)
{
    cout << "\n===== MATRIZ DE HORARIOS =====\n";
    cout << "HORARIO - CAPACIDAD - ASISTENTES\n";

    for (int i = 0; i < cantidadHorarios; i++)
    {
        cout << horarios[i][0] << ":00 - "
             << horarios[i][1] << " - "
             << horarios[i][2] << endl;
    }
}

void registrarIngreso(int* codigos, int* asistencias,
    int cantidadClientes, int** horarios, int cantidadHorarios)
{
    if (cantidadClientes == 0)
    {
        cout << "\nNo existen clientes registrados.\n";
        return;
    }

    int codigo;
    int posicionCliente = -1;

    cout << "\n===== CONTROL DE INGRESO =====\n";
    cout << "Ingrese codigo del cliente: ";
    cin >> codigo;

    for (int i = 0; i < cantidadClientes; i++)
    {
        if (codigos[i] == codigo)
            posicionCliente = i;
    }

    if (posicionCliente == -1)
    {
        cout << "Cliente no encontrado.\n";
        return;
    }

    cout << "\nHORARIOS DISPONIBLES\n";

    int hayDisponibles = 0;

 for (int i = 0; i < cantidadHorarios; i++)
 {
    if (horarios[i][2] < horarios[i][1])
    {
        cout << i + 1 << ". " << horarios[i][0] << ":00"
             << " - Cupos: " << horarios[i][1] - horarios[i][2] << endl;

        hayDisponibles = 1;
    }
 }

 if (hayDisponibles == 0)
 {
    cout << "No existen horarios disponibles.\n";
    return;
 }

    int opcionHorario;
    cout << "\nSeleccione horario: ";
    cin >> opcionHorario;

    if (opcionHorario < 1 || opcionHorario > cantidadHorarios)
    {
        cout << "Horario incorrecto.\n";
        return;
    }

    int posicionHorario = opcionHorario - 1;

    if (horarios[posicionHorario][2] >= horarios[posicionHorario][1])
    {
        cout << "\nEl horario alcanzo su capacidad maxima.\n";
        return;
    }
 if (asistencias[posicionCliente] > 0)
 {
    cout << "\nEl cliente ya registro su ingreso.\n";
    return;
 }
    horarios[posicionHorario][2]++;
    asistencias[posicionCliente]++;

    cout << "\nIngreso registrado correctamente.\n";
    cout << "Asistentes actuales: "
         << horarios[posicionHorario][2] << "/"
         << horarios[posicionHorario][1] << endl;
}

void horarioMasConcurrido(int** horarios, int cantidadHorarios)
{
    if (cantidadHorarios == 0)
    return;
    int mayor = horarios[0][2];
    int posicion = 0;

    for (int i = 1; i < cantidadHorarios; i++)
    {
        if (horarios[i][2] > mayor)
        {
            mayor = horarios[i][2];
            posicion = i;
        }
    }

    cout << "\n===== HORARIO MAS CONCURRIDO =====\n";
    cout << "Horario: " << horarios[posicion][0] << ":00\n";
    cout << "Cantidad de asistentes: " << mayor << endl;
}

void clientesActivos(int* codigos, int* asistencias, int cantidadClientes)
{
    int activos = 0;
    cout << "\n===== CLIENTES ACTIVOS =====\n";

    for (int i = 0; i < cantidadClientes; i++)
    {
        if (asistencias[i] > 0)
        {
            cout << "Cliente codigo: " << codigos[i]
                 << " - Asistencias: " << asistencias[i] << endl;
            activos++;
        }
    }

    cout << "\nTotal clientes activos: " << activos << endl;
}

void promedioAsistencia(int* asistencias, int cantidadClientes)
{
    if (cantidadClientes == 0)
    {
        cout << "\nNo existen clientes registrados.\n";
        return;
    }

    int totalAsistencias = 0;

    for (int i = 0; i < cantidadClientes; i++)
        totalAsistencias = totalAsistencias + asistencias[i];

    double promedio = (double)totalAsistencias / cantidadClientes;

    cout << "\n===== PROMEDIO DE ASISTENCIA =====\n";
    cout << "Total asistencias: " << totalAsistencias << endl;
    cout << "Total clientes: " << cantidadClientes << endl;
    cout << "Promedio: " << promedio << endl;
}

void reporteAsistenciaDiaria(int* codigos, int* asistencias,
    int cantidadClientes, int** horarios, int cantidadHorarios)
{
    cout << "\n===== REPORTE DE ASISTENCIA DIARIA =====\n";
    int total = 0;

    cout << "\nASISTENCIA POR CLIENTE\n";

    for (int i = 0; i < cantidadClientes; i++)
    {
        cout << "Cliente " << codigos[i]
             << " -> " << asistencias[i] << " asistencia(s)\n";
        total = total + asistencias[i];
    }

    cout << "\nASISTENCIA POR HORARIO\n";

    for (int i = 0; i < cantidadHorarios; i++)
    {
        cout << horarios[i][0] << ":00 -> "
             << horarios[i][2] << " asistentes\n";
    }

    cout << "\nTotal de ingresos registrados: " << total << endl;
}

void horariosDisponibles(int** horarios, int cantidadHorarios)
{
    cout << "\n===== HORARIOS DISPONIBLES =====\n";

    for (int i = 0; i < cantidadHorarios; i++)
    {
        int disponible = horarios[i][1] - horarios[i][2];
        cout << horarios[i][0] << ":00";

        if (disponible > 0)
            cout << " - Disponible - Cupos: " << disponible;
        else
            cout << " - LLENO";

        cout << endl;
    }
}

void totalClientes(int cantidadClientes)
{
    cout << "\n===== TOTAL CLIENTES =====\n";
    cout << "Clientes registrados: " << cantidadClientes << endl;
}
