---
title: Configuración
orden: '04'
---

# Configuración

Desde el display se puede configurar casi todo lo que se configura desde la página web de la central. Para entrar: botón del **engranaje azul** en la pantalla principal y código de **nivel 2**.

![Menú de configuración](img/config.png)
<!-- CAPTURA: reemplazar img/config.png por foto real del menú -->

| Botón | Para qué sirve | Capítulo |
|---|---|---|
| General | Nombre de la instalación, ubicación, notas, opciones generales | [General](05-instalacion.md#general) |
| Líneas de detec. | Nombre, habilitación y modo de cada línea | [Líneas](05-instalacion.md#lineas-de-deteccion) |
| Entradas | Nombre, tipo y zona de cada entrada | [Entradas](05-instalacion.md#entradas) |
| Timers de salidas | Retardos y secuencias de los relés | [Salidas](05-instalacion.md#timers-de-salidas) |
| Zonas de robo | Nombre y dispositivos de cada zona de robo | [Zonas de robo](05-instalacion.md#zonas-de-robo) |
| Códigos de acceso | Usuarios y códigos PIN | [Usuarios](06-usuarios.md) |
| Zonas inalam. | Zonas de los dispositivos inalámbricos | [Inalámbricos](07-inalambricos.md) |
| Dispos. inalam. | Emparejar y editar dispositivos inalámbricos | [Inalámbricos](07-inalambricos.md#dispositivos-inalambricos) |
| Red central | WiFi de la central | [Red y avisos](08-red-telegram.md) |
| Central en internet | Código QR para abrir la central desde el celular | [Red y avisos](08-red-telegram.md#central-en-internet) |
| Telegram | Avisos por Telegram | [Red y avisos](08-red-telegram.md#telegram) |
| Reportes | Historial de eventos | [Reportes](09-reportes.md) |
| Sistema | Información técnica del display y la central | [Mantenimiento](09-reportes.md#sistema) |
| Idioma | Idioma del display | [Mantenimiento](09-reportes.md#idioma) |
| Valores de fábrica | Borra toda la configuración de la central | [Mantenimiento](09-reportes.md#valores-de-fabrica) |

**Volver** regresa a la pantalla principal.

## Cómo funcionan las pantallas de configuración

Todas las pantallas de configuración se usan igual:

1. Al abrirse muestran **Cargando...** mientras piden los datos a la central. Cuando llegan, muestran **Listo**.
2. Modificá los campos que necesites. Al tocar un campo de texto aparece el teclado.
3. Tocá **Guardar**. El estado pasa a **Guardando...** y luego a **Guardado**.
4. Tocá **Cerrar** para volver al menú.

!!! warning "Los cambios no se guardan solos"
    Si tocás **Cerrar** sin **Guardar**, los cambios se pierden.

### Pantallas con varios registros

Líneas, entradas, salidas, zonas y usuarios muestran **un registro a la vez**. El título indica cuál estás viendo, por ejemplo *Línea 3 (3 de 8)*.

- **<** y **>** pasan al registro anterior o siguiente.
- Podés cambiar varios registros y guardar todos juntos con un solo **Guardar**.
- Si aparece **Demasiados cambios: guardar por partes**, guardá lo hecho hasta ahora y seguí.

### Mensajes de estado

| Mensaje | Qué hacer |
|---|---|
| Sin datos de la central, reintentando... | Esperar; el display reintenta solo |
| Sin cambios | No hay nada nuevo para guardar |
| Texto demasiado largo | Acortar el texto del campo |
| Error al guardar / Sin respuesta al guardar | Verificar la conexión con la central y volver a guardar |
| Sin respuesta: verificar la central | La central no responde; ver [Solución de problemas](10-problemas.md) |
