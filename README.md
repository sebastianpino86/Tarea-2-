SISTEMA DE GESTION Y BUSQUEDA DE PELICULAS 



DESCRIPCION


Este sistema fue creado con la intencion de ayudar a las personas a buscar y filtrar peliculas. Los
usuarios pueden buscar peliculas por su Id, recopilar peliculas por sus generos,
por su directores, entre otros. Este programa esta diseñado de manera que las busquedas son sumamente rapidas, diminuyendo tanto tiempos de espera como uso de recursos. 



COMO COMPILAR Y EJECUTAR 


Este sistema fue desarrollado en el lenguaje de C y puede ejecutarse usando Visual studio code mientras cuente con la extension de C/C++. Para comenzar a trabajar con el se deben seguir los siguientes pasos :

Tener instalado Visual Studio Code, contar con la extension de C/C++ de Microsoft y tener instalado un compilar de C como Gcc por ejemplo. 

Una vez descarado el programa, se debe primero compilar el codigo con el siguiente comando en el terminal : gcc tarea2.c tdas/*.c -o tarea2 -Wno-unused-result, una vez ya compilado se puede ejecutar el programa con el siguiente comando : ./tarea2. 



FUNCIONALIDADES 


Este programa cuenta con 7 funcionalidades principales : 

1. Cargar Peliculas : El sistema lee el archivo Top1500.csv y almacena los datos en múltiples estructura como lo serian un mapa de IDs, para acceder rapidamente a cada pelicula, mapa de generos, para poder separar las peliculas por sus estilos, mapa de de directores, para guardar las distintas peliculas de cada director y un mapa de decadas donde se separan por distintsa epocas

2. Buscar por ID : Permite al usuario ingresar el código único de una película y obtener su información de manera inmediata gracias a la eficiencia de búsqueda O(1) del mapa.

3. Buscar por genero : Muestra todas las películas asociadas a un género ingresado por el usuario, recorriendo la lista almacenada en el mapa de géneros.

4. Buscar por director : Implementa una búsqueda similar a la de géneros, extrayendo los nombres de los directores (incluso si hay varios por película) y permitiendo filtrar por el nombre exacto.

5. Buscar por decada : El usuario ingresa un año de referencia y el sistema calcula la década correspondiente para mostrar todos los estrenos de ese periodo.

6. Busqueda avanzada : Filtra el catálogo solicitando dos criterios: un género y una década. El sistema busca primero en el mapa de géneros y luego descarta las películas que no pertenecen a la década solicitada.

7. Gestionar Watchlist : Permite al usuario llevar un registro personal:
Agregar: Inserta una película en una lista personalizada usando su ID.
Eliminar: Quita una película de la lista de seguimiento.
Mostrar: Despliega todos los títulos guardados en la Watchlist.



EJEMPLO DE USO 

1. El usuario selecciona la opción 1 para cargar el archivo de datos. El programa procesa el CSV y confirma que las estructuras se han inicializado correctamente.

2. El usuario selecciona la opción 2 para buscar por ID e ingresa tt0111161. El programa responde mostrando la ficha de The Shawshank Redemption.

3. El usuario selecciona la opción 3 para buscar por género e ingresa Action. El programa responde desplegando una lista de todas las películas de acción disponibles.

4. El usuario selecciona la opción 4 para buscar por director e ingresa Christopher Nolan. El programa responde listando sus películas, como Inception e Interstellar.

5. El usuario selecciona la opción 5 para buscar por década e ingresa el año 1985. El programa responde calculando la década de 1980 y mostrando los estrenos de ese periodo.

6. El usuario selecciona la opción 6 para realizar una búsqueda avanzada. Ingresa el género Sci-Fi y el año 2014. El programa responde filtrando las películas de ciencia ficción estrenadas en la década de 2010.

7. El usuario selecciona la opción 7 para gestionar su Watchlist y elige la sub-opción 1 para agregar una película. Ingresa el ID tt0137523 (Fight Club). El programa confirma que ha sido añadida.

8. El usuario selecciona nuevamente la opción 7 y elige la sub-opción 3 para mostrar su lista. El programa responde listando todos los títulos guardados por el usuario hasta el momento.

9. El usuario selecciona la opción 7 y elige la sub-opción 2 para eliminar una película. Ingresa el ID tt0137523 y el programa confirma que la película ha sido removida de la Watchlist.

10. El usuario selecciona la opción 8 para salir del programa. El programa responde con un mensaje de despedida y finaliza la ejecución.


