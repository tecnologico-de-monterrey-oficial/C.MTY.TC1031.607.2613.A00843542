#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include "Hash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"
using namespace std;

vector<string> leerCSV(){
    ifstream f("Students.csv");
    vector<string> v; string s;
    while(getline(f,s)){
        if(!s.empty() && s.back()=='\r') s.pop_back();
        if(!s.empty()) v.push_back(s);
    }
    return v;
}
void stats(ostream& o,const TablaEncadenamiento& t){
    auto s=t.stats();
    o<<fixed<<setprecision(2)<<"n="<<s.n<<" m="<<s.m<<" alfa="<<s.alfa
     <<" vacias="<<s.vacias<<" colisiones="<<s.colisiones
     <<" listaMasLarga="<<s.maxLista<<" promedio="<<s.promedio<<"\n";
}
void stats(ostream& o,const TablaSondeoLineal& t){
    auto s=t.stats();
    o<<fixed<<setprecision(2)<<"n="<<s.n<<" m="<<s.m<<" alfa="<<s.alfa
     <<" vacias="<<s.vacias<<" colisiones="<<s.colisiones
     <<" borradas="<<s.borradas<<" bloqueMasLargo="<<s.maxBloque
     <<" promedio="<<s.promedio<<"\n";
}
void separador(ostream& o,const string& s){o<<"\n===== "<<s<<" =====\n";}

int main(){
    vector<string> alumnos=leerCSV();
    if(alumnos.empty()){cerr<<"No se pudo leer Students.csv\n";return 1;}

    TablaEncadenamiento enc(31,hashModulo);
    TablaSondeoLineal son(31,hashModulo);
    TablaSondeoLineal sinLapidas(31,hashModulo,false);
    ofstream e("encadenamiento.out"), s("sondeo.out");

    for(const string& x:alumnos){enc.insertar(x);son.insertar(x);sinLapidas.insertar(x);}
    separador(e,"PASO 1 - CARGA m=31"); enc.imprimir(e); stats(e,enc);
    separador(s,"PASO 1 - CARGA m=31"); son.imprimir(s); stats(s,son);

    vector<string> bajas={"A01287161","A01287044","A00844802"};
    separador(e,"PASO 2 - BAJAS"); separador(s,"PASO 2 - BAJAS");
    for(const string& x:bajas){
        auto a=enc.eliminar(x); auto b=son.eliminar(x); sinLapidas.eliminar(x);
        e<<x<<" "<<(a.ok?"eliminada":"no encontrada")<<" comparaciones="<<a.comparaciones<<"\n";
        s<<x<<" "<<(b.ok?"BORRADA":"no encontrada")<<" sondeos="<<b.sondeos<<"\n";
    }
    enc.imprimir(e); son.imprimir(s);

    vector<string> busquedas={"A01724225","A00846007","A00844457","A00845422","A00843645","A01287161"};
    separador(e,"PASO 3 - BUSQUEDAS");
    separador(s,"PASO 3 - BUSQUEDAS CON LAPIDAS");
    for(const string& x:busquedas){
        auto a=enc.buscar(x); auto b=son.buscar(x);
        e<<x<<" "<<(a.ok?"ENCONTRADA":"NO ENCONTRADA")<<" comparaciones="<<a.comparaciones<<"\n";
        s<<x<<" "<<(b.ok?"ENCONTRADA":"NO ENCONTRADA")<<" sondeos="<<b.sondeos<<"\n";
    }
    separador(s,"PASO 3 - BUSQUEDAS SIN LAPIDAS");
    for(const string& x:busquedas){
        auto b=sinLapidas.buscar(x);
        s<<x<<" "<<(b.ok?"ENCONTRADA":"NO ENCONTRADA")<<" sondeos="<<b.sondeos<<"\n";
    }

    vector<string> altas={"A00846007","A01700026","A01287161","A01700009"};
    separador(e,"PASO 4 - ALTAS"); separador(s,"PASO 4 - ALTAS");
    for(const string& x:altas){
        auto a=enc.insertar(x); auto b=son.insertar(x);
        e<<x<<" "<<(a.ok?"INSERTADA":"RECHAZADA")<<" casilla="<<a.casilla<<" comparaciones="<<a.comparaciones<<"\n";
        s<<x<<" "<<(b.ok?"INSERTADA":"RECHAZADA")<<" casilla="<<b.casilla<<" sondeos="<<b.sondeos<<"\n";
    }
    enc.imprimir(e); son.imprimir(s);

    separador(e,"PASO 5 - ESTADISTICAS"); stats(e,enc);
    separador(s,"PASO 5 - ESTADISTICAS"); stats(s,son);

    enc.rehash(67); son.rehash(67);
    separador(e,"PASO 6 - REHASH m=67"); enc.imprimir(e); stats(e,enc);
    separador(s,"PASO 6 - REHASH m=67"); son.imprimir(s); stats(s,son);

    ofstream c("comparacion_hash.out");
    c<<"Funcion,m,VaciasEnc,ListaMax,BloqueMax\n";
    struct F{string nombre;int(*fn)(const string&,int);};
    vector<F> funciones={{"numero mod m",hashModulo},{"polinomial base31",hashPolinomial},{"hash Regina",hashRegina}};
    for(auto f:funciones) for(int m:{31,67}){
        TablaEncadenamiento a(m,f.fn); TablaSondeoLineal b(m,f.fn);
        for(const string& x:alumnos){a.insertar(x);b.insertar(x);}
        auto x=a.stats(); auto y=b.stats();
        c<<f.nombre<<","<<m<<","<<x.vacias<<","<<x.maxLista<<","<<y.maxBloque<<"\n";
    }

    cout<<"Listo: se generaron encadenamiento.out, sondeo.out y comparacion_hash.out\n";
    return 0;
}
