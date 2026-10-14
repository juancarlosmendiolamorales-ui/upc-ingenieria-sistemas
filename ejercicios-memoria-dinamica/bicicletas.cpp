#include <iostream>
using namespace std;

unsigned int semilla = 2463534242u;

int aleatorio(int a, int b)
{
    semilla = semilla * 1664525u + 1013904223u;
    return a + (semilla >> 8) % (b - a + 1);
}

int leer(const char* mensaje, int minimo, int maximo)
{
    int x;
    cout << mensaje;
    while (!(cin >> x) || x < minimo || x > maximo)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "dato no valido, intente de nuevo: ";
    }
    return x;
}

bool repetido(int* codigos, int n, int c)
{
    for (int i = 0; i < n; i++)
    {
        if (codigos[i] == c)
        {
            return true;
        }
    }
    return false;
}

void liberar(int*& codigos, int*& distancias, int*& tiempos)
{
    delete[] codigos;
    delete[] distancias;
    delete[] tiempos;
    codigos = nullptr;
    distancias = nullptr;
    tiempos = nullptr;
}

void generar(int*& codigos, int*& distancias, int*& tiempos, int& n)
{
    if (codigos != nullptr)
    {
        liberar(codigos, distancias, tiempos);
    }
    n = leer("cantidad de bicicletas (5 a 20): ", 5, 20);
    codigos = new int[n];
    distancias = new int[n];
    tiempos = new int[n];
    for (int i = 0; i < n; i++)
    {
        int c;
        do
        {
            c = aleatorio(100, 999);
        } while (repetido(codigos, i, c));
        codigos[i] = c;
        distancias[i] = aleatorio(10, 100);
        tiempos[i] = aleatorio(2, 10);
    }
    cout << "datos generados\n";
}

void mostrar(int* codigos, int* distancias, int* tiempos, int n)
{
    cout.setf(ios::fixed);
    cout.precision(2);
    cout << "pos  codigo  distancia  tiempo  velocidad\n";
    for (int i = 0; i < n; i++)
    {
        double v = (double)distancias[i] / tiempos[i];
        cout << i + 1 << "    " << codigos[i] << "     " << distancias[i] << "         " << tiempos[i] << "       " << v << "\n";
    }
}

void mayorvelocidad(int* codigos, int* distancias, int* tiempos, int n)
{
    int m = 0;
    for (int i = 1; i < n; i++)
    {
        if (distancias[i] * tiempos[m] > distancias[m] * tiempos[i])
        {
            m = i;
        }
    }
    cout.setf(ios::fixed);
    cout.precision(2);
    cout << "mayor velocidad: " << (double)distancias[m] / tiempos[m] << " km/h\n";
    for (int i = 0; i < n; i++)
    {
        if (distancias[i] * tiempos[m] == distancias[m] * tiempos[i])
        {
            cout << "codigo " << codigos[i] << ", distancia " << distancias[i] << ", tiempo " << tiempos[i] << "\n";
        }
    }
}

void insertar(int*& codigos, int*& distancias, int*& tiempos, int& n)
{
    if (n >= 20)
    {
        cout << "ya hay 20 bicicletas, no se puede insertar\n";
        return;
    }
    int pos = leer("posicion (1 a n+1): ", 1, n + 1);
    int c = leer("codigo (100 a 999): ", 100, 999);
    while (repetido(codigos, n, c))
    {
        c = leer("codigo repetido, escriba otro (100 a 999): ", 100, 999);
    }
    int d = leer("distancia (10 a 100): ", 10, 100);
    int t = leer("tiempo (2 a 10): ", 2, 10);

    int* nc = new int[n + 1];
    int* nd = new int[n + 1];
    int* nt = new int[n + 1];
    for (int i = 0; i < n; i++)
    {
        int j = i;
        if (i >= pos - 1)
        {
            j = i + 1;
        }
        nc[j] = codigos[i];
        nd[j] = distancias[i];
        nt[j] = tiempos[i];
    }
    nc[pos - 1] = c;
    nd[pos - 1] = d;
    nt[pos - 1] = t;

    liberar(codigos, distancias, tiempos);
    codigos = nc;
    distancias = nd;
    tiempos = nt;
    n++;
    mostrar(codigos, distancias, tiempos, n);
}

void ordenar(int* codigos, int* distancias, int* tiempos, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (distancias[j] < distancias[j + 1])
            {
                int aux = codigos[j];
                codigos[j] = codigos[j + 1];
                codigos[j + 1] = aux;
                aux = distancias[j];
                distancias[j] = distancias[j + 1];
                distancias[j + 1] = aux;
                aux = tiempos[j];
                tiempos[j] = tiempos[j + 1];
                tiempos[j + 1] = aux;
            }
        }
    }
    mostrar(codigos, distancias, tiempos, n);
}

int main()
{
    int* codigos = nullptr;
    int* distancias = nullptr;
    int* tiempos = nullptr;
    int n = 0;
    int opcion;
    do
    {
        cout << "\n1. generar datos de bicicletas\n";
        cout << "2. mostrar todas las bicicletas\n";
        cout << "3. mostrar bicicletas con mayor velocidad\n";
        cout << "4. insertar una bicicleta\n";
        cout << "5. ordenar por distancia descendente\n";
        cout << "6. salir\n";
        opcion = leer("opcion: ", 1, 6);
        if (opcion == 1)
        {
            generar(codigos, distancias, tiempos, n);
        }
        else if (opcion >= 2 && opcion <= 5 && codigos == nullptr)
        {
            cout << "primero debe generar los datos\n";
        }
        else if (opcion == 2)
        {
            mostrar(codigos, distancias, tiempos, n);
        }
        else if (opcion == 3)
        {
            mayorvelocidad(codigos, distancias, tiempos, n);
        }
        else if (opcion == 4)
        {
            insertar(codigos, distancias, tiempos, n);
        }
        else if (opcion == 5)
        {
            ordenar(codigos, distancias, tiempos, n);
        }
    } while (opcion != 6);
    liberar(codigos, distancias, tiempos);
    return 0;
}