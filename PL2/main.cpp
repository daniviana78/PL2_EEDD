#include <iostream>

#include <ctime>
#include <iomanip>

#include "napoli.h"
#include "arboles.h"
#include "listas_dobles.h"

using namespace std;

int main()
{
    srand(time(NULL));

    ArbolABB arbol;
    int ids[N_CENTROS];
    Venta ventas[N_VENTAS];
    int contador = 0;

    cout << "Creando el ABB con " << N_CENTROS << " centros:" << endl;
    generarCentros(arbol, ids);
    cout << "Arbol inicial:" << endl;
    arbol.InOrden(mostrarCentro);

    cout << endl << "Ventas nuevas:" << endl;
    cout << "|" << setw(10) << "ID Centro" << "|" << setw(9) << "ID Venta" << "|"
         << setw(8) << "Pizza" << "|" << setw(12) << "Categoria" << "|"
         << setw(9) << "Unidades" << "|" << setw(11) << "Fecha" << "|" << endl;
    cout << "------------------------------------------------------------------" << endl;

    for (int i= 0; i < N_VENTAS; i++)
    {
        Venta v= generarVenta(ids[rand() % N_CENTROS], contador);
        ventas[i] = v;
        contador++;
        mostrarVenta(ventas[i]);
    }

    cout << "Pulse Enter para distribuir las ventas";
    cin.get();

    for (int i = 0; i < N_VENTAS; i++)
    {
        if (arbol.Buscar(ventas[i].id_centro) == true){
            CentroVenta *c = arbol.DatoActual();
            c->lista_ventas->insertarNodo(ventas[i], 'f');
        }
    }

    cout << endl << "Ventas distribuidas. Estado del arbol:" << endl;
    arbol.InOrden(mostrarCentro);

    int opcion;
    do
    {
        cout << endl << "Menu del programa:" << endl;
        cout << "Opciones disponibles:" << endl;
        cout << "1- Insertar un centro." << endl;
        cout << "2- Borrar un centro." << endl;
        cout << "3- Mostrar las ventas de un centro." << endl;
        cout << "4- Buscar una venta." << endl;
        cout << "5- Extraer una venta." << endl;
        cout << "6- Trasladar una venta a otro centro." << endl;
        cout << "7- Mostrar estadisticas de los centros." << endl;
        cout << "8- Generar y distribuir nuevas ventas." << endl;
        cout << "0- Salir del programa." << endl;
        cout << "Seleccione una opcion del menu: ";
        cin >> opcion;

        switch (opcion)
        {
            case 1:
                insertarCentro(arbol);
                break;
            case 2:
                borrarCentro(arbol);
                break;
            case 3:
                mostrarVentasCentro(arbol);
                break;
            case 4:
                buscarVenta(arbol);
                break;
            case 5:
                extraerVenta(arbol);
                break;
            case 6:
                trasladarVenta(arbol);
                break;
            case 7:
                mostrarEstadisticas(arbol);
                break;
            case 8:
                generarNuevasVentas(arbol, contador);
                break;
            case 0:
                cout << "Saliendo del programa." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    } while (opcion != 0);

    return 0;

}
