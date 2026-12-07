#ifndef TABLA_ENCADENAMIENTO_H
#define TABLA_ENCADENAMIENTO_H
#include <vector>
#include <list>
#include <string>
#include <ostream>
#include <iomanip>
#include <algorithm>
#include "Hash.h"
using namespace std;

struct ResEnc { bool ok; int casilla; int comparaciones; };
struct StatsEnc { int n,m,vacias,colisiones,maxLista; double alfa,promedio; };

class TablaEncadenamiento{
    vector<list<string>> tabla;
    int n;
    int (*hashFn)(const string&,int);
public:
    TablaEncadenamiento(int m,int (*f)(const string&,int)):tabla(m),n(0),hashFn(f){}
    int m()const{return (int)tabla.size();}
    int indice(const string& x)const{return hashFn(x,m());}

    ResEnc buscar(const string& x)const{
        int p=indice(x), c=0;
        for(const string& y:tabla[p]){
            c++;
            if(y==x) return {true,p,c};
        }
        return {false,p,c};
    }

    ResEnc insertar(const string& x){
        ResEnc r=buscar(x);
        if(r.ok) return {false,r.casilla,r.comparaciones};
        tabla[r.casilla].push_back(x); n++;
        return {true,r.casilla,r.comparaciones};
    }

    ResEnc eliminar(const string& x){
        int p=indice(x),c=0;
        for(auto it=tabla[p].begin();it!=tabla[p].end();++it){
            c++;
            if(*it==x){ tabla[p].erase(it); n--; return {true,p,c}; }
        }
        return {false,p,c};
    }

    void rehash(int nuevoM){
        vector<string> datos;
        for(const auto& lista:tabla) for(const string& x:lista) datos.push_back(x);
        tabla.assign(nuevoM,{});
        n=0;
        for(const string& x:datos) insertar(x);
    }

    StatsEnc stats()const{
        StatsEnc s{n,m(),0,0,0,(double)n/m(),0};
        long long suma=0; int usadas=0;
        for(const auto& lista:tabla){
            int k=(int)lista.size();
            if(k==0) s.vacias++; else usadas++;
            s.maxLista=max(s.maxLista,k);
            suma+=(long long)k*(k+1)/2;
        }
        s.colisiones=n-usadas;
        s.promedio=n? (double)suma/n:0;
        return s;
    }

    void imprimir(ostream& out)const{
        for(int i=0;i<m();i++){
            out<<"["<<i<<"] ";
            if(tabla[i].empty()) out<<"-";
            else{
                bool primero=true;
                for(const string& x:tabla[i]){
                    if(!primero) out<<" -> ";
                    out<<x; primero=false;
                }
            }
            out<<"\n";
        }
    }
};
#endif
