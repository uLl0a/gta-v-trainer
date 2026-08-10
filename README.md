# GTA V Native Trainer (C++ / ScriptHookV)

Trainer nativo de alto rendimiento para **Grand Theft Auto V** desarrollado en **C/C++** utilizando la librería **ScriptHookV**.

---

## Instalación y Uso

Dado que este proyecto está escrito en C++ y se compila como una librería de enlace dinámico (`.asi`), la instalación requiere colocar los archivos en la carpeta del juego:

1. Asegúrate de tener instalado previamente **[ScriptHookV](http://www.dev-c.com/gta/scripthookv/)** (incluyendo `ScriptHookV.dll` y `Asi Loader` / `dinput8.dll`) en el directorio principal de GTA V.
2. Descarga la última versión compilada (`.asi`) desde la sección de **Releases** de este repositorio.
3. Copia el archivo `TuTrainer.asi` directamente en la **carpeta raíz de GTA V** (donde se encuentra el ejecutable `GTA5.exe`).
4. Inicia el juego y presiona la tecla correspondiente (por ejemplo, `F4`) para abrir el menú del trainer.

---

## Requisitos de Compilación (Para Desarrolladores)

Si deseas clonar el repositorio y compilar el código fuente por tu cuenta:

* **Entorno de desarrollo:** Visual Studio (recomendado 2019 o superior).
* **SDK / Librerías:** Cabeceras y librerías de desarrollo de **ScriptHookV**.
* **Configuración:** Compilar la solución en arquitectura **x64** (Release).

---

## Estructura del Proyecto

* `src/` - Código fuente en C/C++ (lógica del trainer, menús, hooks de memoria).
* `include/` - Archivos de cabecera de ScriptHookV y dependencias.
