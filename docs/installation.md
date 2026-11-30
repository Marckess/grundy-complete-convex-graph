# Instalación

[Volver al inicio](../README.md)

## Requisitos

- Un compilador compatible con C++17, como GCC (`g++`) o Clang (`clang++`). Los programas emplean encabezados de la biblioteca estándar; las implementaciones de Bonnet y pseudo-Grundy también utilizan los intrínsecos `__builtin_ctzll` y `__builtin_popcountll`, disponibles en GCC y Clang.
- Python 3.10 o posterior.
- NumPy y Matplotlib, instalados desde `requirements.txt`.

En Linux (Ubuntu/Debian), instala el compilador y Python si no están disponibles:

```bash
sudo apt update
sudo apt install g++ python3 python3-venv python3-pip
```

En Windows puedes usar GCC mediante MSYS2 (terminal UCRT64), con Python instalado y disponible en PATH. En macOS puedes utilizar Clang, incluido en las herramientas de línea de comandos de Xcode. Si utilizas `clang++`, sustituye `g++` por `clang++` en los comandos de compilación.

Descarga el repositorio como ZIP desde GitHub (Code → Download ZIP) y descomprímelo, o clónalo usando la URL que muestre GitHub una vez publicado. Abre una terminal en la raíz del repositorio.

## Entorno de Python

Linux/macOS (Bash):

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
```

Windows (PowerShell), sin necesidad de activar el entorno:

```powershell
py -3 -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

En los comandos del manual, sustituye `python` por `.\.venv\Scripts\python.exe` si no has activado ese entorno. Comprueba que el compilador está disponible con `g++ --version`.

Continúa con el [manual de ejecución](usage.md).
