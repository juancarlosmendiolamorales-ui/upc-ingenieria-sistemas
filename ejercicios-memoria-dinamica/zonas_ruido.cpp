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

void liberar(float**& m, int f)
{
    for (int i = 0; i < f; i++)
    {
        delete[] m[i];
    }
    delete[] m;
    m = nullptr;
}

void generar(float**& m, int& f, int& c)
{
    if (m != nullptr)
    {
        liberar(m, f);
    }
    f = leer("cantidad de zonas (3 a 6): ", 3, 6);
    c = leer("cantidad de puntos de medicion (4 a 8): ", 4, 8);
    m = new float*[f];
    for (int i = 0; i < f; i++)
    {
        m[i] = new float[c];
        for (int j = 0; j < c; j++)
        {
            m[i][j] = aleatorio(400, 950) / 10.0f;
        }
    }
    cout << "matriz generada\n";
}

void mostrar(float** m, int f, int c)
{
    cout.setf(ios::fixed);
    cout.precision(1);
    for (int i = 0; i < f; i++)
    {
        cout << "zona " << i + 1 << ": ";
        for (int j = 0; j < c; j++)
        {
            cout << m[i][j] << "  ";
        }
        cout << "\n";
    }
}

void promedios(float** m, int f, int c)
{
    double total = 0;
    double* prom = new double[f];
    for (int i = 0; i < f; i++)
    {
        double suma = 0;
        for (int j = 0; j < c; j++)
        {
            suma = suma + m[i][j];
        }
        prom[i] = suma / c;
        total = total + suma;
    }
    double general = total / (f * c);
    cout.setf(ios::fixed);
    cout.precision(2);
    cout << "promedio general: " << general << " db\n";
    bool hay = false;
    for (int i = 0; i < f; i++)
    {
        if (prom[i] > general)
        {
            cout << "zona " << i + 1 << " con promedio " << prom[i] << " db\n";
            hay = true;
        }
    }
    if (!hay)
    {
        cout << "ninguna zona esta por encima del promedio\n";
    }
    delete[] prom;
}

void criticas(float** m, int f, int c)
{
    int* cuenta = new int[f];
    int mayor = 0;
    for (int i = 0; i < f; i++)
    {
        cuenta[i] = 0;
        for (int j = 0; j < c; j++)
        {
            if (m[i][j] > 75.0f)
            {
                cuenta[i]++;
            }
        }
        if (cuenta[i] > mayor)
        {
            mayor = cuenta[i];
        }
    }
    if (mayor == 0)
    {
        cout << "ninguna zona tiene mediciones criticas\n";
    }
    else
    {
        cout << "mayor cantidad de mediciones criticas: " << mayor << "\n";
        for (int i = 0; i < f; i++)
        {
            if (cuenta[i] == mayor)
            {
                cout << "zona " << i + 1 << "\n";
            }
        }
    }
    delete[] cuenta;
}

void eliminar(float**& m, int& f, int c)
{
    if (f <= 3)
    {
        cout << "no se puede eliminar, minimo 3 zonas\n";
        return;
    }
    int pos = leer("posicion de la zona a eliminar: ", 1, f);
    float** nueva = new float*[f - 1];
    int k = 0;
    for (int i = 0; i < f; i++)
    {
        if (i != pos - 1)
        {
            nueva[k] = new float[c];
            for (int j = 0; j < c; j++)
            {
                nueva[k][j] = m[i][j];
            }
            k++;
        }
    }
    liberar(m, f);
    m = nueva;
    f--;
    mostrar(m, f, c);
}

int main()
{
    float** m = nullptr;
    int f = 0;
    int c = 0;
    int opcion;
    do
    {
        cout << "\n1. generar matriz de niveles de ruido\n";
        cout << "2. mostrar matriz de niveles de ruido\n";
        cout << "3. mostrar promedio general y zonas sobre el promedio\n";
        cout << "4. mostrar zonas con mas mediciones criticas\n";
        cout << "5. eliminar una zona\n";
        cout << "6. salir\n";
        opcion = leer("opcion: ", 1, 6);
        if (opcion == 1)
        {
            generar(m, f, c);
        }
        else if (opcion >= 2 && opcion <= 5 && m == nullptr)
        {
            cout << "primero debe generar la matriz\n";
        }
        else if (opcion == 2)
        {
            mostrar(m, f, c);
        }
        else if (opcion == 3)
        {
            promedios(m, f, c);
        }
        else if (opcion == 4)
        {
            criticas(m, f, c);
        }
        else if (opcion == 5)
        {
            eliminar(m, f, c);
        }
    } while (opcion != 6);
    if (m != nullptr)
    {
        liberar(m, f);
    }
    return 0;
}