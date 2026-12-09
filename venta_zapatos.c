/* Proyecto final — Introducción a la Ingeniería de Software 
 
 * Compilar:  gcc -Wall -Wextra -o venta_zapatos venta_zapatos.c
 * Correr:    ./venta_zapatos
 
 *   Las structs 

 *   struct Producto { codigo, nombre[50], talla, precio, existencias }

 *   struct Venta    { folio, codigo_producto, cantidad, total }

 * (folio, codigo_producto, cantidad, total, fecha).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVO_PRODUCTOS "productos.txt"
#define ARCHIVO_VENTAS "ventas.txt"

struct Producto {
    int codigo;
    char nombre[50];
    int talla;
    float precio;
    int existencias;
};

struct Venta {
    int folio;
    int codigo_producto;
    int cantidad;
    float total;
    char fecha[11]; /* AAAA-MM-DD + '\0' */
};

/* --- Memoria dinámica: los dos arreglos viven en el heap --- */

static struct Producto *inventario = NULL;
static int n_productos = 0;

static struct Venta *ventas = NULL;
static int n_ventas = 0;
static int siguiente_folio = 1;

/* Busca por código; devuelve apuntador al producto o NULL si no existe. */

static struct Producto *buscar_producto(int codigo)
{
    for (int i = 0; i < n_productos; i++) {
        if (inventario[i].codigo == codigo) {
            return &inventario[i];
        }
    }
    return NULL;
}


/* Agrega un producto. realloc con apuntador temporal: si falla, no se
  pierde el arreglo viejo  */


static int alta_producto(struct Producto nuevo)
{
    if (buscar_producto(nuevo.codigo) != NULL) {
        printf("Ya existe un producto con codigo %d.\n", nuevo.codigo);
        return 0;
    }
    struct Producto *tmp =
        realloc(inventario, (n_productos + 1) * sizeof(struct Producto));
    if (tmp == NULL) {
        printf("Sin memoria para agregar el producto.\n");
        return 0;
    }
    inventario = tmp;
    inventario[n_productos] = nuevo;
    n_productos++;
    return 1;
}


/* Registra una venta: descuenta existencias por apuntador (como descontar(&prod.existencias, cantidad). */


static int registrar_venta(int codigo, int cantidad, const char *fecha)
{
    struct Producto *p = buscar_producto(codigo);
    if (p == NULL) {
        printf("No hay producto con codigo %d.\n", codigo);
        return 0;
    }
    if (cantidad <= 0 || cantidad > p->existencias) {
        printf("Cantidad no valida (existencias: %d).\n", p->existencias);
        return 0;
    }
    struct Venta *tmp =
        realloc(ventas, (n_ventas + 1) * sizeof(struct Venta));
    if (tmp == NULL) {
        printf("Sin memoria para registrar la venta.\n");
        return 0;
    }
    ventas = tmp;
    ventas[n_ventas].folio = siguiente_folio++;
    ventas[n_ventas].codigo_producto = codigo;
    ventas[n_ventas].cantidad = cantidad;
    ventas[n_ventas].total = p->precio * cantidad;
    strncpy(ventas[n_ventas].fecha, fecha, sizeof(ventas[n_ventas].fecha) - 1);
    ventas[n_ventas].fecha[sizeof(ventas[n_ventas].fecha) - 1] = '\0';
    n_ventas++;
    p->existencias -= cantidad;
    printf("Venta folio %d registrada. Total: %.2f\n",
           ventas[n_ventas - 1].folio, ventas[n_ventas - 1].total);
    return 1;
}

static void consultar_inventario(void)
{
    if (n_productos == 0) {
        printf("Inventario vacio.\n");
        return;
    }
    printf("\n%-8s %-20s %-6s %-10s %-12s\n",
           "Codigo", "Nombre", "Talla", "Precio", "Existencias");
    for (int i = 0; i < n_productos; i++) {
        printf("%-8d %-20s %-6d %-10.2f %-12d\n",
               inventario[i].codigo, inventario[i].nombre,
               inventario[i].talla, inventario[i].precio,
               inventario[i].existencias);
    }
}

static void listar_ventas(void)
{
    if (n_ventas == 0) {
        printf("Sin ventas registradas.\n");
        return;
    }
    printf("\n%-8s %-10s %-10s %-10s %-12s\n",
           "Folio", "Producto", "Cantidad", "Total", "Fecha");
    for (int i = 0; i < n_ventas; i++) {
        printf("%-8d %-10d %-10d %-10.2f %-12s\n",
               ventas[i].folio, ventas[i].codigo_producto,
               ventas[i].cantidad, ventas[i].total, ventas[i].fecha);
    }
}


/* --- Archivos estructurados: se guardan al salir, se cargan al entrar --- */


