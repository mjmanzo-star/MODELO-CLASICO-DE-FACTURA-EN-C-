#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cctype>
#include <cstdlib>

using namespace std;


struct DetalleProducto {
    int cantidad;
    char unidad[10];
    char descripcion[35];
    float precioUnitario;
    float importe;
};

struct Factura {
    char nit[20];
    char nroFactura[20];
    char autorizacion[20];
    char fecha[15];
    char nombreCliente[40];
    char ciCliente[15];
    DetalleProducto productos[3]; 
    float totalBs;
};


void gotoxy(int x, int y) {
    HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hcon, dwPos);
}


void mostrarCursor(bool ver) {
    HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hcon, &cci);
    cci.bVisible = ver;
    SetConsoleCursorInfo(hcon, &cci);
}


enum TipoValidacion { SOLO_NUMEROS, SOLO_LETRAS, FECHA, ALFANUMERICO, PRECIO };

void leerCampo(char *destino, int max_long, TipoValidacion tipo) {
    int i = 0;
    char c;
    mostrarCursor(true);
    
    while (true) {
        c = getch();
        
        if (c == 13 && i > 0) { 
            break;
        }
        if (c == 8 && i > 0) { 
            i--;
            cout << "\b \b";
            continue;
        }
        
        if (i < max_long) {
            bool valido = false;
            if (tipo == SOLO_NUMEROS && isdigit(c)) valido = true;
            else if (tipo == SOLO_LETRAS && (isalpha(c) || c == ' ')) valido = true;
            else if (tipo == FECHA && (isdigit(c) || c == '/')) valido = true;
            else if (tipo == ALFANUMERICO && (isalnum(c) || c == ' ')) valido = true;
            else if (tipo == PRECIO && (isdigit(c) || c == '.')) valido = true; 
            
            if (valido) {
                destino[i++] = c;
                cout << c;
            }
        }
    }
    destino[i] = '\0';
    mostrarCursor(false);
}

void dibujarFormulario() {
    system("cls");
    
  
    gotoxy(2, 1);  cout << "+--------------------------------------------------------------------------+";
    for(int y = 2; y <= 22; y++) {
        gotoxy(2, y);  cout << "|";
        gotoxy(76, y); cout << "|";
    }
    gotoxy(2, 23); cout << "+--------------------------------------------------------------------------+";
    
   
    gotoxy(5, 3);  cout << "COMERCIAL \"MARIA JOSE\"";
    gotoxy(9, 5);  cout << "F A C T U R A";
    
    gotoxy(44, 2); cout << "+------------------------------+";
    gotoxy(44, 3); cout << "| NIT:                         |";
    gotoxy(44, 4); cout << "| FACTURA N:                   |";
    gotoxy(44, 5); cout << "| AUTORIZACION N:              |";
    gotoxy(44, 6); cout << "+------------------------------+";
    

    gotoxy(4, 8);  cout << "La Paz, ------ de ------------------ de -------";
    gotoxy(4, 9);  cout << "Fecha (DD/MM/AAAA): ";
    gotoxy(4, 11); cout << "Senor(es): ";
    gotoxy(48, 11); cout << "NIT / CI: ";
    
    
    gotoxy(4, 13); cout << "+-------+--------+-----------------------------+----------+------------+";
    gotoxy(4, 14); cout << "| CANT. | UNIDAD |         DESCRIPCION         |   P.U.   |  IMPORTE   |";
    gotoxy(4, 15); cout << "+-------+--------+-----------------------------+----------+------------+";
    
    
    for(int i = 0; i < 3; i++) {
        gotoxy(4, 16 + i); 
        cout << "|       |        |                             |          |            |";
    }
    
    gotoxy(4, 19); cout << "+-------+--------+-----------------------------+----------+------------+";
    
   
    gotoxy(48, 20); cout << "TOTAL BS. |";
}

int main() {
    Factura fac;
    fac.totalBs = 0;
    
    
    dibujarFormulario();
    
    
    gotoxy(51, 3); leerCampo(fac.nit, 15, SOLO_NUMEROS);
    gotoxy(57, 4); leerCampo(fac.nroFactura, 12, SOLO_NUMEROS);
    gotoxy(62, 5); leerCampo(fac.autorizacion, 12, SOLO_NUMEROS);
    
    
    gotoxy(24, 9); leerCampo(fac.fecha, 10, FECHA);
    gotoxy(15, 11); leerCampo(fac.nombreCliente, 30, SOLO_LETRAS);
    gotoxy(58, 11); leerCampo(fac.ciCliente, 12, SOLO_NUMEROS);
    
    
    for (int i = 0; i < 3; i++) {
        char tempCant[6] = "", tempPrecio[10] = "";
        
        
        gotoxy(6, 16 + i); 
        leerCampo(tempCant, 4, SOLO_NUMEROS);
        fac.productos[i].cantidad = atoi(tempCant);
        
       
        gotoxy(14, 16 + i); 
        leerCampo(fac.productos[i].unidad, 6, SOLO_LETRAS);
        
        
        gotoxy(23, 16 + i); 
        leerCampo(fac.productos[i].descripcion, 25, ALFANUMERICO);
        
        
        gotoxy(53, 16 + i); 
        leerCampo(tempPrecio, 8, PRECIO); 
        fac.productos[i].precioUnitario = atof(tempPrecio);
        
        
        fac.productos[i].importe = fac.productos[i].cantidad * fac.productos[i].precioUnitario;
        fac.totalBs += fac.productos[i].importe;
        
        
        gotoxy(64, 16 + i); 
        cout << fac.productos[i].importe;
    }
    
    
    gotoxy(62, 20); 
    cout << fac.totalBs;
    
    
    gotoxy(4, 22);
    cout << "Registro completo. Presione cualquier tecla para salir...";
    getch();
    
    return 0;
}
