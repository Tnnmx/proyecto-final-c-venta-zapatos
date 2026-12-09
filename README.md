# Proyecto final — Venta de zapatos

Sistema en C para gestionar la venta de zapatos, proyecto final individual de
Introducción a la Ingeniería de Software (2026-II), UACM.
Profesor: Sabino Miranda Jimenez.
Alumno: Tonatiuh Francisco del Pilar.

## Qué hace

- Alta de productos y búsqueda por código.
- Registro de ventas con descuento de inventario.
- Inventario y listado de ventas.
- Guarda los datos en archivos  (`productos.txt`, `ventas.txt`).

## Temas aplicados

Funciones, memoria dinámica (`malloc` / `realloc`)

 apuntadores (`buscar_producto` por apuntador)

structs (`Producto` / `Venta`) y archivos.

## Cómo compilar y correr

```bash
gcc -Wall -Wextra -o venta_zapatos venta_zapatos.c
./venta_zapatos
```
Compila sin warnings con `gcc -Wall -Wextra` 


git clone https://github.com/Tnnmx/proyecto-final-c-venta-zapatos.git
cd proyecto-final-c-venta-zapatos
gcc -Wall -Wextra -o venta_zapatos venta_zapatos.c
./venta_zapatos

## Menú

1. Alta de producto · 2. Buscar producto · 3. Registrar venta ·
2. Inventario · 5. Listar ventas · 0. Salir

## Datos de prueba verificados

4 productos y 2 ventas: $2,448.00 en 2 ventas, 3 pares, stock de 29 a 26.


## Archivos

- `venta_zapatos.c` 
- `productos.txt` — inventario (4 productos).
- `ventas.txt` — ventas registradas (folios 1 y 2).
