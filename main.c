#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pila.h"

typedef struct stPresentacion
{
int id;
char nombreArtista[32];
char genero[32];
char escenario[32];
int duracion;
int esShowPrincipal;
} Presentacion;

int generarIds(char nombreArchivo[]);
int cargarPresentaciones(Presentacion presentacion[], int dimension, char nombreArchivo[]);
void pasajeArregloArchivo(char nombreArchivo[], int *validos, Presentacion presentacion[]);
void mostrarPresentaciones(Presentacion presentacion[], int validos, int i);
void mostrarArchivoRecursivo(char nombreArchivo[]);
Presentacion* cargarPresentacionesDeUnEscenario(char nombreArchivo[], char escenario[], int* validos);
void promedioPorGenero(char nombreArchivo[]);
void pasajeArregloArchivo(char nombreArchivo[], int *validos, Presentacion presentacion[]);

int main()
{
    Presentacion presentaciones[50];
    generarIds("presentacion.dat");
    int validos = cargarPresentaciones(presentaciones, 50, "presentacion.dat");
    mostrarPresentaciones(presentaciones, validos, 0);
    pasajeArregloArchivo("presentaciones.dat", &validos, presentaciones);
    mostrarArchivoRecursivo("presentaciones.dat");
    char escenario[32];
    printf("Ingrese un escenario: ");
    scanf(" %31[^\n]", escenario);
    Presentacion *dinamico = cargarPresentacionesDeUnEscenario("presentaciones.dat", escenario, &validos);
    promedioPorGenero("presentaciones.dat");



    free(dinamico);
    return 0;
}