static void guardar_datos(void)
{
    FILE *f = fopen(ARCHIVO_PRODUCTOS, "w");
    if (f == NULL) {
        printf("No se pudo guardar %s.\n", ARCHIVO_PRODUCTOS);
        return;
    }
    for (int i = 0; i < n_productos; i++) {
        fprintf(f, "%d|%s|%d|%.2f|%d\n",
                inventario[i].codigo, inventario[i].nombre,
                inventario[i].talla, inventario[i].precio,
                inventario[i].existencias);
    }
    fclose(f);

    f = fopen(ARCHIVO_VENTAS, "w");
    if (f == NULL) {
        printf("No se pudo guardar %s.\n", ARCHIVO_VENTAS);
        return;
    }
    for (int i = 0; i < n_ventas; i++) {
        fprintf(f, "%d|%d|%d|%.2f|%s\n",
                ventas[i].folio, ventas[i].codigo_producto,
                ventas[i].cantidad, ventas[i].total, ventas[i].fecha);
    }
    fclose(f);
    printf("Datos guardados en %s y %s.\n", ARCHIVO_PRODUCTOS, ARCHIVO_VENTAS);
}

static void cargar_datos(void)
{
    FILE *f = fopen(ARCHIVO_PRODUCTOS, "r");
    if (f != NULL) {
        struct Producto p;
        while (fscanf(f, "%d|%49[^|]|%d|%f|%d\n",
                      &p.codigo, p.nombre, &p.talla,
                      &p.precio, &p.existencias) == 5) {
            alta_producto(p);
        }
        fclose(f);
    }
    f = fopen(ARCHIVO_VENTAS, "r");
    if (f != NULL) {
        struct Venta v;
        while (fscanf(f, "%d|%d|%d|%f|%10s\n",
                      &v.folio, &v.codigo_producto, &v.cantidad,
                      &v.total, v.fecha) == 5) {
            struct Venta *tmp =
                realloc(ventas, (n_ventas + 1) * sizeof(struct Venta));
            if (tmp == NULL) {
                break;
            }
            ventas = tmp;
            ventas[n_ventas++] = v;
            if (v.folio >= siguiente_folio) {
                siguiente_folio = v.folio + 1;
            }
        }
        fclose(f);
    }
}


/* Libera el heap al salir: free + apuntador a NULL (Nulo). */


static void liberar_memoria(void)
{
    free(inventario);
    inventario = NULL;
    free(ventas);
    ventas = NULL;
}

static void limpiar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void)
{
    cargar_datos();
    printf("Venta de zapatos — %d producto(s), %d venta(s) cargados.\n",
           n_productos, n_ventas);

    int opcion = -1;
    while (opcion != 0) {
        printf("\n--- MENU ---\n");
        printf("1. Alta de producto\n");
        printf("2. Buscar producto por codigo\n");
        printf("3. Registrar venta\n");
        printf("4. Consultar inventario\n");
        printf("5. Listar ventas\n");
        printf("0. Salir (guarda los datos)\n");
        printf("Opcion: ");
        if (scanf("%d", &opcion) != 1) {
            limpiar_buffer();
            opcion = -1;
            continue;
        }
        limpiar_buffer();

        if (opcion == 1) {
            struct Producto p;
            printf("Codigo: ");
            scanf("%d", &p.codigo);
            limpiar_buffer();
            printf("Nombre: ");
            fgets(p.nombre, sizeof(p.nombre), stdin);
            p.nombre[strcspn(p.nombre, "\n")] = '\0';
            printf("Talla: ");
            scanf("%d", &p.talla);
            printf("Precio: ");
            scanf("%f", &p.precio);
            printf("Existencias: ");
            scanf("%d", &p.existencias);
            limpiar_buffer();
            if (alta_producto(p)) {
                printf("Producto agregado.\n");
            }
        } else if (opcion == 2) {
            int codigo;
            printf("Codigo: ");
            scanf("%d", &codigo);
            limpiar_buffer();
            struct Producto *p = buscar_producto(codigo);
            if (p == NULL) {
                printf("No encontrado.\n");
            } else {
                printf("%s, talla %d, $%.2f, %d en existencia.\n",
                       p->nombre, p->talla, p->precio, p->existencias);
            }
        } else if (opcion == 3) {
            int codigo, cantidad;
            char fecha[11];
            printf("Codigo del producto: ");
            scanf("%d", &codigo);
            printf("Cantidad: ");
            scanf("%d", &cantidad);
            limpiar_buffer();
            printf("Fecha (AAAA-MM-DD): ");
            fgets(fecha, sizeof(fecha), stdin);
            fecha[strcspn(fecha, "\n")] = '\0';
            registrar_venta(codigo, cantidad, fecha);
        } else if (opcion == 4) {
            consultar_inventario();
        } else if (opcion == 5) {
            listar_ventas();
        } else if (opcion != 0) {
            printf("Opcion no valida.\n");
        }
    }

    guardar_datos();
    liberar_memoria();
    printf("Hasta luego.\n");
    return 0;
}
