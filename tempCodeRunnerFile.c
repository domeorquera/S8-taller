#include <stdio.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

void inicializarSistema(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador);
void mostrarMenu();
void ingresarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador);
void buscarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador);
void editarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador);
void eliminarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador);
void calcularTotales(int *cantidades, float *tiempos, float *recursos, int *activo, int contador);
void listarProductos(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador);
int buscarIndice(char nombres[][MAX_NOMBRE], int *activo, int contador, char *nombreBuscado);
int compararCadenas(char *str1, char *str2);
void copiarCadena(char *destino, char *origen);
int longitudCadena(char *str);
void limpiarBuffer();

int main()
{
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int cantidades[MAX_PRODUCTOS];
    float tiempos[MAX_PRODUCTOS];
    float recursos[MAX_PRODUCTOS];
    int activo[MAX_PRODUCTOS];
    int contador = 0;
    int opcion;

    inicializarSistema(nombres, cantidades, tiempos, recursos, activo, &contador);
    
    printf("\n========================================\n");
    printf("  SISTEMA DE OPTIMIZACION DE PRODUCCION\n");
    printf("  Fabrica de Componentes Electronicos\n");
    printf("========================================\n");
    
    do 
    {
        mostrarMenu();
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        getchar();
        
        switch(opcion) 
        {
            case 1:
                ingresarProducto(nombres, cantidades, tiempos, recursos, activo, &contador);
                break;
            case 2:
                buscarProducto(nombres, cantidades, tiempos, recursos, activo, contador);
                break;
            case 3:
                editarProducto(nombres, cantidades, tiempos, recursos, activo, contador);
                break;
            case 4:
                eliminarProducto(nombres, cantidades, tiempos, recursos, activo, &contador);
                break;
            case 5:
                calcularTotales(cantidades, tiempos, recursos, activo, contador);
                break;
            case 6:
                listarProductos(nombres, cantidades, tiempos, recursos, activo, contador);
                break;
            case 0:
                printf("\n¡Gracias por usar el sistema!\n");
                break;
            default:
                printf("\nOpcion invalida. Intente nuevamente.\n");
        }
    } while(opcion != 0);
    
    return 0;
}

void inicializarSistema(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador) {
    int i;
    for(i = 0; i < MAX_PRODUCTOS; i++) 
    {
        *(activo + i) = 0;
        nombres[i][0] = '\0';
        *(cantidades + i) = 0;
        *(tiempos + i) = 0.0;
        *(recursos + i) = 0.0;
    }
    *contador = 0;
}

void mostrarMenu() 
{
    printf("\n========================================\n");
    printf("            MENU PRINCIPAL\n");
    printf("========================================\n");
    printf("1. Ingresar nuevo producto\n");
    printf("2. Buscar producto\n");
    printf("3. Editar producto\n");
    printf("4. Eliminar producto\n");
    printf("5. Calcular totales y viabilidad\n");
    printf("6. Listar todos los productos\n");
    printf("0. Salir\n");
    printf("========================================\n");
}

void ingresarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador) {
    if(*contador >= MAX_PRODUCTOS) 
    {
        printf("\nError: Capacidad maxima alcanzada (%d productos)\n", MAX_PRODUCTOS);
        return;
    }
    
    int indice = *contador;
    
    printf("\n--- INGRESAR NUEVO PRODUCTO ---\n");
    printf("Nombre del producto: ");
    fgets(nombres[indice], MAX_NOMBRE, stdin);
    int len = longitudCadena(nombres[indice]);
    if(nombres[indice][len-1] == '\n') 
    {
        nombres[indice][len-1] = '\0';
    }
    
    printf("Cantidad demandada: ");
    scanf("%d", (cantidades + indice));
    
    printf("Tiempo de fabricacion por unidad (horas): ");
    scanf("%f", (tiempos + indice));
    
    printf("Recursos requeridos por unidad (kg): ");
    scanf("%f", (recursos + indice));
    getchar(); 
    
    if(*(cantidades + indice) < 0 || *(tiempos + indice) < 0 || *(recursos + indice) < 0) 
    {
        printf("\nError: No se permiten valores negativos\n");
        nombres[indice][0] = '\0';
        return;
    }
    
    *(activo + indice) = 1;
    (*contador)++;
    
    printf("\nProducto ingresado exitosamente!\n");
}

void buscarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador) {
    char nombreBuscar[MAX_NOMBRE];
    
    if(contador == 0) 
    {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    
    printf("\n--- BUSCAR PRODUCTO ---\n");
    printf("Ingrese el nombre del producto: ");
    fgets(nombreBuscar, MAX_NOMBRE, stdin);
    int len = longitudCadena(nombreBuscar);
    if(nombreBuscar[len-1] == '\n') 
    {
        nombreBuscar[len-1] = '\0';
    }
    
    int indice = buscarIndice(nombres, activo, contador, nombreBuscar);
    
    if(indice != -1) 
    {
        printf("\n--- PRODUCTO ENCONTRADO ---\n");
        printf("Nombre: %s\n", nombres[indice]);
        printf("Cantidad demandada: %d unidades\n", *(cantidades + indice));
        printf("Tiempo de fabricacion: %.2f horas/unidad\n", *(tiempos + indice));
        printf("Recursos requeridos: %.2f kg/unidad\n", *(recursos + indice));
    } 
    else 
    {
        printf("\nProducto no encontrado.\n");
    }
}

void editarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador) {
    char nombreBuscar[MAX_NOMBRE];
    int opcionEdit;
    
    if(contador == 0) 
    {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    
    printf("\n--- EDITAR PRODUCTO ---\n");
    printf("Ingrese el nombre del producto a editar: ");
    fgets(nombreBuscar, MAX_NOMBRE, stdin);
    int len = longitudCadena(nombreBuscar);
    if(nombreBuscar[len-1] == '\n') 
    {
        nombreBuscar[len-1] = '\0';
    }
    
    int indice = buscarIndice(nombres, activo, contador, nombreBuscar);
    
    if(indice == -1) 
    {
        printf("\nProducto no encontrado.\n");
        return;
    }
    
    printf("\n¿Que desea editar?\n");
    printf("1. Nombre\n");
    printf("2. Cantidad demandada\n");
    printf("3. Tiempo de fabricacion\n");
    printf("4. Recursos requeridos\n");
    printf("Opcion: ");
    scanf("%d", &opcionEdit);
    getchar();
    
    switch(opcionEdit) 
    {
        case 1:
            printf("Nuevo nombre: ");
            fgets(nombres[indice], MAX_NOMBRE, stdin);
            len = longitudCadena(nombres[indice]);
            if(nombres[indice][len-1] == '\n') 
            {
                nombres[indice][len-1] = '\0';
            }
            break;
        case 2:
            printf("Nueva cantidad demandada: ");
            scanf("%d", (cantidades + indice));
            if(*(cantidades + indice) < 0) 
            {
                printf("Error: Valor no valido\n");
                return;
            }
            break;
        case 3:
            printf("Nuevo tiempo de fabricacion: ");
            scanf("%f", (tiempos + indice));
            if(*(tiempos + indice) < 0) {
                printf("Error: Valor no valido\n");
                return;
            }
            break;
        case 4:
            printf("Nuevos recursos requeridos: ");
            scanf("%f", (recursos + indice));
            if(*(recursos + indice) < 0) 
            {
                printf("Error: Valor no valido\n");
                return;
            }
            break;
        default:
            printf("Opcion invalida\n");
            return;
    }
    
    printf("\nProducto editado exitosamente!\n");
}

void eliminarProducto(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int *contador) {
    char nombreBuscar[MAX_NOMBRE];
    
    if(*contador == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    
    printf("\n--- ELIMINAR PRODUCTO ---\n");
    printf("Ingrese el nombre del producto a eliminar: ");
    fgets(nombreBuscar, MAX_NOMBRE, stdin);
    int len = longitudCadena(nombreBuscar);
    if(nombreBuscar[len-1] == '\n') 
    {
        nombreBuscar[len-1] = '\0';
    }
    
    int indice = buscarIndice(nombres, activo, *contador, nombreBuscar);
    
    if(indice == -1) 
    {
        printf("\nProducto no encontrado.\n");
        return;
    }
    
    *(activo + indice) = 0;
    nombres[indice][0] = '\0';
    
    printf("\nProducto eliminado exitosamente!\n");
}

void calcularTotales(int *cantidades, float *tiempos, float *recursos, int *activo, int contador) {
    float tiempoTotal = 0.0;
    float recursosTotal = 0.0;
    float tiempoDisponible, recursosDisponibles;
    int i;
    
    if(contador == 0) 
    {
        printf("\nNo hay productos registrados.\n");
        return;
    }
    
    printf("\n--- CALCULAR TOTALES Y VIABILIDAD ---\n");
    
    for(i = 0; i < MAX_PRODUCTOS; i++) 
    {
        if(*(activo + i) == 1) {
            tiempoTotal += (*(cantidades + i)) * (*(tiempos + i));
            recursosTotal += (*(cantidades + i)) * (*(recursos + i));
        }
    }
    
    printf("\nTiempo total de fabricacion requerido: %.2f horas\n", tiempoTotal);
    printf("Recursos totales necesarios: %.2f kg\n", recursosTotal);

    printf("\nIngrese el tiempo total disponible (horas): ");
    scanf("%f", &tiempoDisponible);
    
    printf("Ingrese los recursos totales disponibles (kg): ");
    scanf("%f", &recursosDisponibles);
    getchar();

    printf("\n--- EVALUACION DE VIABILIDAD ---\n");
    
    if(tiempoTotal <= tiempoDisponible && recursosTotal <= recursosDisponibles) 
    {
        printf("RESULTADO: La produccion ES VIABLE\n");
        printf("Se puede cumplir con la demanda establecida.\n");
    } 
    else 
    {
        printf("RESULTADO: La produccion NO ES VIABLE\n");
        if(tiempoTotal > tiempoDisponible) 
        {
            printf("- Excede el tiempo disponible por %.2f horas\n", tiempoTotal - tiempoDisponible);
        }
        if(recursosTotal > recursosDisponibles) 
        {
            printf("- Excede los recursos disponibles por %.2f kg\n", recursosTotal - recursosDisponibles);
        }
    }
}

void listarProductos(char nombres[][MAX_NOMBRE], int *cantidades, float *tiempos, float *recursos, int *activo, int contador) {
    int i, productosActivos = 0;
    
    printf("\n========================================\n");
    printf("        LISTA DE PRODUCTOS\n");
    printf("========================================\n");
    
    for(i = 0; i < MAX_PRODUCTOS; i++) 
    {
        if(*(activo + i) == 1) 
        {
            productosActivos++;
            printf("\nProducto #%d:\n", productosActivos);
            printf("  Nombre: %s\n", nombres[i]);
            printf("  Cantidad: %d unidades\n", *(cantidades + i));
            printf("  Tiempo: %.2f horas/unidad\n", *(tiempos + i));
            printf("  Recursos: %.2f kg/unidad\n", *(recursos + i));
            printf("  Tiempo total: %.2f horas\n", (*(cantidades + i)) * (*(tiempos + i)));
            printf("  Recursos totales: %.2f kg\n", (*(cantidades + i)) * (*(recursos + i)));
        }
    }
    
    if(productosActivos == 0) 
    {
        printf("\nNo hay productos registrados.\n");
    } 
    else 
    {
        printf("\n========================================\n");
        printf("Total de productos activos: %d\n", productosActivos);
        printf("========================================\n");
    }
}

int buscarIndice(char nombres[][MAX_NOMBRE], int *activo, int contador, char *nombreBuscado) 
{
    int i;
    for(i = 0; i < MAX_PRODUCTOS; i++) 
    {
        if(*(activo + i) == 1) 
        {
            if(compararCadenas(nombres[i], nombreBuscado) == 0) 
            {
                return i;
            }
        }
    }
    return -1;
}

int compararCadenas(char *str1, char *str2) 
{
    int i = 0;
    while(*(str1 + i) != '\0' && *(str2 + i) != '\0') {
        if(*(str1 + i) != *(str2 + i)) {
            return *(str1 + i) - *(str2 + i);
        }
        i++;
    }
    return *(str1 + i) - *(str2 + i);
}

void copiarCadena(char *destino, char *origen) 
{
    int i = 0;
    while(*(origen + i) != '\0') {
        *(destino + i) = *(origen + i);
        i++;
    }
    *(destino + i) = '\0';
}

int longitudCadena(char *str) 
{
    int i = 0;
    while(*(str + i) != '\0') 
    {
        i++;
    }
    return i;
}