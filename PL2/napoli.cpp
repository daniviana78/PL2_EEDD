#include <iostream>

#include "napoli.h"
#include "listas_dobles.h"
#include "arboles.h"

using namespace std;

void generarCentros(ArbolABB &arb, int ids[])
{

    string localidades[]= {"Mostoles", "Alcala de Henares", "Leganes", "Fuenlabrada", "Getafe", "Alcorcon", "Torrejon de Ardoz", "Parla", "Alcobendas", "Coslada", "Pozuelo", "Rivas", "Valdemoro", "Majadahonda", "Aranjuez", "Arganda", "Boadilla", "Pinto", "Colmenar", "Tres Cantos"};
    int n_localidades= 20;

    for (int i= 0; i<N_CENTROS; i++)
    {
        CentroVenta c;

        c.id_centro = 100 + (rand() % 900);
        while (arb.Buscar(c.id_centro) == true)
        {
            c.id_centro = 100 + rand() % 900;
        }

        int pos_localidad= rand() % n_localidades;
        c.localidad = localidades[pos_localidad];

        localidades[pos_localidad]= localidades[n_localidades-1];
        n_localidades--;

        c.lista_ventas = new Lista();

        arb.Insertar(c);
        ids[i] = c.id_centro;
    }

}

Venta generarVenta(int id_centro, int contador){

    string codigos[] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"};
    string categorias[] = {"Tradicional", "Tradicional", "Carne", "Carne", "Verduras", "Verduras", "Quesos", "Quesos"};
    int dias_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    Venta v;

    v.id_centro = id_centro;
    v.id_venta = "V" + to_string(10000 + contador);

    int p = rand() % 8;
    v.cod_pizza = codigos[p];
    v.categoria = categorias[p];

    v.unidades = 1+ (rand() % 20);

    v.fecha_venta.mes = 1 + (rand() % 12);
    v.fecha_venta.dia = 1 + (rand() % dias_mes[v.fecha_venta.mes - 1]);
    v.fecha_venta.anio = 2026;

    return v;
}

void mostrarCentro(CentroVenta &c)
{
    int n_ventas = 0;

    c.lista_ventas->esCabeza();
    while (c.lista_ventas->esActual() == true)
    {
        n_ventas++;
        c.lista_ventas->esSiguiente();
    }

    cout << "ID: " << c.id_centro
         << " Localidad: " << setw(18) << c.localidad
         << " Num ventas: " << n_ventas << endl;
}


void mostrarVenta(Venta v)
{
    string fecha = "";
    if (v.fecha_venta.dia < 10)
    {
        fecha = fecha + "0";
    }
    fecha = fecha + to_string(v.fecha_venta.dia) + "-";
    if (v.fecha_venta.mes < 10)
    {
        fecha = fecha + "0";

    }
    fecha = fecha + to_string(v.fecha_venta.mes) + "-" + to_string(v.fecha_venta.anio);

    cout << "|" << setw(10) << v.id_centro << "|"
         << setw(9) << v.id_venta << "|"
         << setw(8) << v.cod_pizza << "|"
         << setw(12) << v.categoria << "|"
         << setw(9) << v.unidades << "|"
         << setw(11) << fecha << "|" << endl;
}

void insertarCentro(ArbolABB &arb)
{
    int id;
    cout << "Introduce el ID: ";
    cin >> id;

    if (arb.Buscar(id)==true)
    {
        cout << "Error: Ya existe un centro con ese id " << endl;
        return;
    }

    string localidad;
    cout << "Introduce la localidad del centro: ";
    cin >> localidad;

    CentroVenta nuevo;
    nuevo.id_centro = id;
    nuevo.localidad = localidad;
    arb.Insertar(nuevo);

}
void borrarCentro(ArbolABB &arb)
{
    int id;
    cout << "Introduce el ID del centro que quieres borrar: ";
    cin >> id;


    if (arb.Buscar(id)==false)
    {
        cout << "Error: No existe ningun centro con ese id" << endl;
        return;
    }

    else{

        CentroVenta *c = arb.DatoActual();
        delete c->lista_ventas;
        arb.Borrar(id);
    }


}

