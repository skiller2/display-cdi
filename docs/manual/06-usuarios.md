---
title: Códigos de acceso (usuarios)
orden: '06'
---

# Códigos de acceso (usuarios)

Define quién puede operar el panel y con qué nivel. Los mismos usuarios valen para el display y para la página web de la central.

Menú: **Configuración → Códigos de acceso**.

![Códigos de acceso](img/usuarios.png)
<!-- CAPTURA: reemplazar img/usuarios.png por foto real -->

| Campo | Descripción |
|---|---|
| Nombre de Usuario | Nombre que aparece en la lista del teclado de código |
| Nivel de acceso | **Nivel 1**: Reset y Test. **Nivel 2**: además, Configuración |
| Código de Acceso | Solo números, hasta 11 dígitos |
| Mostrar | Muestra el código en claro mientras lo editás |

## Agregar un usuario

1. Tocá **Agregar usuario**.
2. Completá nombre, nivel y código.
3. Tocá **Guardar**.

## Eliminar un usuario

1. Con **<** y **>** buscá el usuario.
2. Tocá **Eliminar usuario**. El estado indica **Eliminado (falta Guardar)**.
3. Tocá **Guardar** para confirmar. Si cerrás sin guardar, el usuario no se borra.

## Reglas

- Siempre tiene que quedar **al menos un usuario de nivel 2**. Si no, el display muestra **Falta un usuario nivel 2** y no guarda. Así nadie queda sin poder entrar a Configuración.
- Todos los usuarios necesitan nombre y código.
- La cantidad de usuarios es limitada. Si aparece **No entran más usuarios** o **Lista muy larga: acortar o eliminar**, usá nombres más cortos o eliminá usuarios que ya no se usen.

!!! tip "Buenas prácticas"
    - Dale a cada persona su propio usuario: los [reportes](09-reportes.md) quedan más claros.
    - Reservá el nivel 2 para el responsable de la instalación.
    - Cambiá los códigos cuando alguien deja de tener acceso.
