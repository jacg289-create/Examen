#include <stdio.h>

struct libro {
    int id_libro;
    char titutlo[100];
    char autor[80];
    float precio;
    int cont_ejemplares;
};

//Se verificó quue el ID sea de 4 cifras
void ingresarLibro(struct libro *nuevo, int *PcontLibros) {
    printf("\nID del libro: ");
    scanf("%d", &nuevo->id_libro);
    do{
            if (nuevo->id_libro < 1000 || nuevo->id_libro > 9999) {
                printf("El ID debe ser un número de 4 cifras. Intente nuevamente: ");
                scanf("%d", &nuevo->id_libro);
            }
        } while (nuevo->id_libro < 1000 || nuevo->id_libro > 9999);


    getchar();
    printf("Titulo: ");
    fgets(nuevo->titutlo, sizeof(nuevo->titutlo), stdin);

    printf("Autor: ");
    fgets(nuevo->autor, sizeof(nuevo->autor), stdin);

    do {
        printf("Precio: ");
        scanf("%f", &nuevo->precio);

        if (nuevo->precio <= 0) {
            printf("El precio no puede ser 0 o negativo.\n");
        }
    } while (nuevo->precio <= 0);


    do {
        printf("Cantidad de ejemplares: ");
        scanf("%d", &nuevo->cont_ejemplares);

        if (nuevo->cont_ejemplares <= 0) {
            printf("La cantidad de ejemplares debe ser mayor a 0.\n");
        } else if (nuevo->cont_ejemplares > *PcontLibros) {
            printf("No hay suficientes libros disponibles. Solo quedan %d ejemplares.\n", *PcontLibros);
        }
    } while (nuevo->cont_ejemplares <= 0 || nuevo->cont_ejemplares > *PcontLibros);

    *PcontLibros -= nuevo->cont_ejemplares;
}

//Se agregó que se compurebe que existan libros, en caso de no hacerlo, se sale, pues no hay libros por vender
//Se agregó una alarma para cuando queden menos de 3 libros, para que se soliciten más libros
void ventaLibro(struct libro libros[], int cantidadLibros, int *PcontLibros,
               float *dineroRecaudado, int *cantidadLibrosVendidos,
               int vendidosPorLibro[]) {

    if (*PcontLibros == 0) {
        printf("No hay libros disponibles para vender.\n");
        return;
    }

    int idBuscar, cantidadVenta, i, encontrado = -1;

    printf("\nIngrese el ID del libro a vender: ");
    scanf("%d", &idBuscar);

    for (i = 0; i < cantidadLibros; i++) {
        if (libros[i].id_libro == idBuscar) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("El libro con ID %d no existe.\n", idBuscar);
        return;
    }

    do {
        printf("Ingrese la cantidad de ejemplares: ");
        scanf("%d", &cantidadVenta);

        if (cantidadVenta <= 0) {
            printf("La cantidad debe ser mayor a 0.\n");
        } else if (cantidadVenta > libros[encontrado].cont_ejemplares) {
            printf("No existen suficientes ejemplares. Solo hay %d disponibles.\n",
                   libros[encontrado].cont_ejemplares);
        }
    } while (cantidadVenta <= 0 || cantidadVenta > libros[encontrado].cont_ejemplares);

    float totalSinDescuento = cantidadVenta * libros[encontrado].precio;
    float descuento = 0;

    if (cantidadVenta > 2) {
        descuento = totalSinDescuento * 0.10f;
    }

    float totalFinal = totalSinDescuento - descuento;

    libros[encontrado].cont_ejemplares -= cantidadVenta;
    *PcontLibros += cantidadVenta;

    *dineroRecaudado += totalFinal;
    *cantidadLibrosVendidos += cantidadVenta;
    vendidosPorLibro[encontrado] += cantidadVenta;

    printf("\nTotal sin descuento: %.2f\n", totalSinDescuento);
    printf("Cantidad descontada: %.2f\n", descuento);
    printf("Total final: %.2f\n", totalFinal);

    if (cantidadLibros <3) {
        printf("SOLICITAR MÁS LIBROS, SOLO QUEDAN %d.\n", cantidadLibros);
    }
}

void reabastcerStock(struct libro libros[], int cantidadLibros, int *PcontLibros) {
    int idBuscar, cantidadReabastecer, i, encontrado = -1;

    printf("\nIngrese el ID del libro que desea reabastecer: ");
    scanf("%d", &idBuscar);

    for (i = 0; i < cantidadLibros; i++) {
        if (libros[i].id_libro == idBuscar) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("El libro con ID %d no existe.\n", idBuscar);
        return;
    }

    do {
        printf("Ingrese la cantidad que desea reabastecer: ");
        scanf("%d", &cantidadReabastecer);

        if (cantidadReabastecer < 0) {
            printf("La cantidad no puede ser negativa.\n");
        } else if (cantidadReabastecer > *PcontLibros) {
            printf("La cantidad supera el maximo disponible. Solo puede reabastecer %d ejemplares.\n",
                   *PcontLibros);
        }
    } while (cantidadReabastecer < 0 || cantidadReabastecer > *PcontLibros);

    libros[encontrado].cont_ejemplares += cantidadReabastecer;
    *PcontLibros -= cantidadReabastecer;

    printf("El libro se reabastecio con exito.\n");
}