void mostrarVentasCentro(ArbolABB &arb){

        int id_centro;
        cout << "Introduzca el ID del centro: " << endl;
        cin >> id_centro;

        if (arb.Buscar(id_centro) == false){

            cout << "No existe ningun centro con ese ID.";
        }

        else{

            CentroVenta *c= arb.DatoActual();

            cout << endl << "CENTRO " << c->id_centro << " - " << c->localidad << endl;

            if (c->lista_ventas->listaVacia())
            {
                cout << "El centro no tiene ventas." << endl;
                return;
            }

            cout << setw(9)  << "Venta"
                 << setw(8)  << "Pizza"
                 << setw(15) << "Categoria"
                 << setw(11) << "Unidades"
                 << setw(11) << "Fecha" << endl;
            cout << "------------------------------------------------------" << endl;

            c->lista_ventas->esCabeza();

            while(c->lista_ventas->esActual() == true){

                Venta v= c->lista_ventas->valorActual();

                string fecha = "";
                if (v.fecha_venta.dia < 10)
                {
                    fecha = fecha + "0";
                }
                fecha = fecha + to_string(v.fecha_venta.dia) + "-";
                if (v.fecha_venta.mes < 10)
                {
                    fecha = fecha + "0";

                }
                fecha = fecha + to_string(v.fecha_venta.mes) + "-" + to_string(v.fecha_venta.anio);

                cout << setw(9) << v.id_venta
                     << setw(8) << v.cod_pizza
                     << setw(15) << v.categoria
                     << setw(11) << v.unidades
                     << setw(11) << fecha << endl;

                c->lista_ventas->esSiguiente();

            }

        }

}

string id_venta_buscada;
bool encontrada = false;
Venta venta_encontrada;

void buscarVentaEnCentro(CentroVenta &c)
{
    c.lista_ventas->esCabeza();
    while (c.lista_ventas->esActual() && encontrada == false)
    {
        Venta v = c.lista_ventas->valorActual();
        if (v.id_venta == id_venta_buscada)
        {
            encontrada = true;
            venta_encontrada = v;
        }
        c.lista_ventas->esSiguiente();
    }
}

void buscarVenta(ArbolABB &arb)
{
    cout << "Introduzca el ID de la venta: ";
    cin >> id_venta_buscada;

    arb.InOrden(buscarVentaEnCentro);

    if (encontrada == false)
    {
        cout << "La venta " << id_venta_buscada << " no existe." << endl;
        return;
    }

    cout << "|" << setw(10) << "ID Centro" << "|" << setw(9) << "ID Venta" << "|"
         << setw(8) << "Pizza" << "|" << setw(12) << "Categoria" << "|"
         << setw(9) << "Unidades" << "|" << setw(11) << "Fecha" << "|" << endl;
    cout << "------------------------------------------------------------------" << endl;

    mostrarVenta(venta_encontrada);
}

string id_venta_extraer;
bool extraida = false;
Venta venta_extraida;
int centro_origen;


void extraerVentaEnCentro(CentroVenta &c)
{
    if (extraida == true)
    {
        return;
    }

    int n = 0;
    c.lista_ventas->esCabeza();
    while (c.lista_ventas->esActual())
    {
        n++;
        c.lista_ventas->esSiguiente();
    }

    for (int i = 0; i < n; i++)
    {
        c.lista_ventas->esCabeza();
        Venta v = c.lista_ventas->valorActual();
        c.lista_ventas->borrarNodo('p');

        if (extraida == false && v.id_venta == id_venta_extraer)
        {
            extraida = true;
            venta_extraida = v;
            centro_origen = c.id_centro;
        }
        else
        {
            c.lista_ventas->insertarNodo(v, 'f');
        }
    }
}

void extraerVenta(ArbolABB &arb)
{
    cout << "Introduzca el ID de la venta a extraer: ";
    cin >> id_venta_extraer;

    extraida = false;
    arb.InOrden(extraerVentaEnCentro);

    if (extraida == false)
    {
        cout << "La venta " << id_venta_extraer << " no existe." << endl;
        return;
    }

    cout << "Venta extraida del centro " << centro_origen << ":" << endl;
    mostrarVenta(venta_extraida);
}

void trasladarVenta(ArbolABB &arb)
{
    string id_venta;
    int id_destino;

    cout << "Introduzca el ID de la venta a trasladar: ";
    cin >> id_venta;
    cout << "Introduzca el ID del centro de destino: ";
    cin >> id_destino;


    if (arb.Buscar(id_destino) == false)
    {
        cout << "No existe el centro de destino. No se realiza el traslado." << endl;
        return;
    }

    CentroVenta *destino = arb.DatoActual();

    id_venta_buscada = id_venta;
    encontrada = false;
    arb.InOrden(buscarVentaEnCentro);

    if (encontrada == false)
    {
        cout << "La venta " << id_venta << " no existe. No se realiza el traslado." << endl;
        return;
    }


    if (venta_encontrada.id_centro == id_destino)
    {
        cout << "El origen y el destino son el mismo centro. No se realiza el traslado." << endl;
        return;
    }


    id_venta_extraer = id_venta;
    extraida = false;
    arb.InOrden(extraerVentaEnCentro);


    venta_extraida.id_centro = id_destino;
    destino->lista_ventas->insertarNodo(venta_extraida, 'f');

    cout << "Venta " << id_venta << " trasladada del centro " << centro_origen
         << " al centro " << id_destino << "." << endl;
}

