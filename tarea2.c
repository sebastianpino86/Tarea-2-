#include "tdas/extra.h"
#include "tdas/list.h"
#include "tdas/map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char id[100];
  char title[100];
  List *genres;
  int year;
} Film;

// Menú principal
void mostrarMenuPrincipal() {
  limpiarPantalla();
  puts("========================================");
  puts("     Base de Datos de Películas");
  puts("========================================");

  puts("1) Cargar Películas");
  puts("2) Buscar por id");
  puts("3) Buscar por genero");
  puts("4) Buscar por director");
  puts("5) Buscar por decada");
  puts("6) Busqueda avanzada");
  puts("7) Gestionar WatchList");
  puts("8) Salir");
}

/**
 * Compara dos claves de tipo string para determinar si son iguales.
 * Esta función se utiliza para inicializar mapas con claves de tipo string.
 *
 * @param key1 Primer puntero a la clave string.
 * @param key2 Segundo puntero a la clave string.
 * @return Retorna 1 si las claves son iguales, 0 de lo contrario.
 */
int is_equal_str(void *key1, void *key2) {
  return strcmp((char *)key1, (char *)key2) == 0;
}
void mostrar(Film *pelicula){
  if (pelicula == NULL)return;
  printf("ID : %s | Titulo : %s | Año : %d \n",pelicula->id,pelicula->title,pelicula->year);
  printf("Generos :");
  for(char *genre = list_first(pelicula->genres); genre != NULL; genre = list_next(pelicula->genres))
    printf("%s, ", genre);
  printf("\n");
}
/**
 * Compara dos claves de tipo entero para determinar si son iguales.
 * Esta función se utiliza para inicializar mapas con claves de tipo entero.
 *
 * @param key1 Primer puntero a la clave entera.
 * @param key2 Segundo puntero a la clave entera.
 * @return Retorna 1 si las claves son iguales, 0 de lo contrario.
 */
int is_equal_int(void *key1, void *key2) {
  return *(int *)key1 == *(int *)key2; // Compara valores enteros directamente
}

/**
 * Carga películas desde un archivo CSV y las almacena en un mapa por ID.
 */
void cargar_peliculas(Map *pelis_byid, Map *pelis_bygenres, Map *pelis_bydecade,  Map *pelis_bydirector) {
  // Intenta abrir el archivo CSV que contiene datos de películas
  FILE *archivo = fopen("data/Top1500.csv", "r");
  if (archivo == NULL) {
    perror(
        "Error al abrir el archivo"); // Informa si el archivo no puede abrirse
    return;
  }

  char **campos;
  // Leer y parsear una línea del archivo CSV. La función devuelve un array de
  // strings, donde cada elemento representa un campo de la línea CSV procesada.
  campos = leer_linea_csv(archivo, ','); // Lee los encabezados del CSV

  // Lee cada línea del archivo CSV hasta el final
  while ((campos = leer_linea_csv(archivo, ',')) != NULL) {
    // Crea una nueva estructura Film y almacena los datos de cada película
    Film *peli = (Film *)malloc(sizeof(Film));
    strcpy(peli->id, campos[1]);        // Asigna ID
    strcpy(peli->title, campos[5]);// Asigna título 
    peli->genres = split_string(campos[11], ",");       // Inicializa la lista de géneros
    peli->year = atoi(campos[10]); // Asigna año, convirtiendo de cadena a entero

    
    // Inserta la película en el mapa usando el ID como clave
    map_insert(pelis_byid, peli->id, peli);
  
    // Obtiene el primer género de la lista de géneros de la película
    char *genre = list_first(peli->genres);
    // Itera sobre cada género de la película
    while (genre != NULL) {
        // Busca el género en el mapa pelis_bygenres
        MapPair *genre_pair = map_search(pelis_bygenres, genre);

        // Si el género no existe en el mapa, crea una nueva lista y agrégala al mapa
        if (genre_pair == NULL) {
            List *new_list = list_create();
            list_pushBack(new_list, peli);
            map_insert(pelis_bygenres, genre, new_list);
        } else {
            // Si el género ya existe en el mapa, obtén la lista y agrega la película
            List *genre_list = (List *)genre_pair->value;
            list_pushBack(genre_list, peli);
        }

        // Avanza al siguiente género en la lista
        genre = list_next(peli->genres);
    }

    int *decada = (int*)malloc(sizeof(int));
    *decada = (peli->year/10)*10;

    MapPair *decada_pair = map_search(pelis_bydecade,decada);
    if (decada_pair == NULL){
      List *nueva_lista = list_create();
      list_pushBack(nueva_lista,peli);
      map_insert(pelis_bydecade,decada,nueva_lista);
    }else{
      List *decade_list = (List*)decada_pair->value;
      list_pushBack(decade_list,peli);
      free(decada);
    }
    List *lista_directores_peli = split_string(campos[14],",");
    char *dir = list_first(lista_directores_peli);
    while (dir != NULL){
        MapPair *director_pair = map_search(pelis_bydirector,dir);
        if (director_pair == NULL){
          List *nueva_list = list_create();
          list_pushBack(nueva_list,peli);
          map_insert(pelis_bydirector,strdup(dir),nueva_list);
        }else{
          List *lista_director = (List*)director_pair->value;
          list_pushBack(lista_director,peli);
      }
      dir = list_next(lista_directores_peli);
    }
  }
  fclose(archivo); // Cierra el archivo después de leer todas las líneas


  // Itera sobre el mapa para mostrar las películas cargadas
  MapPair *pair = map_first(pelis_byid);
  while (pair != NULL) {
    Film *peli = pair->value;
    printf("ID: %s, Título: %s, Año: %d\n", peli->id, peli->title,
           peli->year);

    printf("Géneros: ");
    for(char *genre = list_first(peli->genres); genre != NULL; genre = list_next(peli->genres))
      printf("%s, ", genre);
    printf("\n");
    
    pair = map_next(pelis_byid); // Avanza al siguiente par en el mapa
  }
}

