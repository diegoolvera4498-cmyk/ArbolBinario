#include <iostream>

using namespace std;

class CNodo {
private:
    float fContenido;
    CNodo* pIzquiero;
    CNodo* pDerecho;

public:
    CNodo() {
        fContenido = 0;
        pIzquiero = nullptr;
        pDerecho = nullptr;
    }

    CNodo(float dato) {
        fContenido = dato;
        pIzquiero = nullptr;
        pDerecho = nullptr;
    }

    void Insertar(float dato);
    void InOrder(int nivel);
    void PreOrder(int nivel);
    void PostOrder(int nivel);
    void Imprimir(int nivel);
    bool TotheLefth(float dato);
    CNodo* BuscarMalPadre(float dato);
    bool SoyMalPadre(float dato);
    int CuantosHijos();
    CNodo* DameUnicoHijo();
    void Eliminar(float dato, CNodo* padre = nullptr);
    friend class CArbol;
};

void CNodo::Insertar(float dato) {
    if (dato < fContenido) {
        if (TotheLefth(dato)==true) {
            pIzquiero = new CNodo(dato);
        }
        else {
            pIzquiero->Insertar(dato);
        }
    }
    else {
        if (pDerecho == nullptr) {
            pDerecho = new CNodo(dato);
        }
        else {
            pDerecho->Insertar(dato);
        }
    }
}

void CNodo::InOrder(int nivel) {
    if (pIzquiero != nullptr) {
        pIzquiero->InOrder(nivel + 1);
    }

    for (int i = 0; i < nivel; i++) {
        cout << "    ";
    }
    cout << fContenido << endl;

    if (pDerecho != nullptr) {
        pDerecho->InOrder(nivel + 1);
    }
}

void CNodo::PreOrder(int nivel) {
    for (int i = 0; i < nivel; i++) {
        cout << "    ";
    }
    cout << fContenido << endl;

    if (pIzquiero != nullptr) {
        pIzquiero->PreOrder(nivel + 1);
    }

    if (pDerecho != nullptr) {
        pDerecho->PreOrder(nivel + 1);
    }
}

void CNodo::PostOrder(int nivel) {
    if (pIzquiero != nullptr) {
        pIzquiero->PostOrder(nivel + 1);
    }

    if (pDerecho != nullptr) {
        pDerecho->PostOrder(nivel + 1);
    }

    for (int i = 0; i < nivel; i++) {
        cout << "    ";
    }
    cout << fContenido << endl;
}

bool CNodo::TotheLefth(float dato) {
    return dato<=fContenido;
}

void CNodo::Imprimir(int nivel){
    if (pDerecho != nullptr) {
        pDerecho->Imprimir(nivel + 1);
    }

    for (int i = 0; i < nivel; i++) {
        cout << "    ";
    }
    cout << fContenido << endl;

    if (pIzquiero != nullptr) {
        pIzquiero->Imprimir(nivel + 1);
    }
}

CNodo* CNodo::BuscarMalPadre(float dato) {
    if (SoyMalPadre(dato)) {
        return this;
    }

    CNodo* nodoPadre = nullptr;
    if (dato < fContenido && pIzquiero != nullptr) {
        nodoPadre = pIzquiero->BuscarMalPadre(dato);
    }
    else if (dato >= fContenido && pDerecho != nullptr) {
        nodoPadre = pDerecho->BuscarMalPadre(dato);
    }
    return nodoPadre;
}

bool CNodo::SoyMalPadre(float dato) {
    return (pIzquiero != nullptr && pIzquiero->TotheLefth(dato)) || (pDerecho != nullptr && pDerecho->TotheLefth(dato));
}

int CNodo::CuantosHijos() {
    int contador = 0;
    if (pIzquiero != nullptr) {
        contador++;
    }
    if (pDerecho != nullptr) {
        contador++;
    }
    return contador;
}

CNodo* CNodo::DameUnicoHijo() {
    if (CuantosHijos() == 1) {
        if (pIzquiero != nullptr) {
            return pIzquiero;
        }
        else {
            return pDerecho;
        }
    }
    return nullptr;
}