string codigos[] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"};
string nombres[] = {"Margarita", "Marinara", "Barbacoa", "Pollo BBQ", "Vegetal", "Espinacas", "Cuatro quesos", "Gorgonzola"};
int unidades_pizza_tipo[8] = {0,0,0,0,0,0,0,0};
int n_pizzas_mayor = 0;
int id_centro_mayor = 0;
string localidad_centro_mayor = "";
int total_ventas = 0;
int total_pizzas = 0;

void mostrarEstadisticasCentro(CentroVenta &c){

    int n_ventas_centro = 0;
    int n_pizzas_centro = 0;

    c.lista_ventas->esCabeza();
    while (c.lista_ventas->esActual())
    {
        Venta v = c.lista_ventas->valorActual();

        n_ventas_centro++;
        n_pizzas_centro += v.unidades;

        for (int i = 0; i < 8; i++){

            if (v.cod_pizza == codigos[i])
            {
                unidades_pizza_tipo[i] += v.unidades;
            }
        }
        c.lista_ventas->esSiguiente();
    }

    cout << "Centro " << c.id_centro << " - " << c.localidad << ": " << n_pizzas_centro << " pizzas vendidas" << endl;

    total_ventas += n_ventas_centro;
    total_pizzas += n_pizzas_centro;

    if (n_pizzas_centro > n_pizzas_mayor){

        n_pizzas_mayor = n_pizzas_centro;
        id_centro_mayor = c.id_centro;
        localidad_centro_mayor = c.localidad;
    }
}

void mostrarEstadisticas(ArbolABB &arb){

    for (int i = 0; i < 8; i++){
        unidades_pizza_tipo[i] = 0;
    }
    n_pizzas_mayor = 0;
    id_centro_mayor = 0;
    localidad_centro_mayor = "";
    total_ventas = 0;
    total_pizzas = 0;

    cout << endl << "ESTADISTICAS" << endl;
    arb.InOrden(mostrarEstadisticasCentro);

    cout << endl << "Total de ventas: " << total_ventas << endl;

    if (total_pizzas == 0){

        cout << "No hay ventas, por lo que no es posible determinar la pizza mas vendida ni el centro con mas pizzas." << endl;
        return;
    }

    int mejor = 0;
    for (int i = 1; i < 8; i++)
    {
        if (unidades_pizza_tipo[i] > unidades_pizza_tipo[mejor]){
            mejor = i;
        }
    }

    string pizza_mas_vendida = codigos[mejor];

    cout << "Pizza mas vendida: " << pizza_mas_vendida << " - " << nombres[mejor] << " (" << unidades_pizza_tipo[mejor] << " unidades)" << endl;
    cout << "Centro con mas pizzas vendidas: " << id_centro_mayor << " - " << localidad_centro_mayor << " (" << n_pizzas_mayor << " pizzas)" << endl;
}

int total_centros;
int pos_actual;
int pos_elegida;
int id_elegido;

void contarCentro(CentroVenta &c)
{
    total_centros++;
}

void elegirCentro(CentroVenta &c)
{
    if (pos_actual == pos_elegida)
    {
        id_elegido = c.id_centro;
    }
    pos_actual++;
}

void generarNuevasVentas(ArbolABB &arb, int &contador)
{
    // 1. Contar cuantos centros existen ahora mismo
    total_centros = 0;
    arb.InOrden(contarCentro);

    if (total_centros == 0)
    {
        cout << "No hay centros, no se pueden generar ventas." << endl;
        return;
    }

    // 2. Generar las ventas, cada una para un centro existente
    Venta ventas[N_VENTAS];

    cout << endl << "Ventas nuevas:" << endl;
    cout << "|" << setw(10) << "ID Centro" << "|" << setw(9) << "ID Venta" << "|"
         << setw(8) << "Pizza" << "|" << setw(12) << "Categoria" << "|"
         << setw(9) << "Unidades" << "|" << setw(11) << "Fecha" << "|" << endl;
    cout << "------------------------------------------------------------------" << endl;

    for (int i = 0; i < N_VENTAS; i++)
    {
        pos_elegida = rand() % total_centros;   // posicion aleatoria entre los centros
        pos_actual = 0;
        arb.InOrden(elegirCentro);              // id_elegido = id del centro en esa posicion

        ventas[i] = generarVenta(id_elegido, contador);
        contador++;
        mostrarVenta(ventas[i]);
    }

    // 3. Esperar Enter y distribuir
    cout << "Pulse Enter para distribuir las ventas";
    cin.ignore();
    cin.get();

    for (int i = 0; i < N_VENTAS; i++)
    {
        if (arb.Buscar(ventas[i].id_centro) == true)
        {
            CentroVenta *c = arb.DatoActual();
            c->lista_ventas->insertarNodo(ventas[i], 'f');
        }
    }

    cout << endl << "Ventas distribuidas. Estado del arbol:" << endl;
    arb.InOrden(mostrarCentro);
}
