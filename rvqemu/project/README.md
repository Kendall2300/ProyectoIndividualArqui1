# Ejemplos de RISC-V con QEMU

Este directorio contiene ejemplos para desarrollo en RISC-V utilizando QEMU y GDB.

### C + Assembly (`c-asm/`)
- **Descripción**: Programa en C que llama funciones escritas en ensamblador
- **Archivos principales**: `main.c`, `asm_encrypt.s`
- **Funcionalidad**: Programa en C que llama una función en ensamblador para encryptar y desencriptar usando el algoritmo TEA

## Uso general

El proyecto tiene en su directorio:
- Código fuente
- Script de compilación (`build.sh`)
- Script para ejecutar QEMU (`run-qemu.sh`)
- Linker script (`linker.ld`)

Para probar el codigo:

1. Navegar al directorio c-asm
2. Ejecutar `./build.sh` para compilar
3. Ejecutar `./run-qemu.sh` para iniciar QEMU con servidor GDB
4. En otra terminal, conectar GDB para depuración

## Comandos útiles de GDB

```gdb
target remote :1234    # Conectar al servidor GDB
break _start           # Punto de ruptura en el inicio
continue               # Continuar ejecución
step                   # Ejecutar siguiente instrucción
info registers         # Mostrar registros
layout asm             # Vista de ensamblador
layout regs            # Vista de registros
monitor quit           # Finalizar aplicación remota (qemu)
```