/**
 * Busca y muestra la información de una película por su ID en un mapa.
 */
void buscar_por_id(Map *pelis_byid) {
  char id[10]; // Buffer para almacenar el ID de la película

  // Solicita al usuario el ID de la película
  printf("Ingrese el id de la película: ");
  scanf("%s", id); // Lee el ID del teclado

  // Busca el par clave-valor en el mapa usando el ID proporcionado
  MapPair *pair = map_search(pelis_byid, id);

  // Si se encontró el par clave-valor, se extrae y muestra la información de la
  // película
  if (pair != NULL) {
    Film *peli =
        pair->value; // Obtiene el puntero a la estructura de la película
    // Muestra el título y el año de la película
    printf("Título: %s, Año: %d\n", peli->title, peli->year);
  } else {
    // Si no se encuentra la película, informa al usuario
    printf("La película con id %s no existe\n", id);
  }
}

int main() {
  char opcion; // Variable para almacenar una opción ingresada por el usuario
               // (sin uso en este fragmento)

  // Crea un mapa para almacenar películas, utilizando una función de
  // comparación que trabaja con claves de tipo string.
  Map *pelis_byid = map_create(is_equal_str);
  Map *pelis_bygenres = map_create(is_equal_str);
  Map *pelis_bydecade = map_create(is_equal_int);
  Map *pelis_bydirector = map_create(is_equal_str);
  List *watchlist = list_create();
  //Map *pelis_bydirector = map_create(is_equal_str);
  //List *watchlist = List_create();

  // Recuerda usar un mapa por criterio de búsqueda

  do {
    mostrarMenuPrincipal();
    printf("Ingrese su opción: ");
    scanf(" %c", &opcion);

    switch (opcion) {
    case '1':
      cargar_peliculas(pelis_byid, pelis_bygenres, pelis_bydecade,pelis_bydirector);
      break;
    case '2':
      buscar_por_id(pelis_byid);
      break;
    case '3':{
      char genero_buscado[100];
      printf("Ingrese el genero a buscar : ");
      scanf("%99s",genero_buscado);

      MapPair *resultado = map_search(pelis_bygenres,genero_buscado);
      if (resultado != NULL){
        List *lista = (List*)resultado->value;
        Film *aux = (Film*)list_first(lista);
        while (aux != NULL){
          mostrar(aux);
          aux = (Film*)list_next(lista);
        }
      }else{
        printf("No existen peliculas de ese genero\n");
      }
    }
      break;
    case '4':{
      char nombre[100];
      printf("Ingrese el nombre del director : ");
      getchar();
      if (fgets(nombre,sizeof(nombre),stdin)!= NULL){
        nombre[strcspn(nombre,"\n")] = 0;

        MapPair *par = map_search(pelis_bydirector,nombre);
        if (par != NULL){
          List *lista = (List*)par->value;
          Film *p_aux = (Film*)list_first(lista);
          printf("Peliculas dirigidas por %s : \n",nombre);

          while(p_aux != NULL){
            mostrar(p_aux);
            p_aux = (Film*)list_next(lista);
          }
        }else{
          printf("No hay ninguna peliculas de ese director");
        }
      
    }
    }
      break;
    case '5':{
      int anio;
      printf("Ingrese un Año : ");
      scanf("%d",&anio);
      getchar();

      int decada_buscada = (anio/10)*10;
      MapPair *par = map_search(pelis_bydecade, &decada_buscada);

      if (par != NULL){
        List *lista = (List*)par->value;
        Film *p_aux = (Film*)list_first(lista);
        printf("Peliculas de la decada de %d : \n",decada_buscada);
        while(p_aux != NULL){
          mostrar(p_aux);
          p_aux = (Film*)list_next(lista);
        }
      }else{
        printf("No hay peliculas en esa decada");
        }
    }
      break;
    case '6':{
      char genero_buscado[100];
      int anio,cont;
      printf("Ingrese un genero para la busqueda avanzada : ");
      getchar();
      if(fgets(genero_buscado,sizeof(genero_buscado),stdin)!= NULL){
        genero_buscado[strcspn(genero_buscado,"\n")] = 0;
        }
      printf("Ingrese año para la busqueda avanzada : ");
      scanf("%d",&anio);
      int decada_buscada = (anio/10) * 10;
      MapPair *par = map_search(pelis_bygenres,genero_buscado);

      if (par != NULL){
        List *lista_genero = (List*)par->value;
        Film *p_aux = (Film*)list_first(lista_genero);
        printf("Peliculas de %s en la decada de %d",genero_buscado,decada_buscada);

        while(p_aux != NULL){
          int decada_peli = (p_aux->year/10)*10;
          if (decada_peli == decada_buscada){
            mostrar(p_aux);
            cont = 1;
              }
          p_aux = (Film*)list_next(lista_genero);
        }
        if (cont!=1)printf("No habian peliculas de ese genero en esa decada");
      }
    }
      break;
    case '7':{
      int opcion;
      char id[100];
      printf("Gestion de Watchlist \n");
      printf("1. Agregar Pelicula por ID \n");
      printf("2. Eliminar Pelicula por ID \n");
      printf("3. Mostrar Watchlist\n");
      scanf("%d",&opcion);
      if (opcion == 1){
        printf("Ingrese el ID de la pelicula :");
        scanf("%s", id);
        MapPair *par = map_search(pelis_byid, id);
        if (par != NULL){
          list_pushBack(watchlist,par->value);
        }
      }
      else if (opcion == 2){
        printf("Ingrese el ID de la pelicula : ");
        scanf("%s",id);
        Film *p_aux = (Film*)list_first(watchlist);
        while(p_aux != NULL){
          if (strcmp(p_aux->id,id) == 0){
            list_popCurrent(watchlist);
            break;
          }
          p_aux = (Film*)list_next(watchlist);
        }
        }
      else if (opcion == 3){
        Film *p_aux = (Film*)list_first(watchlist);
        if (p_aux == NULL)printf("Tu Watchlist esta vacia\n");
        else {
          printf("Tu Watchlist : \n");
          while (p_aux != NULL){
            mostrar(p_aux);
            p_aux = (Film*)list_next(watchlist);
          
          }
        }
      }
    }
      break;
    }
    presioneTeclaParaContinuar();

  } while (opcion != '8');

  return 0;
}
