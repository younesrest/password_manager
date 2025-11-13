# GESTOR DE CONTRASEÑAS SEGURO

========================================
   GESTOR DE CONTRASEÑAS CIFRADO
========================================

## Descripción
Este programa en C++ permite almacenar, ver y eliminar contraseñas de manera local. 
Incluye:

- Autenticación con contraseña maestra.
- Agregar contraseñas con validación de seguridad.
- Ver todas las contraseñas guardadas.
- Eliminar contraseñas.
- Analizar la fortaleza de cualquier contraseña.
- Guardado de datos en archivo local (`passwords.data`).

> ⚠️ Nota: El cifrado usado es **XOR simple**, no es seguro para entornos reales. Solo para fines educativos o pruebas locales.

## Requisitos
- Compilador C++ moderno (g++ / clang++)
- Sistema de archivos accesible para crear `passwords.data`.

## Uso
1. Compilar el programa:
```bash
g++ -o password_manager password_manager.cpp

## Uso
./password_manager