void CNodo::Eliminar(float dato, CNodo* padre) {
    if (TotheLefth(dato) && pIzquiero != nullptr) {
        pIzquiero->Eliminar(dato, this);
    }
    else if (!TotheLefth(dato) && pDerecho != nullptr) {
        pDerecho->Eliminar(dato, this);
    }
    else if (dato == fContenido) {
        if (CuantosHijos() == 0) {
            if (padre != nullptr) {
                if (padre->pIzquiero == this) {
                    padre->pIzquiero = nullptr;
                }
                else if (padre->pDerecho == this) {
                    padre->pDerecho = nullptr;
                }
            }
            delete this;
        }
        else if (CuantosHijos() == 1) {
            CNodo* hijoUnico = DameUnicoHijo();
            if (padre != nullptr) {
                if (padre->pIzquiero == this) {
                    padre->pIzquiero = hijoUnico;
                }
                else if (padre->pDerecho == this) {
                    padre->pDerecho = hijoUnico;
                }
            }
            delete this;
        }
        else if (CuantosHijos() == 2) {
            CNodo* sucesor = pDerecho;
            while (sucesor->pIzquiero != nullptr) {
                sucesor = sucesor->pIzquiero;
            }
            fContenido = sucesor->fContenido;
            Eliminar(sucesor->fContenido, this);
        }
    }
}

class CArbol {
private:
    CNodo* raiz;

public:
    CArbol() {
        raiz = nullptr;
    }

    void Insertar(float dato) {
        if (raiz == nullptr) {
            raiz = new CNodo(dato);
        }
        else {
            raiz->Insertar(dato);
        }
    }

    void InOrder() {
        if (raiz != nullptr) {
            raiz->InOrder(0);
        }
    }

    void PreOrder() {
        if (raiz != nullptr) {
            raiz->PreOrder(0);
        }
    }

    void PostOrder() {
        if (raiz != nullptr) {
            raiz->PostOrder(0);
        }
    }

    void PrintTree(int nivel) {
        if (raiz != nullptr) {
            raiz->Imprimir(nivel);
    }
    }

    void Eliminar(float dato) {

        if (raiz != nullptr) {
            raiz->Eliminar(dato);
        }
    }
};

int main() {
    CArbol arbol;
    float dato;
    int opcion;

    do{
    cout<<"\t.:Arbol Binario:."<<endl;
    cout<<"1- Agregar dato"<<endl;
    cout<<"2- Imprimir Arbol"<<endl;
    cout<<"3- Imprimir Arbol en Orden"<<endl;
    cout<<"4- Imprimir Arbol en Preorden"<<endl;
    cout<<"5- Imprimir Arbol en Postorden"<<endl;
    cout<<"6- Eliminar dato"<<endl;
    cout<<"7- salir"<<endl;
    cin>>opcion;
    switch(opcion){
    case 1:
    system("cls");
    cout << "Ingrese los datos para el arbol binario:\n";
        cin >> dato;
        arbol.Insertar(dato);
    break;
    case 2:
    system("cls");
    cout << "\nImpresion del arbol desde arriba hacia abajo:\n";
    arbol.PrintTree(0);
    break;
    case 3:
        system("cls");
    cout << "\nImpresion del arbol en orden:\n";
    arbol.InOrder();
    cout << endl;
    break;
    case 4:
        system("cls");
    cout << "Impresion del arbol en preorden:\n";
    arbol.PreOrder();
    cout << endl;
    break;
    case 5:
        system("cls");
    cout << "Impresion del arbol en postorden:\n";
    arbol.PostOrder();
    cout << endl;
    break;
    case 6:
        system("cls");
    float datoEliminar;
    cout << "\nIngrese el dato a eliminar: ";
    cin >> datoEliminar;
    arbol.Eliminar(datoEliminar);
    break;
    case 7:
        system("cls");
        cout<<"saliendo..."<<endl;
    break;
    default:
        system("cls");
        cout<<"elija una opcion valida"<<endl;
   } }while(opcion!=7);
    return 0;
}
