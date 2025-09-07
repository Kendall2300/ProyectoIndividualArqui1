# Ejemplo: C + Assembly

Este ejemplo demuestra cómo un programa en C puede llamar funciones escritas en ensamblador RISC-V.

## Archivos

- `main.c`: Programa principal en C
- `startup.s`: Código de inicio que configura y llama a main(). Los programas C necesitan inicialización antes de ejecutar main()
- `asm_encrypt.s`: Función matemática en ensamblador que encrypta y desencrypta siguiendo las convenciones de llamada RISC-V con el patron TEA
- `linker.ld`: Script de enlazado que define la memoria y punto de entrada
- `build.sh`: Script de compilación
- `run-qemu.sh`: Script para ejecutar QEMU

## Funcionalidad

### Programa en C (`main.c`)
- Función principal que llama a la función en ensamblador
- Funciones básicas para imprimir texto y números
- Prueba la función `tea_encrypt y tea_decrypt` con diferentes valores predefinidos y otros que se pueden cambiar

### Código de inicio (`startup.s`)
- Establece el puntero de pila (sp) al inicio del área de pila definida en linker.ld
- Llama a la función main() del programa C
- Proporciona un bucle infinito si main() retorna, evitando que el programa termine inesperadamente

### Función en Assembly (`asm_encrypt.s`)
- `tea_encrypt`: Encrypta una cadena de caracteres con un bloque de entrada de 64 bits
- `tea_decrypt`: Desencrypta una cadena resultado del `tea_encrypt`
- Sigue las convenciones de llamada RISC-V
- Maneja parámetros y valor de retorno correctamente

## Compilación y ejecución

```bash
# Compilar
./build.sh

# Ejecutar con QEMU (en una terminal)
./run-qemu.sh

# En otra terminal, conectar GDB
docker exec -it rvqemu /bin/bash
cd /home/rvqemu-dev/workspace/project/c-asm
gdb-multiarch main.elf
```

## Depuración con GDB

### Script automatizado de depuración
Para facilitar la depuración, puede usar los comandos archivo `simple_debug.gdb`:

```bash
# En una terminal: iniciar QEMU
./run-qemu.sh

# En otra terminal: ejecutar script de GDB
docker exec -it rvqemu /bin/bash
cd /home/rvqemu-dev/workspace/project/c-asm
gdb-multiarch main.elf 
```

Comandos de gdb en `simple_debug.gdb`:
```gdb
target remote :1234
set variable message_entry = N #No usar el 0 o negativos
set variable selected_key_index = N #No usar el 0 o negativos
break _start
break main
break tea_encrypt
break tea_decrypt
layout asm
layout regs
continue
step
step
info registers
continue
step
info registers
monitor quit
quit
```

## Convenciones de llamada RISC-V

- `a0`: Primer parámetro de entrada y valor de retorno
- `a1-a7`: Parámetros adicionales
- `s0-s11`: Registros salvados (preserved)
- `t0-t6`: Registros temporales
- `ra`: Dirección de retorno
- `sp`: Puntero de pila

La función assembly respeta estas convenciones:
1. Guarda registros que modifica en la pila
2. Recibe parámetro en `a0`
3. Devuelve resultado en `a0`
4. Restaura registros antes de retornar