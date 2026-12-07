#ifndef TABLA_SONDEO_LINEAL_H
#define TABLA_SONDEO_LINEAL_H
#include <vector>
#include <string>
#include <ostream>
#include <algorithm>
#include "Hash.h"
using namespace std;

enum Estado{VACIA,OCUPADA,BORRADA};
struct Celda{ string matricula; Estado estado=VACIA; };
struct ResSon{ bool ok; int casilla; int sondeos; };
struct StatsSon{ int n,m,vacias,colisiones,borradas,maxBloque; double alfa,promedio; };

class TablaSondeoLineal{
    vector<Celda> tabla;
    int n;
    int (*hashFn)(const string&,int);
    bool usarLapidas;
public:
    TablaSondeoLineal(int m,int (*f)(const string&,int),bool lapidas=true)
        :tabla(m),n(0),hashFn(f),usarLapidas(lapidas){}
    int m()const{return (int)tabla.size();}
    int indice(const string& x)const{return hashFn(x,m());}

    ResSon buscar(const string& x)const{
        int p=indice(x);
        for(int k=1;k<=m();k++){
            if(tabla[p].estado==VACIA) return {false,-1,k};
            if(tabla[p].estado==OCUPADA && tabla[p].matricula==x) return {true,p,k};
            p=(p+1)%m();
        }
        return {false,-1,m()};
    }

    ResSon insertar(const string& x){
        int p=indice(x), primeraBorrada=-1;
        for(int k=1;k<=m();k++){
            if(tabla[p].estado==OCUPADA && tabla[p].matricula==x) return {false,p,k};
            if(tabla[p].estado==BORRADA && primeraBorrada==-1) primeraBorrada=p;
            if(tabla[p].estado==VACIA){
                int destino=(primeraBorrada==-1?p:primeraBorrada);
                tabla[destino]={x,OCUPADA}; n++;
                return {true,destino,k};
            }
            p=(p+1)%m();
        }
        if(primeraBorrada!=-1){tabla[primeraBorrada]={x,OCUPADA};n++;return {true,primeraBorrada,m()};}
        return {false,-1,m()};
    }

    ResSon eliminar(const string& x){
        ResSon r=buscar(x);
        if(!r.ok) return r;
        tabla[r.casilla].matricula="";
        tabla[r.casilla].estado=usarLapidas?BORRADA:VACIA;
        n--; return r;
    }

    void rehash(int nuevoM){
        vector<string> datos;
        for(const auto& c:tabla) if(c.estado==OCUPADA) datos.push_back(c.matricula);
        tabla.assign(nuevoM,{});
        n=0;
        for(const string& x:datos) insertar(x);
    }

    StatsSon stats()const{
        StatsSon s{n,m(),0,0,0,0,(double)n/m(),0};
        long long suma=0;
        for(int i=0;i<m();i++){
            if(tabla[i].estado==VACIA) s.vacias++;
            else if(tabla[i].estado==BORRADA) s.borradas++;
            else{
                if(indice(tabla[i].matricula)!=i) s.colisiones++;
                suma+=buscar(tabla[i].matricula).sondeos;
            }
        }
        for(int inicio=0;inicio<m();inicio++){
            int largo=0;
            while(largo<m() && tabla[(inicio+largo)%m()].estado!=VACIA) largo++;
            s.maxBloque=max(s.maxBloque,largo);
        }
        s.promedio=n?(double)suma/n:0;
        return s;
    }

    void imprimir(ostream& out)const{
        for(int i=0;i<m();i++){
            out<<"["<<i<<"] ";
            if(tabla[i].estado==VACIA) out<<"VACIA";
            else if(tabla[i].estado==BORRADA) out<<"BORRADA";
            else out<<tabla[i].matricula<<" (h="<<indice(tabla[i].matricula)<<")";
            out<<"\n";
        }
    }
};
#endif
