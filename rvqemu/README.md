# Entorno de desarrollo RISC-V con QEMU y GDB

Este proyecto proporciona un entorno completo para desarrollo y depuración de programas bare-metal en arquitectura RISC-V de 32 bits, utilizando QEMU y GDB dentro de un contenedor Docker.

---

## 1. Estructura del proyecto

```
.
├── Dockerfile
├── run.sh
├── examples/           # Códigos del proyecto
│   └── c-asm/         # Proyecto de C + ensamblador
│       ├── main.c
│       ├── asm_encrypt.s
│       ├── linker.ld
│       ├── build.sh
│       └── run-qemu.sh
└── README.md
```

- `project/` contiene todos los codigos de programas RISC-V del proyecto y de c
- `Dockerfile` define la imagen que incluye el emulador QEMU y el toolchain RISC-V
- `run.sh` automatiza la construcción de la imagen y la ejecución del contenedor

### C + Ensamblador (`project/c-asm/`)
Programa en C que llama funciones escritas en ensamblador, demostrando la integración entre ambos lenguajes. Este proyecto incluye un archivo de inicio (startup.s) que inicializa la pila y llama a la función main de C, ya que los programas C necesitan un entorno de ejecución básico antes de ejecutar el código principal.

---

## 2. Inicio rápido

### Paso 1: Construir el contenedor
```bash
chmod +x run.sh
./run.sh
```

### Paso 2: Compilar el proyecto
```bash
# Para ello
Abrir terminal en la misma carpeta de rvqemu
cd project/c-asm
./build.sh
```

### Paso 3: Ejecutar con QEMU y depurar
```bash
# En una terminal: iniciar QEMU con servidor GDB
./run-qemu.sh

# En otra terminal: conectar GDB
docker exec -it rvqemu /bin/bash
cd project/c-asm
gdb-multiarch main.elf
```

---

## 3. Uso detallado

### Construcción del contenedor
El script `run.sh` construye la imagen `rvqemu` y crea un contenedor interactivo que monta el directorio del proyecto en `/home/rvqemu/workspace`.

### Compilación
La carpeta c-asm incluye un script `build.sh` que maneja la compilación automáticamente.

**Opciones de compilación utilizadas**:
- `-march=rv32im`: arquitectura RISC-V 32 bits con extensiones I y M
- `-mabi=ilp32`: ABI ILP32
- `-nostdlib -ffreestanding`: entorno bare-metal
- `-g`: información de depuración para GDB

### Ejecución y depuración
1. **QEMU**: `run-qemu.sh` inicia QEMU con servidor GDB en puerto 1234
2. **GDB**: Conectar desde otra terminal para depuración interactiva

**Comandos útiles de GDB**:
```gdb
target remote :1234    # Conectar al servidor GDB
break _start           # Punto de ruptura al inicio
continue               # Continuar ejecución
layout asm             # Vista de ensamblador
layout regs            # Vista de registros
step                   # Ejecutar siguiente instrucción
info registers         # Mostrar registros
monitor quit           # Finalizar sesión
```

---

## 4. Detalles de los ejemplos

Para información específica sobre cada ejemplo, consultar:
- [`project/c-asm/README.md`](project/c-asm/README.md) - C + Ensamblador
- [`project/README.md`](project/README.md) - Información general