void consultas(struct libro libros[], int cantidadLibros) {
    int opcion, idBuscar, i, encontrado = -1;

    if (cantidadLibros <= 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    do {
        printf("\n=== CONSULTAS ===\n");
        printf("1. Consultar un libro por ID\n");
        printf("2. Mostrar todos los libros disponibles\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion != 1 && opcion != 2) {
            printf("Opcion invalida. Solo puede seleccionar 1 o 2.\n");
        }
    } while (opcion != 1 && opcion != 2);

    switch (opcion) {
        case 1:
            printf("Ingrese el ID del libro: ");
            scanf("%d", &idBuscar);

            for (i = 0; i < cantidadLibros; i++) {
                if (libros[i].id_libro == idBuscar) {
                    encontrado = i;
                    break;
                }
            }

            if (encontrado == -1) {
                printf("El libro con ID %d no existe.\n", idBuscar);
            } else {
                printf("\nINFORMACION DEL LIBRO\n");
                printf("ID: %d\n", libros[encontrado].id_libro);
                printf("Titulo: %s", libros[encontrado].titutlo);
                printf("Autor: %s", libros[encontrado].autor);
                printf("Precio: %.2f\n", libros[encontrado].precio);
                printf("Ejemplares disponibles: %d\n", libros[encontrado].cont_ejemplares);
            }
            break;

        case 2:
            printf("\n%-10s %-25s %-20s %-10s %-12s\n",
                   "ID", "Titulo", "Autor", "Precio", "Ejemplares");

            for (i = 0; i < cantidadLibros; i++) {
                if (libros[i].cont_ejemplares > 0) {
                    printf("%-10d %-25.25s %-20.20s %-10.2f %-12d\n",
                           libros[i].id_libro,
                           libros[i].titutlo,
                           libros[i].autor,
                           libros[i].precio,
                           libros[i].cont_ejemplares);
                }
            }
            break;
    }
}

void FinalDia(struct libro libros[], int cantidadLibros,
              float dineroRecaudado, int cantidadLibrosVendidos,
              int vendidosPorLibro[]) {
    int i;
    int indiceMasVendido = -1;

    printf("\n=== RESUMEN FINAL DEL DIA ===\n");
    printf("Dinero recaudado: %.2f\n", dineroRecaudado);
    printf("Cantidad de libros vendidos: %d\n", cantidadLibrosVendidos);

    if (cantidadLibrosVendidos == 0) {
        printf("No se vendieron libros durante el dia.\n");
        return;
    }

    for (i = 0; i < cantidadLibros; i++) {
        if (vendidosPorLibro[i] > 0 &&
            (indiceMasVendido == -1 ||
             vendidosPorLibro[i] > vendidosPorLibro[indiceMasVendido])) {
            indiceMasVendido = i;
        }
    }

    if (indiceMasVendido != -1) {
        printf("Libro mas vendido: %s\n", libros[indiceMasVendido].titutlo);
        printf("Ejemplares vendidos: %d\n", vendidosPorLibro[indiceMasVendido]);
    }
}

int main(int argc, char const *argv[]) {
    struct libro libros[50], *Plibros = libros;
    int max_libros = 50, *PcontLibros = &max_libros;
    float dineroRecaudado = 0;
    int cantidadLibrosVendidos = 0;
    int vendidosPorLibro[50] = {0};
    int librosRegistrados = 0;
    int opcion;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Registrar libro\n");
        printf("2. Vender libro\n");
        printf("3. Reabastecer stock\n");
        printf("4. Consultas\n");
        printf("5. Final del dia\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                if (librosRegistrados >= 50) {
                    printf("No se pueden registrar mas libros.\n");
                } else {
                    ingresarLibro(&libros[librosRegistrados], PcontLibros);
                    librosRegistrados++;
                }
                break;

            case 2:
                ventaLibro(libros, librosRegistrados, PcontLibros,
                           &dineroRecaudado, &cantidadLibrosVendidos,
                           vendidosPorLibro);
                break;

            case 3:
                reabastcerStock(libros, librosRegistrados, PcontLibros);
                break;

            case 4:
                consultas(libros, librosRegistrados);
                break;

            case 5:
                FinalDia(libros, librosRegistrados, dineroRecaudado,
                         cantidadLibrosVendidos, vendidosPorLibro);
                break;

            case 6:
                FinalDia(libros, librosRegistrados, dineroRecaudado,
                         cantidadLibrosVendidos, vendidosPorLibro);
                printf("Saliendo del programa...\n");
                break;

            default:
                printf("Opcion invalida. Seleccione una opcion del menu.\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}