int generarIds(char nombreArchivo[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    Presentacion presentacion;
    int maxId = 0;
    if(archivo != NULL){
        while(fread(&presentacion, sizeof(Presentacion), 1, archivo)){
            if(presentacion.id > maxId){
                maxId = presentacion.id;
            }
        }
        fclose(archivo);
    }
    return maxId + 1;
}

int tieneOtroShowEnMismoEscenario(char nombreArchivo[], char nombreArtista[], char escenario[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    Presentacion presentacion;
    int flag = 0;
    if(archivo != NULL){
        while(flag == 0 && fread(&presentacion, sizeof(Presentacion), 1, archivo)){
            if(strcmp(presentacion.escenario, escenario) == 0 && strcmp(presentacion.nombreArtista, nombreArtista) == 0){
                flag = 1;
            }
        }
        fclose(archivo);
    }
    return flag;
}

int validarDuracion(int duracion){

    int flag = 0;
    if(duracion < 30 || duracion > 120){
        flag = 1;
    }
    return flag;
}

Presentacion cargarPresentacion(char nombreArchivo[]){

    Presentacion presentacion;
    presentacion.id = generarIds(nombreArchivo);
    printf("Ingrese el nombre del artista: ");
    scanf(" %31[^\n]", presentacion.nombreArtista);
    printf("Ingrese el genero: ");
    scanf(" %31[^\n]", presentacion.genero);
    int encontrado = 0;
    do{
        printf("Ingrese el escenerio: ");
        scanf(" %31[^\n]", presentacion.escenario);
        encontrado = tieneOtroShowEnMismoEscenario(nombreArchivo, presentacion.nombreArtista, presentacion.escenario);
        if(encontrado == 1){
            printf("Ya hay una presentacion de este artista en este escenario.");
        }

    }
    while(encontrado == 1);
    do{
        printf("Ingrese la duracion: ");
        scanf("%d", &presentacion.duracion);
        encontrado =  validarDuracion(presentacion.duracion);
        if(encontrado == 1){
            printf("La duracion del show tiene que ser entre 30 y 120 minutos.");
        }
    }
    while(encontrado == 1);
    printf("Ingrese si es show principal: ");
    scanf("%d", &presentacion.esShowPrincipal);

    return presentacion;
}

int cargarPresentaciones(Presentacion presentacion[], int dimension, char nombreArchivo[]){
    int i;
    char seguir = 's';
    for(i = 0; i < dimension && seguir == 's'; i++){
        presentacion[i] = cargarPresentacion(nombreArchivo);
        printf("Quiere seguir cargando presentaciones? s/n: ");
        scanf(" %c", &seguir);
    }
    return i;
}

void pasajeArregloArchivo(char nombreArchivo[], int *validos, Presentacion presentacion[]){
    FILE *archivo = fopen(nombreArchivo, "ab");
    if(archivo != NULL){
        fwrite(presentacion, sizeof(Presentacion), *validos, archivo);
        fclose(archivo);
        *validos = 0;
    }
}

void mostrarPresentacion(Presentacion presentacion){
    printf("%d - %s - %s - %s - %d - %d\n", presentacion.id, presentacion.nombreArtista, presentacion.genero, presentacion.escenario, presentacion.duracion, presentacion.esShowPrincipal);
}

void mostrarPresentaciones(Presentacion presentacion[], int validos, int i){
    if(i < validos){
        mostrarPresentacion(presentacion[i]);
        mostrarPresentaciones(presentacion, validos, i + 1);
    }
}

void archivoMostrar(FILE *archivo){
    Presentacion presentacion;
    if(fread(&presentacion, sizeof(Presentacion), 1, archivo) > 0){
        if(presentacion.esShowPrincipal == 1){
            mostrarPresentacion(presentacion);
            archivoMostrar(archivo);
        }
    }
}

void mostrarArchivoRecursivo(char nombreArchivo[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    if(archivo != NULL){
        archivoMostrar(archivo);
        fclose(archivo);
    }
}

int contarArchivo(char nombreArchivo[], char escenario[]){
    FILE *archivo = fopen(nombreArchivo, "rb");
    int contador = 0;
    Presentacion presentacion;
    if(archivo != NULL){
        while(fread(&presentacion, sizeof(presentacion), 1, archivo)){
            if(strcmp(presentacion.escenario, escenario) == 0){
            contador++;
            }
        }
        fclose(archivo);
    }
    return contador;
}

Presentacion* cargarPresentacionesDeUnEscenario(char nombreArchivo[], char escenario[], int* validos){

    int conteo = contarArchivo(nombreArchivo, escenario);
    Presentacion *dinamico = malloc (conteo  * sizeof(Presentacion));
    if(dinamico == NULL){
        *validos = 0;
        return NULL;
    }
    FILE *archivo = fopen(nombreArchivo, "rb");
    Presentacion aux;
    int i = 0;
    if(archivo != NULL){
        while(fread(&aux, sizeof(Presentacion), 1, archivo)){
            if(strcmp(aux.escenario, escenario) == 0){
                dinamico[i] = aux;
                i++;
            }
        }
        *validos = i;
        fclose(archivo);
    }
    return dinamico;
}

int buscarGenero(char generos[][32], int validos, char generoBuscado[]){

    int flag = 0;
    for(int i = 0; i < validos && flag == 0; i++){
        if(strcmp(generos[i], generoBuscado) == 0){
            flag = 1;
        }
    }
    return flag;
}

int cargarGenerosUnicos(char generos[][32], char nombreArchivo[]){
    FILE *archivo = fopen(nombreArchivo, "rb");
    Presentacion presentacion;
    int validos = 0;
    int encontrado;
    if(archivo != NULL){
        while(fread(&presentacion, sizeof(Presentacion), 1, archivo)){
            encontrado = buscarGenero(generos, validos, presentacion.genero);
            if(encontrado == 0 && validos < 10){
                strcpy(generos[validos], presentacion.genero);
                validos++;
            }
        }
        fclose(archivo);
    }
    return validos;
}

void pasajeDeArchivoAPila(char nombreArchivo[], Pila *p, char generoBuscado[]){
    FILE *archivo = fopen(nombreArchivo, "rb");
    Presentacion presentacion;
    if(archivo != NULL){

        while(fread(&presentacion, sizeof(Presentacion), 1, archivo)){
            if(strcmp(presentacion.genero, generoBuscado) == 0){
                apilar(p, presentacion.duracion);
            }
        }
        fclose(archivo);
    }
}

void promedioPorGenero(char nombreArchivo[]){

    char generos[10][32];
    int validos = cargarGenerosUnicos(generos, nombreArchivo);
    Pila p;
    inicpila(&p);

    for(int i = 0; i < validos; i++){
        int acumulador = 0;
        int contador = 0;
        pasajeDeArchivoAPila(nombreArchivo, &p, generos[i]);
        while(!pilavacia(&p)){
            acumulador += desapilar(&p);
            contador++;
        }
        if(contador > 0){
            float promedio = (float)acumulador / contador;
            printf("El genero es %s y su promedio %.2f", generos[i], promedio);
        }
    }
}


